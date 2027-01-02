# Near misses: five functions that are close to byte-exact

The best source found so far sits in place in the files named below. Each file compiles. Sizes are ours / original.
Nothing here is recorded as matched, and no list was changed. Helper names and layout are working text, so tidy them before a pull request.

To build and compare, from the repository root:

    .venv/bin/python tools/contrib/check.py <address> --no-quick --flags "<flags>"

"Lines" is the number of differing lines in a diff of the two disassemblies. "Shape" is the same count with register names and stack offsets ignored.

## 0x00a7e980, nearest point on the two-lobed shell

- File: `match/slices/s00a7e3b0/s00a7e3b0.cpp`
- Flags: `/O2 /MD /Gy /TP /arch:SSE /fp:fast /Isrc/game/include`
- State: 466 / 466 bytes, 62 lines, shape 2. This is the closest of the four.
- What differs: the register copy made before y is multiplied by the inverse length is in the left branch; the original has it in the right branch, and scales the left z in place. The other lines are register numbers that follow from this.
- What matters and should stay: the two centres are vectors (-0.8, 0, 0) and (0.8, 0, 0); the 1e-6 is added to z after the subtraction; `*outPos` is written in both branches; 1 / length is computed inside the divide helper.
- Tried: forms of the scaling helper, declaration order, building the vectors per component. One per-component form had 43 lines, but shape 19 and 463 bytes. Steering the compiler's register choice did not reach the original either.

## 0x009d42b0, RetailDynamicsFoot::UpdateFootOffset

- File: `src/game/SPCreatureAnim/gait_dynamics.cpp`
- Flags: `/O2 /MD /Gy /TP /GS- /arch:SSE /fp:fast /Isrc/game/include`
- State: 1063 / 1054 bytes, 127 lines, shape 63.
- Solved: the first part (the offset vector) is exact. It needs the outer scale helper to take its factor by const reference.
- What differs: the original keeps the excess length (`fv2`, |x| minus the limit) in the stack slot of the parameter, compares it in SSE, tests it twice and divides by it twice without sharing a reciprocal. Ours shares more. In the second part only the order of `e` and `out.z` was left. The part after this block was not studied.
- Tried without effect: an unused reference or pointer parameter on SignWithEpsilon, double forms, struct, array and union holders, dividing on the merged path, reusing the `e` variable. Letting the address of `fv2` escape gives the two divisions, but needs a fake call and still compares through x87, so it is not in the source.

## 0x0096f3f0, FrameDrawable::CreateRenderables

- File: `src/game/UTFSpore_Win32/FrameDrawable.cpp`
- Flags: `/O2 /MD /Gy /EHsc /TP /GS- /arch:SSE /fp:fast /Isrc/game/include`
- State: 2620 / 2620 bytes, 701 of 701 instructions, 177 masked lines. Size, frame and block layout agree; registers and stack slots in the first part still differ.
- What brought the size: the switch cases are written in the order 0/2, 3/4, 5, 6, 10, 9, 7/8 (the original's block layout; with 9 before 10 the compiler merges the two tails), and in case 7/8 the colour is set before the two colour arrays are declared. The top border value goes through a named local before it is stored.
- What differs: (1) ours loads -1.0f once into xmm7 above the test for style 9; the original loads it in each of the two blocks and keeps the bottom border width in xmm7, so every xmm register of the first part is numbered differently. (2) Where style 10 shrinks the rectangle, the original copies left and right (`movaps xmm4, xmm3`, `movaps xmm2, xmm1`) and stores top first. (3) Stack slots: `this` and the style pointer are exchanged (original: style at 0x10, this at 0x14), and in the dashed cases scale, dash, x, step and end sit at 0x84, 0x80, 0x10, 0x7c, 0x14.
- What matters and should stay: the colour is read from the style twice, into two variables, so that the masks are not shared.
- Tried without effect on (1) and (2): 360 combinations of helper parameters by value or const reference, declaration order of the rectangles (background inside or outside), the two shrink steps as a helper call, in-place statements or computed from inner, and the bottom border through a second local. Passing the rectangle by reference to a helper with four const float references, and a helper that returns a rectangle (both reload values).
- Forced allocation (reg, scratch, slot, order, swap) stops at 111 differing lines: the copy `movaps xmm2, xmm1` is missing, so the source of the style 10 block is not the original's yet.

## 0x0095ca40, tiled nine-part image

- File: `src/game/UTFSpore_Win32/RenderUtils.cpp`
- Flags: `/O2 /MD /Gy /TP /GS- /arch:SSE /fp:fast /Isrc/game/include`
- State: 1462 / 1462 bytes, 337 of 337 instructions, 6 lines differ, all in the centre draw at the end. Frame and every register agree.
- What brought it there: (1) the eight draw calls use two block-local rectangles that are filled member by member, the uv rectangle first and the destination second (constructor temporaries let the compiler load several values before storing). (2) Sizes go through integer locals, in the sibling's order (width, tile width, then height, tile height), with `float du = 0.0f, dv = 0.0f;` declared before the border copy. (3) The top of the source is a by-value local for the height, and the uv mapping reads `src.mTop` again. (4) The inner rectangle is computed bottom, right, top, left into four locals and then built in member order.
- What differs: after the last band call the original reloads top, left, zero, bottom and ours reloads bottom first; and the original loads sx after it has built the zero offset on the stack, ours before.
- Tried without effect on these 6 lines: five spellings of the centre condition, the two points as temporaries, named locals in both orders or declared before the condition, seven spellings of the second band condition and three of the first, declaration place of the two rectangles.
- Forced allocation stops at 7 lines (only `order` left), so it is not recorded as equivalent yet.

## 0x00a3e4c0, Pixie::ReadSlot

- File: `src/game/SPAudio/SPAudioObjectPixie.cpp`
- Flags: `/O2 /MD /Gy /EHsc /TP /arch:SSE /fp:fast /GS- /Isrc/game/include`
- State: 1121 / 1121 bytes, 132 lines, shape 4. Every instruction and register agrees; only stack positions differ (frame 0x90 instead of 0x8c).
- What differs: the original shares the slot of the first converted string with `token`, ours shares it with one of the two blank atoms. Order in the original: new slot pointer, token + first string, this, blank 1, blank 2, text, end, key, new slot, symbol 1, symbol 2.
- What matters and should stay: the helpers follow the exact sibling Trixie::ReadTrack; string holders with a throw() destructor on a plain base; `s = text->mpBegin` read before the push; NewSlot with one flat destructor (member destructors add an exception state); the numeric loop runs over `s`, the float branch reads `token.mpBegin` again before the type is stored, the symbol branch uses `s`.
- Tried: the order follows reference counts, so dead resets in a destructor or extra stores to a blank atom move a local, but none gave the full order. A 12 byte token gives the right frame size and 11 of 14 positions, with the first string still sharing with a blank atom.
- GetToken is a member of Pixie here, which changes its name. Before a pull request, either check that the free function works as well or update its manifest row.
