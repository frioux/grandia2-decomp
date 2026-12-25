"""Parsers for the Grandia II (PS2, SLUS-20194) audio containers.

See AUDIO_FORMATS.md. Everything here only locates data; decoding is in
audio_adpcm.py.
"""

import mmap
import struct
from dataclasses import dataclass
from pathlib import Path

import audio_adpcm

SECTOR = 2048
INTERLEAVE = 2048


@dataclass
class Stream:
    """One entry of STZ.IDX, pointing at a header sector inside GR2.STZ."""

    index: int
    number: int  # the 11-bit stream number stored beside the sector
    flag: int  # top bit of the index word
    offset: int  # byte offset of the header sector
    channels: int
    rate: int
    loop_start: int  # byte offset of the loop point; SECTOR when not looping
    size: int  # ADPCM bytes following the header sector
    samples: int  # per channel
    ticks: int  # length in 60 Hz frames, 0 when the game does not time it

    @property
    def looping(self):
        return self.loop_start > SECTOR


@dataclass
class Sample:
    """One program of one SEB sound bank."""

    source_file: str
    offset: int  # byte offset of the ADPCM data inside source_file
    size: int
    entry: int  # AFS entry number, 0 for a bare .SEB file
    bank: int
    slot: int
    program: int
    sound: int
    pitch: int
    ticks: int
    data: bytes

    @property
    def rate(self):
        rate = round(self.pitch * 48000 / 4096)
        # Pitch 0x759 is how 22050 Hz (and 0x3ac, 11025 Hz) round on the SPU2.
        for nominal in (11025, 22050, 44100):
            if abs(rate - nominal) <= nominal // 200:
                return nominal
        return rate


def _stream_header(data, offset):
    words = struct.unpack_from("<9I", data, offset)
    channels, rate, _, _, loop_start, _, size, samples, ticks = words
    if channels not in (1, 2) or not 8000 <= rate <= 48000:
        raise ValueError(f"no stream header at {offset:#x}")
    return channels, rate, loop_start, size, samples, ticks


def read_streams(disc):
    """All streams listed in STZ.IDX, in index order."""
    disc = Path(disc)
    index = (disc / "STZ.IDX").read_bytes()
    streams = []
    with open(disc / "GR2.STZ", "rb") as handle:
        for number, (word,) in enumerate(struct.iter_unpack("<I", index)):
            if word == 0xFFFFFFFF:
                break
            offset = (word & 0xFFFFF) * SECTOR
            handle.seek(offset)
            header = _stream_header(handle.read(36), 0)
            streams.append(Stream(number, word >> 20 & 0x7FF, word >> 31, offset, *header))
    return streams


def stream_pcm(disc, stream):
    with open(Path(disc) / "GR2.STZ", "rb") as handle:
        handle.seek(stream.offset + SECTOR)
        data = handle.read(stream.size)
    pcm = audio_adpcm.decode_interleaved(data, stream.channels, INTERLEAVE)
    return pcm[: stream.samples * stream.channels]


def _is_audio_sector(sector):
    """True for a sector of SPU stream data: 128 sane frames flagged "looping"."""
    heads = sector[0::16]
    return (
        sector[1::16].count(2) >= 120
        and all(h & 15 <= 12 and h >> 4 <= 4 for h in heads)
    )


def movie_audio(path):
    """(header fields, ADPCM bytes) of the sound track of a LOGO/*.MOV file.

    The file is a stream header sector, then an MPEG-2 program stream (video)
    with chunks of ADPCM inserted at arbitrary sector boundaries, even in the
    middle of a pack. Audio sectors are therefore recognised by content.
    """
    data = Path(path).read_bytes()
    channels, rate, _, size, samples, ticks = _stream_header(data, 0)
    audio = bytearray()
    for pos in range(SECTOR, len(data), SECTOR):
        sector = data[pos : pos + SECTOR]
        if _is_audio_sector(sector):
            audio += sector
    # The final block may be a partial one, padded with unflagged silence.
    if not 0 <= size - len(audio) < 4 * SECTOR and len(audio) < size:
        raise ValueError(f"{path}: found {len(audio)} of {size} audio bytes")
    return (channels, rate, size, samples, ticks), bytes(audio[:size])


def afs_entries(data):
    """(offset, size) pairs of an AFS archive, or one pair for a bare file."""
    if data[:4] != b"AFS\0":
        return [(0, len(data))]
    count = struct.unpack_from("<I", data, 4)[0]
    return [struct.unpack_from("<II", data, 8 + 8 * i) for i in range(count)]


def _bank_at(data, start, end):
    """Size of the SEB bank starting at `start`, or 0 if there is none."""
    bank, slot, count, size = struct.unpack_from("<4I", data, start)
    # Real bank numbers are at least 29; smaller ones are chance matches.
    if not (bank >= 16 and 0 < count <= 448 and slot < 16 and 0x800 < size <= end - start):
        return 0
    if struct.unpack_from("<I", data, start + 0x800)[0] != count * 16:
        return 0
    return size


def _bank_samples(source_file, entry, start, bank_data):
    bank, slot, count, size = struct.unpack_from("<4I", bank_data)
    sounds = struct.unpack_from(f"<{count}I", bank_data, 16)
    for program in range(count):
        offset, pitch, ticks = struct.unpack_from("<IHH", bank_data, 0x800 + 16 * program)
        data = audio_adpcm.sample_extent(bank_data, 0x800 + offset, size)
        if not pitch or not data:
            continue  # unused program slot
        yield Sample(source_file, start + 0x800 + offset, len(data), entry, bank,
                     slot, program, sounds[program], pitch, ticks, bytes(data))


def read_banks(disc):
    """Every sample of every SEB bank, bare or embedded in an AFS archive."""
    disc = Path(disc)
    paths = sorted(disc.glob("*/*.AFS")) + sorted(disc.glob("DATA/*.SEB"))
    for path in paths:
        with open(path, "rb") as handle, mmap.mmap(handle.fileno(), 0, access=mmap.ACCESS_READ) as data:
            name = path.relative_to(disc).as_posix()
            for entry, (offset, length) in enumerate(afs_entries(data)):
                end = offset + length
                # Banks sit at 16-byte boundaries, sometimes inside a sub-archive.
                for start in range(offset, end - 0x810, 16):
                    size = _bank_at(data, start, end)
                    if size:
                        yield from _bank_samples(name, entry, start, data[start : start + size])
