"""Issue #435 section 4: PC functions in 0x00649570..0x00702E14 were built without /EHsc and
never have an exception frame, so the checker tries the flag set without /EHsc for them when
their own bytes show none (0x0064AC70 matches 1340/1340 only that way)."""
import pytest

from conftest import needs_pc
import msvc_verify as MV

FLAGS = "/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4"
TARGET = b"\x90" * 16


def test_pc_in_the_no_eh_range_also_tries_without_ehsc(monkeypatch):
    monkeypatch.setattr(MV, "has_eh_frame", lambda target: False)
    assert MV.flag_options("pc", FLAGS, TARGET, va=0x0064AC70) == [
        FLAGS,
        FLAGS.replace("/G6", "/G7"),
        FLAGS.replace(" /EHsc", ""),
        FLAGS.replace("/G6", "/G7").replace(" /EHsc", ""),
    ]


def test_pc_below_the_range_is_unchanged(monkeypatch):
    monkeypatch.setattr(MV, "has_eh_frame", lambda target: False)
    assert MV.flag_options("pc", FLAGS, TARGET, va=0x00488200) == \
        [FLAGS, FLAGS.replace("/G6", "/G7")]


def test_pc_in_range_with_an_eh_frame_is_unchanged(monkeypatch):
    monkeypatch.setattr(MV, "has_eh_frame", lambda target: True)
    assert MV.flag_options("pc", FLAGS, TARGET, va=0x0064AC70) == \
        [FLAGS, FLAGS.replace("/G6", "/G7")]


def test_no_va_keeps_the_legacy_behaviour():
    assert MV.flag_options("pc", FLAGS, TARGET) == [FLAGS, FLAGS.replace("/G6", "/G7")]


@needs_pc
def test_flags_for_the_proof_function_include_the_no_ehsc_set():
    import sys
    from pathlib import Path

    sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
    import agent

    img = agent.image("pc")
    if img.reference is None:
        pytest.skip("0x0064AC70 is in the encrypted region; needs the optional PC reference copy")
    task = agent.find("pc", 0x0064AC70)
    tb = img.read(0x0064AC70, int(task["size"]))
    sets = agent.flags_for(task, tb)
    assert any("/EHsc" not in s and "/G7" in s for s in sets), sets
    below = agent.find("pc", 0x00488200)
    below_sets = agent.flags_for(below, img.read(0x00488200, int(below["size"])))
    assert all("/EHsc" in s for s in below_sets), below_sets
