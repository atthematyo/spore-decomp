PRE="    int count = Count(); if (b20->grow == 0.0f) count = 1;\n    const u32 anim = 0x66897b4 + (count >= 2);\n    Item* held = Held(0x800780, 0);\n"
V={
"a":"const bool can = CAN; if (can && !held) GG else if (held) DD else II return false;",
"b":"const bool can = CAN; if (!can) { if (held) DD else II } else if (held) DD else GG return false;",
"c":"const bool can = CAN; if (!can || held) { if (held) DD else II } else GG return false;",
"d":"const bool can = CAN; if (held) DD else if (can) GG else II return false;",
"e":"const bool can = CAN; if (held) DD else if (!can) II else GG return false;",
"f":"if (CAN) { if (!held) { GG return false; } } else if (!held) { II return false; } DD return false;",
"g":"if (!(CAN)) { if (!held) { II return false; } } else if (!held) { GG return false; } DD return false;",
"h":"const bool can = CAN; if (held || !can) { if (held) DD else II } else GG return false;",
"i":"const bool can = CAN; if (can) { if (held) DD else GG } else if (held) DD else II return false;",
"j":"const bool can = CAN; const bool deliver = held != 0; if (can && !deliver) GG else if (deliver) DD else II return false;",
"k":"const bool can = CAN; if (!can && !held) II else if (held) DD else GG return false;",
"l":"const bool can = CAN; if (!held && !can) II else if (held) DD else GG return false;",
"m":"const bool can = CAN; if (!held && can) GG else if (held) DD else II return false;",
"n":"if ((CAN) ? held != 0 : held != 0) DD else if (CAN) GG else II return false;",
}
