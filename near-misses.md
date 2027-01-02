# Near misses: four functions that are close to byte-exact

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
- State: 2556 / 2620 bytes, 531 lines, shape 249. The frame size and the overall structure agree.
- What differs: (1) stack slots: the original shares one slot between the floor temporary, `scale` and `darker`, and ours gives that slot to `style`. (2) Ours loads -1.0f once, above the test for style 9, and lacks the copies of left and right where style 10 shrinks the rectangle. Most other lines are register numbers that follow from these two.
- What matters and should stay: the colour is read from the style twice, into two variables, so that the masks are not shared.
- Tried: passing the rectangle by reference to a helper with four const float references, and a helper that returns a rectangle. Both stop the early load of -1.0f but reload values.

## 0x0095ca40, tiled nine-part image

- File: `src/game/UTFSpore_Win32/RenderUtils.cpp`
- Flags: `/O2 /MD /Gy /TP /GS- /arch:SSE /fp:fast /Isrc/game/include`
- State: 1462 / 1462 bytes, 280 lines, shape 118. BltEdgeStretch (0x0095d000) in the same file is exact and has the same structure.
- What matters and should stay: the bands are guarded by `right - left > 0.0f`; bottom and right of the inner rectangle are computed before left and top.
- What differs: the original loads both image sizes through an integer register first, and for left and top loads the slice value and multiplies it by the tile size, while ours multiplies the tile size in place. It also loads 0.5f twice. In the bands after the corners, mostly which value is reloaded.
- Tried: about 1,000 combinations of declaration order, integer, float and point pairs for the sizes, in-place steps, constructor or member-by-member rectangles, and middle and edge helpers. Filling the band rectangles member by member, in another order, has not been tried.
