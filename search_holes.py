import sys
from pysat.examples.hitman import Hitman
M=int(sys.argv[1]); S=[tuple(map(int,l.split())) for l in sys.stdin]
if not S: print('sin conjuntos: N',M); sys.exit()
h=Hitman(bootstrap_with=S,htype='sorted',solver='cd153').get()
print('M',M,'conjuntos',len(S),'huecos',sorted(h),'N',M-len(h))
