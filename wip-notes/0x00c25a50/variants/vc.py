PRE="    int count = Count(); if (b20->grow == 0.0f) count = 1;\n    const u32 anim = 0x66897b4 + (count >= 2);\n    Item* held = Held(0x800780, 0);\n"
T="if (held) DD else II"
V={
"a":"if (tree && tree->left > 0.0f && !(bun.Load() >= bun.Cap()) && !held) GG else if (held) DD else II return false;",
"b":"if (tree && tree->left > 0.0f) { const float ld0 = bun.Load(); const float cap = bun.Cap(); if (ld0 < cap && !held) { GG return false; } } if (held) DD else II return false;",
"c":"if (tree && tree->left > 0.0f) { if (bun.Load() < bun.Cap()) { if (!held) { GG return false; } } } if (held) DD else II return false;",
"d":"if (tree) { if (tree->left > 0.0f) { if (bun.Load() < bun.Cap()) { if (!held) { GG return false; } } } } if (held) DD else II return false;",
"e":"bool idle = !held; if (CAN) { if (idle) { GG return false; } } if (!idle) DD else II return false;",
"f":"if (CAN) { if (!held) { GG return false; } DD return false; } if (held) DD else II return false;",
"g":"do { if (CAN) { if (held) break; GG return false; } if (!held) { II return false; } } while (0); DD return false;",
"h":"for (;;) { if (CAN) { if (held) break; GG return false; } if (held) break; II return false; } DD return false;",
"i":"while (!held) { if (CAN) { GG return false; } II return false; } DD return false;",
"j":"if (!held) { if (CAN) GG else II return false; } DD return false;",
"k":"const bool can = CAN; while (!held) { if (can) { GG return false; } II return false; } DD return false;",
"l":"const bool can = CAN; do { if (can) { if (held) break; GG return false; } if (!held) { II return false; } } while (0); DD return false;",
"m":"const bool can = CAN; if (!can) { if (!held) { II return false; } } else { if (!held) { GG return false; } } DD return false;",
"n":"const bool can = CAN; if (can) { if (!held) { GG return false; } } else { if (!held) { II return false; } } DD return false;",
"o":"const bool can = CAN; if (held == 0) { if (can) GG else II return false; } DD return false;",
"p":"const bool can = CAN; const bool has = held != 0; if (can && !has) GG else if (has) DD else II return false;",
"q":"const bool can = CAN; Item* const h0 = held; if (can && !h0) GG else if (h0) DD else II return false;",
}
