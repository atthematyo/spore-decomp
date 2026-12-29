# Near matches, not for merging

Line counts compare instructions with the original. "Hidden" ignores register names and stack slots.

## 0x009b07d0, `src/game/SPCreatureAnim/_at_009b0000.cpp`
156 of 306 instructions identical, 241 hidden. Flags `/O2 /MD /Gy /TP /arch:SSE /fp:fast /Isrc/game/include`.
- `SmoothBlend` (0x009b01e0) is declared before this function and defined after it: the original reloads registers after the call.
- Vector class with a member-wise copy constructor; last argument built as `vector_3(up.x, up.y, up.z)`.
- `__declspec(noalias)` on 0x0099c1a0 frees the side vector's slot.
- Open: the original keeps y and z of the vector being normalised in the dead slots of parameters 4 and 5, and the length in parameter 4.

## 0x009acac0, `src/game/SPCreatureAnim/context.cpp`
335 of 832 identical, 544 hidden. Same flags. The `nonmatching.txt` row still sits with `_at_009a0000`.
- It goes right after 0x009ac690: the original keeps xmm2 across that call, so the compiler had seen its body.
- `__declspec(noalias)` on 0x0099ce40: loads move past stores into the two local transforms.
- `time` goes through an inline clamp; the frames are blended per component as `a * v + b * t`.
- `Accum` and `RotInv` are placeholder names for 0x0099cba0 and 0x0099c310 (the best version calls them directly, without casts); give them their real names before use.
- Open: the raw-accumulate block (0x009ad01a to 0x009ad2af), the pose sums, and the frame (0x9c, ours is smaller).

## 0x00a2c6c0, `wip/00a2c6c0.cpp` (cut down from `src/game/SPAudio/AudioSystem.cpp`, compiles alone)
1,120 of 1,195 identical, 1,186 hidden; the extra lines in ours are mostly jump-table bytes and padding. 182 of 248 stack references agree.
Flags `/O2 /MD /Gy /EHsc /TP /GS- /arch:SSE /fp:fast /Isrc/game/include`.
- Real interfaces instead of `vcall` casts; `VisualEffectRef` declared after the null checks.
- Sound loops copy begin() and end() to pointers first; `ToSound(ListNode*)` keeps the null check.
- `__declspec(noalias)` on the list's begin() and end() stands in for their bodies (0x00a21c70, 0x00a21c90), which are in the same file.
- Stack slots depend on the source order of the switch cases, so the order here is a search result, not the original order. Names and nesting do not matter.
- Open: in case 0x60c62f5 the original gives the id pointer the argument slot and the effect reference [esp+0x1c]; here it is the other way round.
