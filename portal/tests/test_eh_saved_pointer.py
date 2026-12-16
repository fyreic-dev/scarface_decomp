"""An exception-frame slot can remain busy even when no C++ local names it."""
import starter_synth as S


def frame(alternative, objects=()):
    lf = S.Lifter("example", None, b"", [])
    lf.depth = lf.local_size = 0
    lf.eh = {"objects": objects}
    lf.eh_hints = set()
    lf.eh_new_layout = alternative
    lf.do_eh(None, "state")
    return lf


def cleanup(state, prev, calls, at="-0x10"):
    return dict(kind="delete", state=state, back_to=prev, calls=hex(calls), at=at, then="call")


def test_pointer_limits_local_only_in_an_extra_reading():
    for extra, size in ((False, 8), (True, 4)):
        lf = frame(extra, [cleanup(1, 0, 0x420000)])
        lf.locals = {}
        lf.eh_local = {"local_14": dict(slot=-20, type="Guard", built=True)}
        lf.eh_types = {"Guard": dict(size=0)}
        S.eh_sizes(lf)
        assert lf.eh_types["Guard"]["size"] == size
        assert lf.eh_hints == {"new_layout"}


def test_unrelated_slot_does_not_change_the_bound():
    lf = frame(True, [cleanup(1, 0, 0x420000, "-0x18")])
    lf.locals = {}
    lf.eh_local = {"local_14": dict(slot=-20, type="Guard", built=True)}
    lf.eh_types = {"Guard": dict(size=0)}
    S.eh_sizes(lf)
    assert lf.eh_types["Guard"]["size"] == 8
    assert not lf.eh_hints


def test_reuse_with_different_back_edges():
    objs = [cleanup(1, 0, 0x410000), cleanup(3, 2, 0x420000)]
    for extra in (False, True):
        lf = frame(extra, objs)
        assert lf.eh_hints == {"new_layout"}
        lf.eh_state = 0
        assert lf.eh_cleanup_for(-16) == (0x410000 if extra else 0x420000)
        lf.eh_state = 2
        assert lf.eh_cleanup_for(-16) == 0x420000


def test_ambiguous_or_absent_back_edge_uses_original_reading():
    lf = frame(True, [cleanup(1, 0, 0x410000), cleanup(3, 0, 0x420000)])
    for state in [0, 7]:
        lf.eh_state = state
        assert lf.eh_cleanup_for(-16) == 0x420000
