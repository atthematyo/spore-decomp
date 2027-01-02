import sys
s=open("s0.cpp").read()
head,body=s.split("bool Cz::Upd(Tree* tree)\n{",1)
pre=head.replace("#include <new>\n\ntypedef","#include <new>\n//@@\ntypedef",1)
G="""{ if (!IsAnim(anim)) {
            const u32 p = PlayAt(anim, tree->loc.Pos(fc4));
            if (count > 2) { WW Tint(this, p, w, 2, w, 2); }
        } else if (Wait(0x2109513e, &held, anim, 0, 1)) {
            int k = 7; if (tree->kind <= 4) k = KindOf(tree->kind);
            Give(k, held);
            Item* const it = Swap(held, 0);
            GATHER
            Buns()->Take(amt, tree->res, tree);
            it->amt = amt;
        } }"""
D="""{ if (!IsAnim(anim)) {
            const u32 p = PlayOn(anim, tree ? &tree->loc : 0, -1, fc8);
            if (count > 2) { void* w[2]; w[0] = fc8; w[1] = (void*)held->id; Tint(this, p, w, 2, w, 2); }
        } else { int ev; if (Wait(0xb79daccc, &ev, anim, 0, 1)) {
            u32 kind = 1; if (bun.Src()) kind = bun.Src()->kind; else if (tree) kind = tree->kind;
            Buns()->Drop(held->amt, &bun, kind);
            int ix = ev; if (ix == -1) ix = fc4;
            Fin(ix);
            const int snd = ix + 0x2735300;
            Snd(snd, 1);
            if (ix == fc4) ffc = 0;
            const Bx& bx = phy.Box(); const float s = (bx.hi.z - bx.lo.z) * kH;
            Fx(0, ix, 0, snd, 1);
            Eff* const e = Find(snd);
            if (e && f1014) {
                Att(b54->t->rows[e->idx].id, e);
                Vis(0, 0, e->idx, 0);
                if (e->mdl) { Tm t; e->mdl->GetT(t); t.Scale(s); e->mdl->SetT(t); }
            }
        } } }"""
I="""{ if (!f1002) {
        if (!IsAnim(0x2796b30)) { Tree* const o = bun.Src(); PlayOn(0x2796b30, o ? &o->loc : 0, -1, fc8); }
        else { int ix; if (Wait(0xbfa50b5a, &ix, 0x2796b30, 0, 1)) {
            off = C3(kZero); f1002 = true; Soc(bun.Src(), -1);
        } }
    } else return Done(anim) && Done(0x2796b30); }"""
def mac(n,t): return "#define %s %s\n"%(n,t.replace("\n"," \\\n"))
pre+=mac("GG",G)+mac("DD",D)+mac("II",I)
CAN="tree && tree->left > 0.0f && bun.Load() < bun.Cap()"
exec(open(sys.argv[1]).read())
out=pre+"bool Cz::Upd(Tree* tree)\n{\n"+PRE
for k,v in V.items(): out+="//@ S:%s\n%s\n"%(k,v.replace("CAN",CAN))
out+="//@ end\n}\n"
open(sys.argv[2],"w").write(out)
