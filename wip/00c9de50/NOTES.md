0x00c9de50 LoadTribeToolData, flags /O2 /MD /Gy /TP /arch:SSE /fp:fast. From 73/77 to 3 shape + 33 reg/slot (h7) or 5 + 29 (e0).
Found: tool constructor takes ResourceKey(0,0,0) as an argument; property id globals are initialised file statics (loads move above stores);
AbilityRef's operator= must have a visible body (noinline) so ability stays in edi; pList is declared next to ids, after the tool loop.
Left: `it` should stay in edx round the loop (we store eax and reload at the loop head); slots: flags temp 14, it 18, abilityKey 24, ids 30
(ours: it 14 or 18, ids 24, key 30) -> corder. Directives `unspill it` + `reg it edx` on h7 leave one reload at the loop head.
Second session: on h7, `unspill it`, `reg it#2 edx`, `reg it#3 edx`, `corder $T23854 < _it$23062` leave 4 shape / 12 slot:
 - the back edge still reloads edx from it's slot (webs #2 entry+head and #3 bottom are separate; retail has one);
 - retail shares slot 30 between ids and the first loop's 20-byte cString temp, abilityKey is alone at 24. Ours pairs abilityKey with the temp
   (`cjoin ids temp` is refused: the temp is live where ids is defined). A 16-byte vector is wrong (frame 0x38).
 - 1,100 random combinations of loop, declaration, const and scope forms and 25 hand-written ones do not change either point.

Files: h7 and e0 each replace src/game/SPGonzago/SPTribeTool.cpp at f7ab9d32f1fcda4d47870edecb09df8629cec1ba. h7.c2force has the directives above.
