"""
portal/tools/eh_frames.py, the reader behind reports/eh_frames_pc.json: which functions push which
exception-frame stub in their prologue.
"""
import struct

import pytest

from conftest import needs_pc

import eh_frames as E


class _Sec:
    def __init__(self, va, size):
        self.va, self.raw_size = va, size


class _Img:
    """Just enough of BinaryImage: one code section at the start of the game's range."""

    def __init__(self, code: bytes):
        self.code = code

    def section_of(self, va):
        return _Sec(E.GAME[0], len(self.code))

    def read(self, va, n):
        o = va - E.GAME[0]
        return self.code[o:o + n]


def test_both_prologue_orders_are_read():
    lo = E.GAME[0]
    info = 0x007A0000
    stub = lo + 0x80
    s = struct.pack("<I", stub)
    code = bytearray(b"\xCC" * 0x100)
    # 0x00: push -1; push stub; mov eax, fs:[0]
    code[0x00:0x0D] = b"\x6A\xFF\x68" + s + b"\x64\xA1\x00\x00\x00\x00"
    # 0x20: mov eax, fs:[0]; push -1; push stub (0x00540C50's order)
    code[0x20:0x2D] = b"\x64\xA1\x00\x00\x00\x00\x6A\xFF\x68" + s
    # 0x40: push -1; mov eax, fs:[0]; push stub (0x0050A3E0's order, missed before)
    code[0x40:0x4D] = b"\x6A\xFF\x64\xA1\x00\x00\x00\x00\x68" + s
    # the stub: mov eax, FuncInfo; jmp handler
    code[0x80:0x8A] = b"\xB8" + struct.pack("<I", info) + b"\xE9\x00\x00\x00\x00"
    stubs, owners = E.stubs_and_owners(_Img(bytes(code)), {info: (1, 0, 0, 0)})
    assert stubs == {stub: info}
    assert owners[stub] == [lo + 0x00, lo + 0x26, lo + 0x40]
    starts = [lo, lo + 0x20, lo + 0x40]
    assert [E.owner_of(starts, at) for at in owners[stub]] == starts


@needs_pc
def test_the_game_frames_with_the_fs_load_between_the_pushes_are_listed(monkeypatch):
    monkeypatch.delenv("SCARFACE_PC_OFFICIAL_ONLY", raising=False)    # the generator reads the game's own code
    if E.load().reference is None:
        pytest.skip("the game's code is encrypted in the official file; this needs the optional reference copy")
    fns = E.build()["functions"]
    for va in ("0x0050A3E0", "0x0043E2F0", "0x0060EB80", "0x00540C50"):
        assert va in fns, va
    assert fns["0x0050A3E0"]["states"] == 8
    assert len(fns) >= 2763
