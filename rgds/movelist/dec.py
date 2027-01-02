# dec.py : the game's own command lists (src/dc/pause.c), their codes read
import re,ast,os
s=open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'../../src/dc/pause.c'),'rb').read().decode('latin1')
def lit(x):
    return None if x=='NULL' else ast.literal_eval('b'+x)
def dec(b):
    if b is None: return ''
    out='';jp=False
    for i,part in enumerate(b.split(b'\xff')):
        if i%2: out+=part.decode('cp932','replace')
        else: out+=''.join(chr(c) if c<128 else '<%02x>'%c for c in part)
    return out
L=[]
for n,body in re.findall(r'cmd_list_(\d\d)\[\] = \{(.*?)\{ NULL \}',s,re.S):
    rows=re.findall(r'\{ ("(?:[^"\\]|\\.)*"), ("(?:[^"\\]|\\.)*"|NULL), ("(?:[^"\\]|\\.)*"|NULL), \{ 0 \}, (-?\d+) \}',body)
    L.append([(dec(lit(a)),dec(lit(b)),dec(lit(c)),int(k)) for a,b,c,k in rows])
    assert len(rows)==len(re.findall(r'^\t\{ "',body,re.M)),n
if __name__=='__main__':
    for i,l in enumerate(L):
        print('##',i)
        for r in l: print(r[3],r[0],'|',r[1],'|',r[2])
