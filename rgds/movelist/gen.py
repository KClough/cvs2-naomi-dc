# gen.py : ports/port/sdl/ml_data.h (the lists as tokens) from the game's own lists (dec.py) and names.txt. gen.py list: the lists as text.
# Tokens: 1-9 a way of the stick, o a full turn, h held (charge), P K any punch/kick, abc LP MP HP, def LK MK HK, S start, + together, / or,
# , then, "text" words, newline a second line.
import re,sys,os
H=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,H)
from dec import L
G={'93':'236','b3':'214','98':'623','b8':'421','96':'41236','b6':'63214','97':'o','b1':'4','91':'6','90':'2','d0':'8','92':'3','b2':'1','d2':'9','b4':'64','9b':'h','99':'P','9a':'K'}
OV={ # lines whose Japanese layout does not carry over: written out by hand from the game's text
 (5,3):('"AIR OK" 623+a+b+c/d+e+f','"or" 421+a+b+c/d+e+f'),
 (10,6):('623/421+a+b+c/d+e+f',''),(13,11):('623/421+a+b+c/d+e+f',''),(15,5):('623/421+a+b+c/d+e+f',''),(45,6):('623/421+a+b+c/d+e+f',''),(46,7):('623/421+a+b+c/d+e+f',''),
 (1,7):('"After any of the last three"','"keep holding the kick"'),
 (1,10):('23623+K','"then mash the buttons"'),
 (2,0):('"Mash" K',''),(6,0):('"Mash" P',''),(7,0):('"Mash" P',''),(34,4):('"Mash" P',''),(39,0):('"Mash" P','"stop it with" a+b+c'),
 (8,1):('2h8+P','"off the wall:" P'),(8,2):('2h8+K','"off the wall:" P'),
 (8,3):('2h8+K','"off the wall, close:" 4/6/2+P'),
 (8,7):('1h319+K','"off the wall:" P'),(8,8):('1h319+K','"off the wall, close:" 4/6/2+P'),
 (8,10):('"With the claw" 4h646+P',''),
 (7,8):('1h319+P','"then mash the buttons"'),
 (10,4):('"After Head Press" P',''),(10,5):('2h8+P','"in the air:" P'),
 (11,2):('214+K, 214+K',''),(11,5):('623+K','"then" P "(up to 3 times) or" K'),
 (12,4):('"In Hooligan, by the head" 4/6+P','"or near a crouching opponent"'),
 (12,5):('"In Hooligan, by the body" 4/6+P','"or near an airborne opponent"'),
 (12,6):('"After Hooligan: press nothing"',''),(12,7):('"AIR" 214+K','"or during Hooligan:" K'),
 (12,9):('214214+K','"then mash the buttons"'),
 (13,6):('"After Hyakkishu: press nothing"',''),(13,7):('"After Hyakkishu" P',''),(13,8):('"After Hyakkishu, by head" 4/6+P',''),
 (13,9):('"After Hyakkishu" K',''),(13,10):('"After Hyakkishu, by chest" 4/6+K',''),
 (14,3):('"AIR OK" 63214+K, K',''),
 (15,4):('"AIR" 214/63214+K',''),(15,9):('6321463214+K','"cannot be guarded"'),
 (16,4):('236+K, K',''),(16,6):('"After Aragami" 236+P',''),(16,7):('"After Aragami" 63214+P','"or after Kono Kizu:" P'),
 (16,8):('"After Yano Sabi" K','"or after Kono Kizu:" K'),(16,9):('"After Yano Sabi" P',''),
 (16,11):('"After Dokugami" 63214+P',''),(16,12):('"After Tsumi Yomi" 6+P',''),
 (17,2):('214+P "up to 3 times"',''),(31,2):('214+P "up to 3 times"',''),
 (21,2):('2h8+K','"with" f "add" 2+f'),
 (22,8):('632146+d, a,a,d,d','b,e,c,f, 214+c'),(41,12):('632146+d, a,a,d,d','b,e,c,f, 214+c'),
 (23,4):('"While holding Hebi Tsukai" K',''),(23,11):('6321463214+P','"then mash the buttons"'),
 (24,2):('"Hold, then let go" d+e+f',''),(24,6):('"After Body Blow" 214+P',''),(24,7):('"After Body Blow" 214+K',''),
 (26,2):('"After Gore Fest" 623+P',''),(26,5):('623+K','"or after Mayhem:" 623+K'),
 (27,3):('"After Iai Geri" 28+K',''),(27,5):('63214+K','"stop it with" d+e+f'),
 (28,3):('"After Kuuga with" c',' 623+c'),
 (30,3):('421+P','"then mash" P'),(30,5):('"While hanging" a/b/d/e',''),(30,6):('"While hanging" f',''),(30,7):('"While hanging" c',''),
 (30,8):('"While hanging" 236+P',''),(30,9):('"While hanging" 214+P',''),(30,12):('236236+K','"stop it with" d+e+f'),
 (32,4):('"Hold, then let go" a+b+c / d+e+f',''),(32,6):('4h646+P','"change the punches with" K'),
 (33,3):('236+S',''),(33,4):('214+S',''),(33,8):('236236+S','"level 1 or more; uses the whole gauge"'),
 (36,1):('236+K, K',''),(36,2):('214+K, K',''),(36,4):('"AIR, at wall" 214+P/K',''),(36,5):('d+e+f','"costs life"'),(36,7):('236236+K, K',''),
 (37,1):('623+P','"then add" 236+K'),(37,7):('"AIR OK" 236236+K','"then add" 236+K'),
 (38,6):('"AIR OK" 6321463214+P','"level 2 up: stop it with" a+b+c'),(38,7):('"AIR OK, during Shining Crystal Bit"','214+P "(can be held)"'),
 (41,9):('"During Shinku Nage: hold" a+b+c','"then let go"'),(41,10):('236236+P','"level 3: can be held"'),
 (42,5):('"During Kamihitoe" 6+K',''),(42,6):('"During Kamihitoe" 4+K',''),
 (42,9):('632146+K, a,b,c,a,b','c,a,b, 236+c'),(42,10):('632146+K, a,b,c,a,b','c,d,e, 236+f'),(42,11):('632146+K, a,b,c','d,e,d,f'),
 (44,3):('214+P','"feint:" 214+a+b+c'),
 (45,5):('22+a+b+c/d+e+f',''),
 (47,0):('236+P "up to 3 times"',''),(47,1):('623+K, P/K',''),(47,2):('a+b+c','"as you land:" P'),(47,3):('214+P, P',''),(47,4):('214+K, P/K',''),
 (4,4):('"CLOSE" o+K',''),
}
def conv(t):
    t=re.sub(r'弱<99>','a',t);t=re.sub('中<99>','b',t);t=re.sub('強<99>','c',t);t=re.sub('弱<9a>','d',t);t=re.sub('中<9a>','e',t);t=re.sub('強<9a>','f',t)
    t=t.replace('<99><99><99>','a+b+c').replace('<9a><9a><9a>','d+e+f').replace('同時押し','').replace('(空中)','"AIR OK" ').replace('空中で','"AIR" ')
    t=t.replace('(タメ可)',' "(can be held)"').replace(' or ','/')
    t=re.sub(r'<(..)>',lambda m:G[m[1]],t)
    return t.strip()
N=[];c=-1
for l in open(H+'/names.txt'):
    l=l.rstrip('\n')
    if not l or l[0]=='#':continue
    if l.startswith('%d '%(c+1)) and (c<0 or len(N[c][1])==len(L[c])): c+=1;N.append((l.split(' ',1)[1],[]))
    else:N[c][1].append(l)
out=[];bad=0;used=set()
for i,(name,ms) in enumerate(N):
    R=[]
    assert len(ms)==len(L[i]),name
    for j,(m,(jn,a,b,k)) in enumerate(zip(ms,L[i])):
        if (i,j) in OV: x,y=OV[i,j];used.add((i,j))
        else: x,y=conv(a),conv(b)
        s=x+('\n'+y if y else '')
        s=s.replace('21441236','2141236').replace('23663214','2363214')
        plain=re.sub(r'"[^"]*"','',s)
        if not re.fullmatch(r'[1-46-9ohPKa-fS+/,\s]*',plain) or any(ord(ch)>126 for ch in s): print('LEFT',i,j,m,repr(s),a,b);bad+=1
        R.append((m,s,0 if k<0 else 2 if k&32 else 1,a,b))
    out.append((name,R))
assert used==set(OV),set(OV)-used
if len(sys.argv)>1:
    for i,(n,R) in enumerate(out):
        print('##',i,n)
        for m,s,k,a,b in R: print('  ','SUP'[k] if k else ' ',m,'|',s.replace('\n',' // '),'|| ',a,b)
if bad: sys.exit('%d not translated'%bad)
if len(sys.argv)>1: sys.exit()
h=open(H+'/../../ports/port/sdl/ml_data.h','w');w=h.write
w('/* made by rgds/movelist/gen.py: the moves are the game\'s own command lists (src/dc/pause.c) */\ntypedef struct { const char *name, *in; unsigned char kind; } ML_MOVE;\n')
q=lambda s:'"'+s.replace('\\','\\\\').replace('"','\\"').replace('\n','\\n')+'"'
for i,(n,R) in enumerate(out):
    w('static const ML_MOVE m%02d[] = {\n'%i+''.join('\t{ %s, %s, %d },\n'%(q(m),q(s),k) for m,s,k,_,_ in R)+'\t{ 0, 0, 0 }\n};\n')
w('static const struct { const char* name; const ML_MOVE* m; } ml_fighter[48] = {\n'+''.join('\t{ %s, m%02d },\n'%(q(n.upper()),i) for i,(n,_) in enumerate(out))+'};\n')
h.close()
print('moves',sum(len(r) for _,r in out))
