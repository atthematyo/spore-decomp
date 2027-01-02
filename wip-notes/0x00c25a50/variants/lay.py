# lay.py FILE.cpp [G=k ..]: for each variant, size and the order of landmark instructions (block layout signature)
import sys,os,re
os.environ['MINE']='1'
sys.path.insert(0, '.')  # needs the local stand-alone tester module
import h,io,contextlib
a=sys.argv; o=dict(x.split('=',1) for x in a[2:] if '=' in x)
T=h.expand(open(a[1]).read(),256,1,{k:v for k,v in o.items() if k.isupper()})
LM=[('T0','comiss'),('heldtest',r'cmp dword ptr \[esp \+ 0x1[04]\], 0'),('Gwait','0x2109513e'),('Dwait','0xb79daccc'),('Iwait','0xbfa50b5a'),('tern','add edi, 0x34'),('Gplay',r'\+ 0x2c\]'),('Dplay','push -1'),('I1002',r'cmp byte ptr \[e.. \+ 0x1002\]'),('xor0','xor e.., e..$'),('ret','ret 4')]
buf=io.StringIO()
with contextlib.redirect_stdout(buf):
    Q=h.run(T,0x00c25a50,'Upd@Cz','/O2 /MD /Gy /TP /arch:SSE /fp:fast',show=0,top=0)
def sig(L):
    out=[]
    for i,x in enumerate(L):
        for n,p in LM:
            if re.search(p,x): out.append(n); break
    return ' '.join(out)
print('retail ',sig(h.R[1]))
for r in Q:
    print(r[0],r[1],r[3][:12],'\n       ',sig(r[6]) if len(r)>6 else '')
