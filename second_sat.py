import sys,time
from pysat.solvers import Cadical153
from pysat.card import CardEnc,EncType
def ex(A,k):
    A=sorted(A);p={v:i+1 for i,v in enumerate(A)}
    aps=[[-p[x+j*d] for j in range(4)] for x in A for d in range(1,60) if all(x+j*d in p for j in range(4))]
    c=CardEnc.atleast(list(range(1,len(A)+1)),k,encoding=EncType.seqcounter)
    s=Cadical153(bootstrap_with=aps+c.clauses);t=time.time();r=s.solve()
    w=None
    if r:
        m=set(s.get_model());w=[v for v in A if p[v] in m];S=set(w)
        assert len(w)>=k and S<=set(A) and not any(all(x+j*d in S for j in range(4)) for x in w for d in range(1,60))
    return r,w,round(time.time()-t,2)
R=lambda n:set(range(n))
T={'8':(R(72)-{1,2},33),'R70':(R(70),34),'7':(R(62)-{1,60},29),'R60':(R(60),30),'1':({0,3,4,5,6,7,8,9,12},6),'2':(R(11)-{1},7),'3':(R(34)-{1,26,28,29,31,32},16),'4':(R(35)-{28,29,31,32,33},17),'5':(R(35)-{8},19),'5ctl':(R(35)-{9},20),
'R9':(R(9),7),'R10':(R(10),8),'R28':(R(28),17),'R30':(R(30),18),'R34':(R(34),20),'6':(R(55)-{46},27),'R54':(R(54),28)}
for q in sys.argv[1:]:
    A,k=T[q];print(q,len(A),k,ex(A,k),flush=True);print(q,'>=',k+1,ex(A,k+1)[::2],flush=True)
