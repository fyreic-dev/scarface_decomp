"""Compiler-independent controls for optional expression readings (issue #435 section 3.7)."""
import starter_synth as S


def test_basic_straight_line_code_does_not_pay_for_control_flow_readings():
    assert list(S._expression_readings(["| push eax", "| ret"])) == []
    assert list(S._expression_readings(["| add ebp, 52", "| push ebp"])) == ["reg_update"]


def test_pending_register_offsets_do_not_cross_a_branch():
    lf = S.Lifter("sub_00401000", None, b"", [])
    lf.reg_update = True
    lf.vars = {"ebp"}
    lf.i, lf.block_of, lf.blocks = 0, [0], [(0, 1)]
    lf.reg = {"ebp": S.Var("r_ebp")}
    lf.var_val = {}
    lf.live_after = [{"ebp"}]
    assert not lf._defer_offset("ebp", 52)
    assert isinstance(lf.reg_val("ebp"), S.Var)
    lf.live_after = [set()]
    assert lf._defer_offset("ebp", 52)
    assert lf.reg_val("ebp") is lf.get_reg(S.Reg("ebp"))
    assert lf.reg_val("ebp").b.v == 52
    assert lf._defer_offset("ebp", -52)
    assert isinstance(lf.reg_val("ebp"), S.Var)


def test_loop_guard_must_skip_exactly_the_loop_and_preserve_setup_side_effects():
    i, count = S.Var("i"), S.Var("n")
    loop = [S.SAssign(i, S.Num(0)), S.SIf(S.Cmp("==", count, S.Num(0)), "exit"),
            S.SLabel("head"), S.SAssign(S.Var("last"), i), S.SAssign(i, S.Num(1), "+="),
            S.SIf(S.Cmp("<", i, count, unsigned=True), "head"), S.SLabel("exit")]
    assert isinstance(S.fold_loopcounter(loop, None)[0], S.SFor)
    write = S.SAssign(S.Field(4, 4, "int"), S.Num(1))
    for pos in (2, 5, 6):
        extra = S.SAssign(S.Var("j"), i) if pos == 5 else write
        altered = loop[:pos] + [extra] + loop[pos:]
        assert S.fold_loopcounter(altered, None) == altered
    outside = [S.SGoto("head")] + loop
    assert S.fold_loopcounter(outside, None) == outside


def test_only_fold_zero_arm_when_lookup_has_no_old_pointer_read():
    p = S.Var("p")
    lookup = [S.SIf(S.Var("missing"), "zero"), S.SAssign(p, S.Arg(1)),
              S.SIf(S.Cmp("!=", p, S.Num(0)), "read"), S.SLabel("zero"),
              S.SAssign(p, S.Num(0)), S.SGoto("end"), S.SLabel("read"),
              S.SAssign(p, S.Deref(p, 4, "int")), S.SLabel("end")]
    assert isinstance(S.fold_zeroarm(lookup, None)[-1].rhs, S.Cond)
    lookup[1] = S.SAssign(p, S.Bin("+", p, S.Num(1)))
    assert S.fold_zeroarm(lookup, None) == lookup


def _pair_test(high, low):
    hi = S.SDef("high", S.Bin("&", S.Field(4, 4, "int"), high))
    hi.uses = 1
    lo = S.Bin("&", S.Field(0, 4, "int"), low)
    return [hi, S.SIf(S.Cmp("!=", lo, S.Num(0)), "yes"), S.SIf(S.Cmp("==", S.Temp(hi), S.Num(0)), "no"),
            S.SLabel("yes"), S.SRet(S.Num(1), None), S.SLabel("no"), S.SRet(S.Num(0), None)]


def test_wide_test_requires_both_memory_pairs_and_nonzero_low_path():
    pair = _pair_test(S.Field(12, 4, "int"), S.Field(8, 4, "int"))
    folded = S.fold_int64_zero(pair)
    assert len(folded) == 1 and isinstance(folded[0], S.SRet)
    assert folded[0].val.b.a.size == folded[0].val.b.b.size == 8
    pair[1].cond.op = "=="
    assert S.fold_int64_zero(pair) == pair
    split = _pair_test(S.Field(16, 4, "int"), S.Field(8, 4, "int"))
    assert S.fold_int64_zero(split) == split


def test_unknown_register_alone_does_not_prove_a_sign_extension():
    pair = _pair_test(S.Unknown("edx"), S.Var("x"))
    assert S.fold_int64_zero(pair) == pair
    other = [S.SComment("TODO: cdq")] + _pair_test(S.Unknown("ecx"), S.Var("x"))
    assert S.fold_int64_zero(other) == other
