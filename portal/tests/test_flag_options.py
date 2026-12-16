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


def test_pc_recorded_order_is_unchanged(monkeypatch):
    monkeypatch.setattr(MV, "has_eh_frame", lambda target: False)
    assert MV.flag_options("pc", FLAGS, TARGET, va=0x00488200) == \
        [FLAGS, FLAGS.replace("/G6", "/G7")]


def test_pc_in_range_with_an_eh_frame_is_unchanged(monkeypatch):
    monkeypatch.setattr(MV, "has_eh_frame", lambda target: True)
    assert MV.flag_options("pc", FLAGS, TARGET, va=0x0064AC70) == \
        [FLAGS, FLAGS.replace("/G6", "/G7")]


def test_no_va_keeps_the_legacy_behaviour():
    assert MV.flag_options("pc", FLAGS, TARGET) == [FLAGS, FLAGS.replace("/G6", "/G7")]


@pytest.mark.parametrize("va,fast", [(None, False), (0x00400FFF, False), (0x00401000, True),
                                     (0x006433DF, True), (0x006433E0, False), (0x00649520, False)])
def test_auto_order_changes_only_for_game_code(va, fast):
    legacy = MV.flag_options("pc", FLAGS, TARGET, va=va)
    assert MV.flag_options("pc", FLAGS, TARGET, va=va, automatic=True) == (legacy[::-1] if fast else legacy)


def test_auto_order_leaves_custom_and_library_profiles_alone():
    for b, flags, target, va in (("pc", FLAGS, TARGET, 0x0064AC70), ("pc", FLAGS, None, 0x00401000),
                                 ("pc", "/O2 /G6", TARGET, 0x00401000), ("pc", MV.PC_G7, TARGET, 0x00401000),
                                 ("xb", FLAGS, TARGET, 0x00401000), ("proto", FLAGS, TARGET, 0x00401000)):
        assert MV.flag_options(b, flags, target, va, automatic=True) == MV.flag_options(b, flags, target, va)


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
