#!/usr/bin/env python3
"""Build a PS2 disc image from the original one plus replacement or new files.

    python3 tools/iso_build.py ORIGINAL.iso OUT.iso [--build build]
        [--files DIR] [PATH=HOSTFILE ...]

--build takes the seven code files from a build directory (build/SLUS_201.94,
build/BIN/*.BIN). --files takes every file under DIR, at the same path on the
disc. PATH=HOSTFILE replaces or adds one file. Later sources win.

The disc is a UDF bridge image and both file systems are kept up to date. A
file that still fits where it is stays there; one that outgrew its space, or is
new, goes after the last file. A file equal to the original is not touched, so
an image built from a byte-identical build is byte-identical to the original.

The game itself reads only ISO9660: at boot it walks the whole tree into a
fixed table and finds every file by name (docs/binaries.md), so files may move
freely but their number is limited; that limit is checked here.
"""

import argparse
import binascii
import hashlib
import os
import struct
import sys
from pathlib import Path

from binaries import BINARIES

SECTOR = 2048
# The boot-time directory walk (func_002751C8 in the main executable):
# entries of 32 bytes in a static buffer, and directory sectors read into a
# 0xC000-byte buffer on the stack that is never reused between directories.
MAX_TABLE_ENTRIES = 1408
WALK_BUFFER = 0xC000
MAX_NAME = 12  # NAME.EXT; the table keeps 14 bytes including the NUL
MAX_SECTORS = 2295104  # single-layer DVD


def sectors(size):
    return (size + SECTOR - 1) // SECTOR


def both32(n):
    return struct.pack("<I", n) + struct.pack(">I", n)


class Image:
    def __init__(self, f):
        self.f = f

    def read(self, lba, size):
        self.f.seek(lba * SECTOR)
        data = self.f.read(size)
        if len(data) != size:
            sys.exit(f"image is truncated at sector {lba}")
        return data

    def write(self, lba, data, offset=0):
        self.f.seek(lba * SECTOR + offset)
        self.f.write(data)


# --- ISO9660 ----------------------------------------------------------------

class Entry:
    """One ISO9660 directory record."""

    def __init__(self, record, parent):
        self.record = bytearray(record)
        self.parent = parent
        name = bytes(record[33:33 + record[32]])
        self.special = name in (b"\x00", b"\x01")
        self.name = "" if self.special else name.decode("ascii").split(";")[0]

    lba = property(lambda self: struct.unpack_from("<I", self.record, 2)[0])
    size = property(lambda self: struct.unpack_from("<I", self.record, 10)[0])
    is_dir = property(lambda self: bool(self.record[25] & 2))

    def set_extent(self, lba, size):
        self.record[2:10] = both32(lba)
        self.record[10:18] = both32(size)

    @property
    def path(self):
        if self.parent is None:
            return ""
        above = self.parent.entry.path
        return f"{above}/{self.name}" if above else self.name


class Directory:
    def __init__(self, image, entry):
        self.entry = entry
        entry.directory = self
        data = image.read(entry.lba, sectors(entry.size) * SECTOR)
        self.records = []
        pos = 0
        while pos < entry.size:
            length = data[pos]
            if not length:
                pos = (pos // SECTOR + 1) * SECTOR
                continue
            self.records.append(Entry(data[pos:pos + length], self))
            pos += length
        self.dirty = False
        for r in self.records:
            if r.is_dir and not r.special:
                Directory(image, r)

    def pack(self):
        """The records laid out as on disc: none crosses a sector."""
        out = bytearray()
        for r in self.records:
            if len(out) % SECTOR + len(r.record) > SECTOR:
                out += bytes(SECTOR - len(out) % SECTOR)
            out += r.record
        return bytes(out)

    def walk(self):
        yield self
        for r in self.records:
            if r.is_dir and not r.special:
                yield from r.directory.walk()


class Iso:
    def __init__(self, image):
        self.image = image
        pvd = image.read(16, SECTOR)
        if pvd[1:6] != b"CD001":
            sys.exit("not an ISO9660 image")
        self.volume_sectors = struct.unpack_from("<I", pvd, 80)[0]
        self.path_table_size = struct.unpack_from("<I", pvd, 132)[0]
        self.l_tables = [t for t in struct.unpack_from("<II", pvd, 140) if t]
        self.m_tables = [t for t in struct.unpack_from(">II", pvd, 148) if t]
        root = Entry(pvd[156:190], None)
        self.root = Directory(image, root)

    def files(self):
        return {r.path: r for d in self.root.walk() for r in d.records if not r.is_dir}

    def directories(self):
        return {d.entry.path: d for d in self.root.walk()}

    def extent_starts(self):
        out = set()
        for d in self.root.walk():
            out.add(d.entry.lba)
            out.update(r.lba for r in d.records if not r.special)
        return out

    def end(self):
        return max(r.lba + sectors(r.size) for d in self.root.walk() for r in d.records)

    def check_game_limits(self):
        """The game's boot-time walk must fit its table and read buffer."""
        entries = 0
        offset = 0
        for d in self.root.walk():
            entries += len(d.records) + 1
            size = d.entry.size
            start = (offset + 0x7F) & ~0x7F
            if start + sectors(size) * SECTOR > WALK_BUFFER:
                sys.exit(f"too many files: the game's directory read buffer overflows at "
                         f"'{d.entry.path or '/'}' (put new data in an archive instead)")
            offset += 0x100 + size
        if entries > MAX_TABLE_ENTRIES:
            sys.exit(f"too many files: {entries} directory entries, the game's table "
                     f"holds {MAX_TABLE_ENTRIES}")

    def write_directory(self, d, old_sectors):
        data = d.pack()
        pad = max(sectors(len(data)), old_sectors) * SECTOR - len(data)
        self.image.write(d.entry.lba, data + bytes(pad))

    def move_directory(self, d, new_lba):
        """Update every reference to a directory's extent (path tables and
        the records naming it); the records themselves are written later."""
        old = d.entry.lba
        d.entry.set_extent(new_lba, d.entry.size)
        for tables, fmt in ((self.l_tables, "<I"), (self.m_tables, ">I")):
            for table in tables:
                data = bytearray(self.image.read(table, self.path_table_size))
                pos = 0
                while pos < len(data):
                    if struct.unpack_from(fmt, data, pos + 2)[0] == old:
                        struct.pack_into(fmt, data, pos + 2, new_lba)
                    pos += 8 + data[pos] + (data[pos] & 1)
                self.image.write(table, data)

    def sync_references(self):
        """Make '.', '..' and the root record in the PVD agree with the
        directories' current extents."""
        for d in self.root.walk():
            me = d.entry
            above = d.entry.parent.entry if d.entry.parent else d.entry
            for record, target in ((d.records[0], me), (d.records[1], above)):
                if (record.lba, record.size) != (target.lba, target.size):
                    record.set_extent(target.lba, target.size)
                    d.dirty = True
        root = self.root.entry
        pvd = bytearray(self.image.read(16, SECTOR))
        if (struct.unpack_from("<I", pvd, 158)[0], struct.unpack_from("<I", pvd, 166)[0]) != (root.lba, root.size):
            pvd[156 + 2:156 + 18] = both32(root.lba) + both32(root.size)
            self.image.write(16, pvd)

    def set_volume_sectors(self, n):
        pvd = bytearray(self.image.read(16, SECTOR))
        pvd[80:88] = both32(n)
        self.image.write(16, pvd)
        self.volume_sectors = n


# --- UDF --------------------------------------------------------------------

def seal(descriptor, location=None):
    """Recompute a UDF descriptor's CRC and tag checksum."""
    d = bytearray(descriptor)
    if location is not None:
        struct.pack_into("<I", d, 12, location)
    length = struct.unpack_from("<H", d, 10)[0]
    struct.pack_into("<H", d, 8, binascii.crc_hqx(bytes(d[16:16 + length]), 0))
    d[4] = (sum(d[:16]) - d[4]) & 0xFF
    return bytes(d)


def tag_of(d):
    return struct.unpack_from("<H", d, 0)[0]


class UdfNode:
    def __init__(self, lbn, is_dir):
        self.lbn = lbn          # of the file entry, within the partition
        self.is_dir = is_dir
        self.children = {}


class Udf:
    """The UDF side of a bridge disc, as far as this tool changes it: one
    partition, short allocation descriptors, plain file entries."""

    def __init__(self, image):
        self.image = image
        anchor = image.read(256, SECTOR)
        if tag_of(anchor) != 2:
            sys.exit("no UDF anchor at sector 256")
        self.anchor = anchor
        main_len, main_at, reserve_len, reserve_at = struct.unpack_from("<IIII", anchor, 16)
        self.partition_descriptors = []
        logical = None
        for at, length in ((main_at, main_len), (reserve_at, reserve_len)):
            for lba in range(at, at + length // SECTOR):
                d = image.read(lba, SECTOR)
                if tag_of(d) == 5:
                    self.partition_descriptors.append(lba)
                    self.start = struct.unpack_from("<I", d, 188)[0]
                elif tag_of(d) == 6:
                    logical = d
        self.integrity = struct.unpack_from("<I", logical, 436)[0]
        fsd = self.block(struct.unpack_from("<I", logical, 252)[0])
        root = struct.unpack_from("<I", fsd, 404)[0]
        self.root = self.load(root, True)

    def block(self, lbn, n=1):
        return self.image.read(self.start + lbn, n * SECTOR)

    def put(self, lbn, data):
        self.image.write(self.start + lbn, data)

    def file_entry(self, lbn):
        d = self.block(lbn)
        if tag_of(d) != 261 or struct.unpack_from("<H", d, 34)[0] & 7:
            sys.exit(f"unsupported UDF file entry at block {lbn}")
        return bytearray(d)

    def extents(self, fe):
        ea, ad = struct.unpack_from("<II", fe, 168)
        return [struct.unpack_from("<II", fe, 176 + ea + i) for i in range(0, ad, 8)]

    def data(self, fe):
        out = b""
        for length, pos in self.extents(fe):
            out += self.block(pos, sectors(length & 0x3FFFFFFF))[:length & 0x3FFFFFFF]
        return out

    def load(self, lbn, is_dir):
        node = UdfNode(lbn, is_dir)
        if not is_dir:
            return node
        data = self.data(self.file_entry(lbn))
        pos = 0
        while pos + 38 <= len(data) and tag_of(data[pos:pos + 2]) == 257:
            chars, name_len = data[pos + 18], data[pos + 19]
            icb = struct.unpack_from("<I", data, pos + 24)[0]
            iu = struct.unpack_from("<H", data, pos + 36)[0]
            raw = data[pos + 38 + iu:pos + 38 + iu + name_len]
            if not chars & 0x0C:  # not the parent, not deleted
                name = raw[1:].decode("utf-16-be" if raw[0] == 16 else "latin-1")
                node.children[name] = self.load(icb, bool(chars & 2))
            pos += (38 + iu + name_len + 3) // 4 * 4
        return node

    def find(self, path):
        node = self.root
        for part in path.split("/") if path else []:
            node = node.children[part]
        return node

    def set_extent(self, fe, lbn, size):
        """Point a file entry at one run of blocks and seal it."""
        ea = struct.unpack_from("<I", fe, 168)[0]
        ads = bytearray()
        left, pos = size, lbn
        while left:
            n = min(left, 0x3FFFF800)
            ads += struct.pack("<II", n, pos)
            left -= n
            pos += n // SECTOR
        old = struct.unpack_from("<I", fe, 172)[0]
        if 176 + ea + len(ads) > SECTOR:
            sys.exit("file too large for one UDF file entry")
        fe[176 + ea:176 + ea + max(old, len(ads))] = ads + bytes(max(old - len(ads), 0))
        struct.pack_into("<I", fe, 172, len(ads))
        struct.pack_into("<Q", fe, 56, size)
        struct.pack_into("<Q", fe, 64, sectors(size))
        struct.pack_into("<H", fe, 10, 176 + ea + len(ads) - 16)
        return seal(fe)

    def replace(self, path, lba, size):
        node = self.find(path)
        self.put(node.lbn, self.set_extent(self.file_entry(node.lbn), lba - self.start, size))

    def add(self, path, lba, size, fe_lba):
        """A new file's entry at sector fe_lba. Returns what append_names
        needs to put it in its directory."""
        parent_path, _, name = path.rpartition("/")
        parent = self.find(parent_path)
        template = next(c for c in parent.children.values() if not c.is_dir) \
            if any(not c.is_dir for c in parent.children.values()) else None
        if template is None:
            template = self.any_file(self.root)
        fe = self.file_entry(template.lbn)
        lbn = fe_lba - self.start
        unique = self.next_unique_id()
        struct.pack_into("<Q", fe, 160, unique)
        struct.pack_into("<I", fe, 12, lbn)
        if struct.unpack_from("<I", fe, 168)[0] and tag_of(fe[176:178]) == 262:
            fe[176:200] = seal(fe[176:200], lbn)
        self.put(lbn, self.set_extent(fe, lba - self.start, size))
        parent.children[name] = UdfNode(lbn, False)
        return parent, name, lbn

    def any_file(self, node):
        for c in node.children.values():
            found = self.any_file(c) if c.is_dir else c
            if found:
                return found

    def append_names(self, parent, names, allocate):
        """Append file identifier descriptors, (name, entry block) each, to a
        directory. It stays where it is while it fits its own blocks: what
        follows it in the partition is other metadata."""
        fe = self.file_entry(parent.lbn)
        data = bytearray(self.data(fe))
        length, pos = self.extents(fe)[0]
        for name, lbn in names:
            raw = b"\x08" + name.encode("ascii")
            size = (38 + len(raw) + 3) // 4 * 4
            fid = bytearray(size)
            fid[:8] = data[:8]  # tag id 257, version, serial
            struct.pack_into("<H", fid, 10, size - 16)
            struct.pack_into("<HBBIIH", fid, 16, 1, 0, len(raw), SECTOR, lbn, 0)
            fid[38:38 + len(raw)] = raw
            data += fid
        if sectors(len(data)) > sectors(length):
            pos = allocate(sectors(len(data))) - self.start
        # a descriptor's tag records the block it starts in
        at = 0
        while at < len(data):
            iu = struct.unpack_from("<H", data, at + 36)[0]
            n = (38 + iu + data[at + 19] + 3) // 4 * 4
            data[at:at + n] = seal(data[at:at + n], pos + at // SECTOR)
            at += n
        self.put(pos, bytes(data) + bytes(sectors(len(data)) * SECTOR - len(data)))
        self.put(parent.lbn, self.set_extent(fe, pos, len(data)))

    def next_unique_id(self):
        d = bytearray(self.image.read(self.integrity, SECTOR))
        unique = struct.unpack_from("<Q", d, 40)[0]
        struct.pack_into("<Q", d, 40, unique + 1)
        partitions = struct.unpack_from("<I", d, 72)[0]
        files = 80 + 8 * partitions + 32
        struct.pack_into("<I", d, files, struct.unpack_from("<I", d, files)[0] + 1)
        self.image.write(self.integrity, seal(d))
        return unique

    def resize(self, total):
        """The image now has `total` sectors, the last one the second anchor."""
        length = total - 1 - self.start
        for lba in self.partition_descriptors:
            d = bytearray(self.image.read(lba, SECTOR))
            struct.pack_into("<I", d, 192, length)
            self.image.write(lba, seal(d))
        d = bytearray(self.image.read(self.integrity, SECTOR))
        partitions = struct.unpack_from("<I", d, 72)[0]
        struct.pack_into("<I", d, 80 + 4 * partitions, length)
        self.image.write(self.integrity, seal(d))
        self.image.write(total - 1, seal(self.anchor, total - 1))


# --- building ---------------------------------------------------------------

def copy_image(source, target):
    """A copy that shares blocks with the original where the file system can."""
    with open(source, "rb") as a, open(target, "wb") as b:
        left = os.fstat(a.fileno()).st_size
        try:
            while left:
                left -= os.copy_file_range(a.fileno(), b.fileno(), left)
        except (AttributeError, OSError):
            a.seek(0)
            b.seek(0)
            while chunk := a.read(1 << 22):
                b.write(chunk)


def build(base, out, files):
    """files: {disc path: host path}."""
    out = Path(out)
    if out.exists() and out.samefile(base):
        sys.exit("the output must not be the original image")
    out.parent.mkdir(parents=True, exist_ok=True)
    copy_image(base, out)
    report = []
    with open(out, "r+b") as f:
        image = Image(f)
        iso = Iso(image)
        udf = Udf(image)
        existing = iso.files()
        directories = iso.directories()
        by_upper = {p.upper(): p for p in existing}

        changes, additions = [], []
        for path, host in sorted(files.items()):
            data = Path(host).read_bytes()
            known = by_upper.get(path.upper())
            if known:
                e = existing[known]
                if len(data) == e.size and image.read(e.lba, e.size) == data:
                    continue
                changes.append((known, e, data))
            else:
                additions.append((path.upper(), data))
        if not changes and not additions:
            return ["no file differs: the image is the original"]

        end = iso.end()
        starts = sorted(iso.extent_starts() | {udf.start, end})

        def room(lba, used):
            """Sectors available at lba: up to whatever comes next."""
            after = [s for s in starts if s > lba]
            return after[0] - lba if after else used

        def allocate(n):
            nonlocal end
            at, end = end, end + n
            if end >= MAX_SECTORS:
                sys.exit("the image would not fit a single-layer DVD")
            image.write(at, bytes(n * SECTOR))
            return at

        def place(data, lba=None, old_size=0):
            """Write a file's data, at lba if it fits there; return where."""
            old = sectors(old_size)
            need = sectors(len(data))
            if lba is None or (need > old and need > room(lba, old)):
                lba = allocate(need)
                old = 0
            image.write(lba, data + bytes(max(need, old) * SECTOR - len(data)))
            return lba

        for path, entry, data in changes:
            old_lba, old_size = entry.lba, entry.size
            lba = place(data, old_lba, old_size)
            entry.set_extent(lba, len(data))
            entry.parent.dirty = True
            udf.replace(path, lba, len(data))
            moved = f"moved from sector {old_lba} to {lba}" if lba != old_lba else "in place"
            report.append(f"{path}: {old_size} -> {len(data)} bytes, {moved}")

        grown, names = {}, {}
        for path, data in additions:
            parent_path, _, name = path.rpartition("/")
            if parent_path not in directories:
                sys.exit(f"{path}: no directory {parent_path} on the disc")
            stem, _, ext = name.partition(".")
            if len(name) > MAX_NAME or len(stem) > 8 or len(ext) > 3 or \
                    not all(c.isalnum() or c == "_" for c in stem + ext):
                sys.exit(f"{path}: new files need an 8.3 name of letters, digits and _")
            d = directories[parent_path]
            grown.setdefault(parent_path, (d, sectors(d.entry.size)))
            lba = place(data)
            identifier = f"{name};1".encode("ascii")
            template = d.records[0].record
            record = bytearray(33 + len(identifier) + (1 - len(identifier) % 2))
            record[0] = len(record)
            record[18:25] = template[18:25]  # date
            record[28:32] = template[28:32]  # volume sequence number
            record[32] = len(identifier)
            record[33:33 + len(identifier)] = identifier
            entry = Entry(record, d)
            entry.set_extent(lba, len(data))
            d.records.append(entry)
            d.dirty = True
            fe_lba = allocate(1)
            parent, name, lbn = udf.add(path, lba, len(data), fe_lba)
            names.setdefault(parent_path, (parent, []))[1].append((name, lbn))
            report.append(f"{path}: new, {len(data)} bytes at sector {lba}")

        for parent, new in names.values():
            udf.append_names(parent, new, allocate)

        for d, old_sectors in grown.values():
            size = len(d.pack())
            d.entry.set_extent(d.entry.lba, size)
            if sectors(size) > room(d.entry.lba, old_sectors):
                iso.move_directory(d, allocate(sectors(size)))
                report.append(f"directory {d.entry.path or '/'}: moved to sector {d.entry.lba}")
            if d.entry.parent:
                d.entry.parent.dirty = True

        iso.sync_references()
        for path, d in iso.directories().items():
            if d.dirty:
                # zero only sectors that are the directory's own
                old = grown.get(path, (None, sectors(d.entry.size)))[1]
                if d.entry.lba not in starts:
                    old = 0
                iso.write_directory(d, old)
        iso.check_game_limits()

        if end > iso.volume_sectors - 1:
            total = (end + 1 + 15) // 16 * 16
            image.write(end, bytes((total - end) * SECTOR))
            iso.set_volume_sectors(total)
            udf.resize(total)
            report.append(f"volume grew to {total} sectors")
    return report


def verify(out, files):
    """Read the result back through both file systems."""
    with open(out, "rb") as f:
        image = Image(f)
        iso = Iso(image)
        udf = Udf(image)
        iso.check_game_limits()
        found = {p.upper(): (p, e) for p, e in iso.files().items()}
        for path, host in files.items():
            data = Path(host).read_bytes()
            known, e = found[path.upper()]
            if image.read(e.lba, e.size) != data:
                sys.exit(f"verify: {path} differs in ISO9660")
        for path, e in (found[p.upper()] for p in found):
            fe = udf.file_entry(udf.find(path).lbn)
            length = sum(n & 0x3FFFFFFF for n, _ in udf.extents(fe))
            first = udf.extents(fe)[0][1] + udf.start if e.size else e.lba
            if (length, first) != (e.size, e.lba):
                sys.exit(f"verify: {path}: UDF says {length} bytes at {first}, "
                         f"ISO9660 {e.size} at {e.lba}")


def sha1(path):
    h = hashlib.sha1()
    with open(path, "rb") as f:
        while chunk := f.read(1 << 22):
            h.update(chunk)
    return h.hexdigest()


def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    p.add_argument("base", help="the original disc image (only read)")
    p.add_argument("out", help="the image to write")
    p.add_argument("--build", help="directory with the built code files")
    p.add_argument("--files", help="directory tree of files to replace or add")
    p.add_argument("--identical", action="store_true",
                   help="fail unless the result equals the original")
    p.add_argument("pairs", nargs="*", metavar="PATH=HOSTFILE")
    args = p.parse_args()

    files = {}
    if args.build:
        for b in BINARIES:
            host = Path(args.build) / b.path
            if not host.is_file():
                sys.exit(f"{host}: missing (run make check first)")
            files[b.path] = host
    if args.files:
        top = Path(args.files)
        for host in sorted(top.rglob("*")):
            if host.is_file():
                files[host.relative_to(top).as_posix()] = host
    for pair in args.pairs:
        path, sep, host = pair.partition("=")
        if not sep:
            sys.exit(f"expected PATH=HOSTFILE, got {pair}")
        files[path] = host

    for line in build(args.base, args.out, files):
        print(line)
    verify(args.out, files)
    print(f"wrote {args.out}: {len(files)} files verified")
    if args.identical:
        if sha1(args.base) != sha1(args.out):
            sys.exit("the image differs from the original")
        print("byte-identical to the original")


if __name__ == "__main__":
    main()
