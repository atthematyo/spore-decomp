PRE="    int count = Count(); if (b20->grow == 0.0f) count = 1;\n    const u32 anim = 0x66897b4 + (count >= 2);\n    Item* held = Held(0x800780, 0);\n"
V={"a":"if (CAN && !held) GG else if (held) DD else II return false;"}
assert pre.count("const float mx = bun.Max(tree->kind);") == 1
pre = pre.replace("const float mx = bun.Max(tree->kind);", "mx = bun.Max(tree->kind);")
PRE += "    float mx;\n"
CAN = "tree && tree->left > 0.0f && bun.Load() < (mx = bun.Cap())"
