0x0103e8e0 CreateNPCInventory, flags /O2 /MD /Gy /TP /arch:SSE /fp:fast.
trade_d.cpp + directives `spill k0#19`, `reg end ecx`: 603/603 instructions, only the erase loop left (retail: mov ebx,eax after the
store of end, then cmp eax,ecx; ours: earlier mov ebx,eax, cmp ebx,ecx).
trade_c3.cpp (separate const `position` in the erase) + `spill k0#17`, `spill k0#19`: only `planet` loaded too early (ebx at 38a) left.
Found: DoInsertValue must be the in-file StoreVec one (visible body); pInventory is uninitialised; dtor with an early return.

Second session: trade_c3 with the two k0 directives: 603 against 602 instructions, size 1804 = 1804, 3 shape / 1 register.
`spill planet` with #0 to #9, `unspill planet` and `reg planet ecx` did not move the early load.
Files: each .cpp replaces src/game/SPGonzago/SPSpaceTrading.cpp at f7ab9d32f1fcda4d47870edecb09df8629cec1ba; the directives above are given without the function name.
