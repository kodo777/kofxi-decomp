"""Data ranges of a merged unit (scripts/filemerge.py): ranges only zero padding apart (alignment, < 16 bytes) are one section,
since one object has one .rodata range (0x131170's units' 0x3DC550-0x3DC58C and 0x3DC590-0x3DC5A8, 2027-01-01). Kept apart
from filemerge.py so test-batch's mergezeropad scenario can check the rule on synthetic bytes too."""


def join(ranges, byte_at):
    """ranges [(start, end)] sorted or not; byte_at(lo, hi) -> the bytes in [lo, hi). Returns (merged ranges, None) or
    (None, (a, b)) for the first overlapping pair a, b."""
    mr = []
    for s, e in sorted(ranges):
        if mr and s < mr[-1][1]: return None, (mr[-1], (s, e))
        if mr and mr[-1][1] <= s < mr[-1][1] + 16 and not any(byte_at(mr[-1][1], s)): mr[-1] = (mr[-1][0], e)
        else: mr.append((s, e))
    return mr, None
