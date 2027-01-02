import os
W = "./"
BASE = '''PRE="    int count = Count(); if (b20->grow == 0.0f) count = 1;\\n    const u32 anim = 0x66897b4 + (count >= 2);\\n    Item* held = Held(0x800780, 0);\\n"
V={"a":"if (CAN && !held) GG else if (held) DD else II return false;"}
'''
def w(name, extra):
    open(W + name + ".py", "w").write(BASE + extra)
w("vd1", "")
# second, implied count test
for n, form in (("vd2", "if (count >= 2 && count != 2)"), ("vd3", "if (count >= 2) if (count > 2)"), ("vd7", "if (count > 2 && count >= 2)"),
                ("vd8", "if (count != 2 && count > 2)"), ("vd9", "if (count > 1 && count > 2)")):
    w(n, 'assert pre.count("if (count > 2)") == 2\npre = pre.replace("if (count > 2)", "%s")\n' % form)
# only one arm
w("vd5", 'i = pre.index("if (count > 2)"); pre = pre[:i] + "if (count >= 2 && count != 2)" + pre[i + 14:]\n')
w("vd6", 'i = pre.rindex("if (count > 2)"); pre = pre[:i] + "if (count >= 2 && count != 2)" + pre[i + 14:]\n')
# the load kept in one variable across the test and the gather arm
w("vd4", '''assert pre.count("const float ld = bun.Load();") == 1
pre = pre.replace("const float ld = bun.Load();", "ld = bun.Load();")
PRE += "    float ld;\\n"
CAN = "tree && tree->left > 0.0f && (ld = bun.Load()) < bun.Cap()"
''')
w("vd10", '''assert pre.count("const float ld = bun.Load();") == 1
pre = pre.replace("const float ld = bun.Load();", "ld = bun.Load();")
PRE += "    float ld = 0.0f;\\n"
CAN = "tree && tree->left > 0.0f && (ld = bun.Load()) < bun.Cap()"
''')
w("vd11", '''assert pre.count("const float mx = bun.Max(tree->kind);") == 1
pre = pre.replace("const float mx = bun.Max(tree->kind);", "mx = bun.Max(tree->kind);")
PRE += "    float mx;\\n"
CAN = "tree && tree->left > 0.0f && bun.Load() < (mx = bun.Cap())"
''')
