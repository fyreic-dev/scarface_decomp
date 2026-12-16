"""Small exception-frame examples that run without a PC image or compiler."""
import starter_synth as S


def _at_call(insns):
    lf = S.Lifter("sub_00401000", None, b"", insns)
    lf.i = 0
    lf.reg = {}
    lf.vars = set()
    lf.live_after = [set()]
    lf.ecx_set = False
    lf.calls_made = 0
    lf.local_size = 0
    return lf


def test_slot_reuse_retains_each_lifetime_and_ends_the_first_scope():
    lf = _at_call([])
    lf.eh_hints = set()
    lf.eh_slot_reuse = True
    address = S.AddrOf(S.Local("local_20"))
    lf._eh_record_local("local_20", -32, {"state": 0, "calls": "0x00403000"})
    assert not lf.eh_hints
    lf._eh_record_local("local_20", -32, {"state": 1, "calls": "0x00405000"})
    assert lf.eh_hints == {"slots"}

    def call(target, free):
        x = S.Insn(0, 5, "call 0")
        x.ext = f"sub_{target:08X}"
        return lf.eh_local_call(x, address, [], free=free)

    assert call(0x00402000, True)
    assert not call(0x00404000, True)   # a call on the live object is not another constructor
    assert call(0x00403000, False)
    assert call(0x00404000, True)
    assert call(0x00405000, False)
    S.scope_locals(lf, lf.stmts)
    block, ctor, end = lf.stmts
    assert isinstance(block, S.SBlock) and block.kind == "scope"
    assert block.body[0].name == ctor.name == "local_20"
    assert block.body[0].obj is block.body[1].obj
    assert end.obj is ctor.obj and end.obj is not block.body[0].obj


def test_demoted_slot_drops_every_lifetime():
    lf = S.Lifter("sub_00401000", None, b"", [])
    lf.eh_slot_reuse = True
    lf.skip_locals = {"local_20"}
    for state in (0, 1):
        lf._eh_record_local("local_20", -32, {"state": state, "calls": "0x00403000"})
    assert not lf.eh_local


def test_ret_n_consumes_borrowed_arguments_only_in_depth_reading(monkeypatch):
    monkeypatch.setattr(S, "callee_pops", lambda game, symbol: 12)
    for depth_fix in (False, True):
        x = S.Insn(0, 5, "call 0")
        lf = _at_call([x])
        lf.depth = 16
        lf.eh_hints = set()
        lf.eh_depth_fix = depth_fix
        lf.pushes = [(None, S.Num(v)) for v in range(4)]
        lf.used_pushes = lf.pushes[:2]
        args, caller_pops = lf.args_for_call(x)
        assert not caller_pops and lf.eh_hints == {"depth"}
        assert [v.v for v in args] == ([3, 2, 1] if depth_fix else [3, 2])
        assert lf.depth == (4 if depth_fix else 8)
        assert lf.used_pushes == lf.pushes


def test_merged_cleanup_counts_borrowed_slots_without_passing_them_twice(monkeypatch):
    monkeypatch.setattr(S, "callee_pops", lambda game, symbol: None)
    insns = [S.Insn(i, 1, text) for i, text in enumerate(
        ("call edi", "push 3", "call esi", "add esp, 16", "ret"))]
    lf = _at_call(insns)
    lf.depth = 12
    lf.eh_depth_fix = True
    lf.pushes = [(None, S.Num(v)) for v in range(3)]
    lf.used_pushes = lf.pushes[:1]
    args, caller_pops = lf.args_for_call(insns[0])
    assert caller_pops
    assert [v.v for v in args] == [2, 1]
    assert lf.depth == 12 and lf.used_pushes == lf.pushes
