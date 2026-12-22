// en k M : all 4-AP-free subsets of [0,M) with k elements (k >= R_4(M)-something). f[] = R_4 of the suffix length.
typedef unsigned long long u64; typedef unsigned __int128 u128;
int printf(const char*,...); int atoi(const char*);
static int pop(u128 x){return __builtin_popcountll((u64)x)+__builtin_popcountll((u64)(x>>64));}
static int ctz(u128 x){u64 l=(u64)x;return l?__builtin_ctzll(l):64+__builtin_ctzll((u64)(x>>64));}
#define B(i) (((u128)1)<<(i))
static int f[129],el[64],k,M; static u128 chm; static long long cnt;
static int rec(u128 cand,int d,int need,int all){
  if(!need){ if(!all) return 1; for(int i=0;i<k;i++)printf("%d ",el[i]); printf("\n"); cnt++; return 0;}
  while(cand){ if(pop(cand)<need) return 0; int x=ctz(cand); if(f[x]<need) return 0; cand&=cand-1; u128 nc=cand;
    for(int i=0;i<d;i++){int y=2*el[i]-x,z=2*x-el[i]; if(y>=0&&z<128&&(chm&B(y))) nc&=~B(z);}
    el[d]=x; chm|=B(x); int ok=rec(nc,d+1,need-1,all); chm&=~B(x); if(ok) return 1; }
  return 0; }
int main(int c,char**v){ k=atoi(v[1]); M=atoi(v[2]); u128 F=B(M)-1;
  for(int x=M-1;x>=0;x--){ f[x]=f[x+1]+1; el[0]=x; chm=B(x); u128 cd=F&~(B(x+1)-1); if(!rec(cd,1,f[x+1],0)) f[x]=f[x+1]; }
  chm=0; rec(F,0,k,1); return 0; }
