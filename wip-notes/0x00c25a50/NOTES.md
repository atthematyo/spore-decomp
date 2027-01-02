# 0x00c25a50 tree-gathering state: work in progress, scratch notes

SCRATCH. This folder is not part of the decompilation and must not go into a pull request. It holds the closest draft and
what was tried, for whoever continues.

State: NOT exact. The best draft is 1,320 bytes against retail's 1,315; 46 masked lines differ, all from the two causes below
(block layout of the gather arm, and two swapped stack slots). The tree file (src/game/SPGonzago/SPCreatureCitizen.cpp) is unchanged.

Files:
- `standalone_best.cpp`: the best stand-alone draft (1,320 bytes, 46 masked lines). Flags: /O2 /MD /Gy /TP /arch:SSE /fp:fast.
- `standalone_1315_bytes_wrong_block_order_a.cpp`, `_b.cpp`: variants with retail's size (1,315 bytes), but only because `count`
  moves into a register; 87 masked lines, block order still wrong. Not a step forward, kept as a warning.
- `variants/`: the templates of the forms tried (`gen1.py` builds a stand-alone from a template file; `va.py`, `vb.py`, `vc.py` =
  69 forms of the three-way dispatch, `vd1.py` .. `vd11.py` = the second count test and the kept load; `lay.py` prints a variant's
  block order as a signature). The runner scripts are local and not included.

## What retail has, and the two causes
Checked live first: PR 2328 is merged and PR 2388 closed, no open PR names the address or touches SPCreatureCitizen.cpp: the function is free.
Files here: `standalone_best.cpp` = an earlier stand-alone (the best state: 46 masked lines, all of it the two causes below), `gen1.py` + `va.py` / `vb.py` / `vc.py`
(69 forms of the three-way dispatch as h.py templates; the gather / deliver / idle arms are the macros GG / DD / II), `r.sh VARS.py [top=.. show=.. S=k]`
runs them, `l.sh VARS.py` prints each variant's **block order as a signature** (lay.py), `il.sh VARS KEY [passes]` dumps one variant's IL
(c2trace il), `skel.py` / `seg.py` / `held.py` read those dumps. The scripts copy themselves from a Windows scratchpad that is gone: run the copies in `w5`.

What retail has (retail.txt): `tests A, B, C` (tree, wood left, load < capacity); C ends `ja T_B` and falls into
`T_A: cmp held,0 / je idle`, then the head of the deliver arm up to the true arm of `tree ? &tree->loc : 0` (`add edi,0x34 / jmp J`);
then `T_B: cmp held,0 / jne deliver-head`, the whole gather arm, then the false arm `xor edi,edi`, `J:` and the rest of deliver, then idle.
Ours (every form that is not worse): tests, T_B, gather, T_A, deliver, idle.

Findings (all from the c2 notes in `(local notes)` 8 and `layout.md` 1 to 2, and from the IL dumps):
1. **The front end and c2 canonicalise the condition.** `can && !held`, `!can || held` with swapped arms, a named bool, a helper, nested ifs,
   early returns, `do { } while (0)` with breaks, `for (;;)`: 40 of the 69 forms give the identical listing. The bool is materialised
   (`t = 1; goto J; Lf: t = 0; J:`) and threaded away before the blocks are ordered. Forms with one held test (`if (held) D else if (can) G else I`)
   keep the bool in `al` and are 20 bytes short.
2. **Reverse postorder cannot give retail's order** (tried by hand for every lexical order of the blocks): the gather arm sits between the two arms
   of the `?:` inside the deliver arm. The only mechanism that cuts exactly there is **FgCodeMotion pass 1**: for `jmp L` it moves L up to the first
   instruction that does not fall through, and `T_A .. jmp J` is exactly such a range. So at FgCodeMotion's entry retail had
   `ja T_B / jmp T_A / T_B: ..` with our block order (tests, T_B, gather, T_A, deliver, idle), and ours has `jbe T_A / T_B:`.
3. So the open question is what leaves an **unconditional jump on the failing edge of test C** until after the last FgFixInvertedBranches
   (which turns `jcc L; jmp M; L:` into `j!cc M`). After register allocation ours has three empty airlock blocks there (`L: jmp T_A` in front of T_A,
   one after T_A, one on T_B's edge into the deliver head; `seg.py il_va_a.txt CodegenUpdate 186-216`); all vanish in dop2_PostCodegenFlowOpts.
   An airlock that is **not empty until dop2_FinalFlowOpts** would do it: x87 edge pops are the known case (x87.md rule 11: a value live out of the
   block but dead on an edge is popped in an airlock, and FgDoHeadMerge hoists identical pops above the branch only in FinalFlowOpts). In ours the
   `fstp st(0)` after `fcompi` is made inside the block (both operands die at the compare). Not tried: a source in which the value of `Load()` or
   `Cap()` is still live after the compare on paper (assigned to a local that a later path reads or overwrites), so that the pop lands on the edges.
4. **Slots** (`c2trace.py slots p_va_a.cpp --c2 15.00 --func Upd`): colours are sorted by uses x 1000 / size. Ours: held 8 uses (key 2000, offset -76),
   count + mx 7 uses (1750, -72). Retail has count at the lower offset, with the same 8 and 7 references in the listing. So at packing time retail's
   count colour had two more uses (or held fewer). FgCompareMerge (il_fg.md 7.3a) frees a second identical compare after the packer has counted, so
   a source with a second, implied `count` test next to `if (count > 2)` in the gather and the deliver arm would give exactly +2: not tried.
   A non-empty airlock on count (point 3) would also add a use. Both causes may be one.
5. No effect on either cause: `!(Load() >= Cap())`, the loads as named floats, the held test through a named bool or a const copy (worse: a
   register), `Item* const h0 = held`.
Next step for whoever continues: points 3 and 4 as experiments (`vc.py` is the template), reading the order with `l.sh` and the packer with `slots`.


## Later: the two untried ideas, both negative (`w5/vd1.py` .. `vd11.py`, made by `mkvd.py` in the scratchpad copy; run `bash r.sh vdN.py`)
- A second count test: `count >= 2 && count != 2` gives `jl; je` (1,327 bytes); `if (count >= 2) if (count > 2)` and
  `count != 2 && count > 2` give 1,315 bytes, retail's size, but only because count moves into a register (`cmp R, 2`; 87 masked lines,
  the block order unchanged); `count > 2 && count >= 2` folds to the base; in one arm only: 1,328.
- The load kept in one variable across the test and the gather arm (`float ld;` assigned in the condition and again in GATHER, with and
  without an initial value): identical to the base. The same for Cap() and `mx`: 1,318 bytes, 57 masked lines, same block order.
- `l.sh` signature of every variant: gather still in front of the second held test; retail has `heldtest tern heldtest Gplay`.


