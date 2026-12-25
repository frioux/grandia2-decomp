"""Sony PS-ADPCM (SPU / VAG frames) decoder and WAV writer. Stdlib only.

A frame is 16 bytes: (filter << 4 | shift), flags, then 14 bytes holding 28
4-bit samples, low nibble first. Flag bit 0 marks the last frame of a sample;
a flag byte of exactly 7 is a silent terminator frame that is never played.
"""

import array
import sys
import wave

FRAME = 16
SAMPLES_PER_FRAME = 28
_FILTERS = ((0, 0), (60, 0), (115, -52), (98, -55), (122, -60))


def decode(data, state=(0, 0), out=None):
    """Decode whole frames of one channel; returns (array('h'), state)."""
    if out is None:
        out = array.array("h")
    s1, s2 = state
    append = out.append
    for pos in range(0, len(data) - FRAME + 1, FRAME):
        shift = data[pos] & 15
        if shift > 12:  # reserved values behave as 9 on the SPU
            shift = 9
        f0, f1 = _FILTERS[min(data[pos] >> 4, 4)]
        up = 12 - shift
        for byte in data[pos + 2 : pos + FRAME]:
            for nibble in (byte & 15, byte >> 4):
                if nibble > 7:
                    nibble -= 16
                sample = (nibble << up) + ((s1 * f0 + s2 * f1 + 32) >> 6)
                if sample > 32767:
                    sample = 32767
                elif sample < -32768:
                    sample = -32768
                append(sample)
                s2, s1 = s1, sample
    return out, (s1, s2)


def sample_extent(data, offset, limit):
    """Bytes of the one-shot sample at `offset`, ending at its end flag."""
    pos = offset
    while pos + FRAME <= limit:
        flags = data[pos + 1]
        if flags == 7:
            break
        pos += FRAME
        if flags & 1:
            break
    return data[offset:pos]


def decode_interleaved(data, channels, block):
    """Decode channel-interleaved ADPCM into interleaved PCM."""
    if channels == 1:
        return decode(data)[0]
    outs = [array.array("h") for _ in range(channels)]
    states = [(0, 0)] * channels
    for start in range(0, len(data), block * channels):
        chunk = data[start : start + block * channels]
        # A short final group is split evenly between the channels.
        step = block if len(chunk) == block * channels else len(chunk) // channels
        for ch in range(channels):
            part = chunk[ch * step : (ch + 1) * step]
            states[ch] = decode(part, states[ch], outs[ch])[1]
    frames = min(len(o) for o in outs)
    merged = array.array("h", bytes(2 * frames * channels))
    for ch in range(channels):
        merged[ch::channels] = outs[ch][:frames]
    return merged


def write_wav(path, pcm, rate, channels=1):
    if sys.byteorder == "big":
        pcm = array.array("h", pcm)
        pcm.byteswap()
    with wave.open(str(path), "wb") as wav:
        wav.setnchannels(channels)
        wav.setsampwidth(2)
        wav.setframerate(rate)
        wav.writeframes(pcm.tobytes())
