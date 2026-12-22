/* Russian-doll branch & bound: f[i]=max 4AP-free subset of A[i..n-1] */
typedef unsigned long long u64;
int printf(const char*,...); int atoi(const char*); long clock(void);
int n,a[64],f[65],best[64],cur[64],bn; u64 inA; u64 nodes; int target;
static int go(int i,int c,u64 S){ /* S chosen values mask */
  nodes++;
  if(c==target){bn=c;for(int k=0;k<c;k++)best[k]=cur[k];return 1;}
  for(;i<n;i++){
    if(c+f[i]<target) return 0;
    int v=a[i],bad=0;
    for(int d=1;3*d<=v;d++) if((S>>(v-d)&1)&&(S>>(v-2*d)&1)&&(S>>(v-3*d)&1)){bad=1;break;}
    if(bad) continue;
    cur[c]=v; if(go(i+1,c+1,S|1ULL<<v)) return 1;
  }
  return 0;}
int main(int ac,char**av){ /* args: hi, removed... => {0..hi} minus removed */
  int hi=atoi(av[1]); for(int v=0;v<=hi;v++){int r=0;for(int k=2;k<ac;k++)r|=atoi(av[k])==v; if(!r)a[n++]=v;}
  long t=clock(); f[n]=0;
  for(int i=n-1;i>=0;i--){ target=f[i+1]+1; f[i]=f[i+1]+1; cur[0]=a[i];
    if(!go(i+1,1,1ULL<<a[i])) f[i]=f[i+1];
  }
  printf("0..%d minus",hi);for(int k=2;k<ac;k++)printf(" %s",av[k]);
  printf(" | n=%d a4=%d nodes=%llu clk=%ld\n  wit(%d):",n,f[0],nodes,clock()-t,bn);
  for(int k=0;k<bn;k++)printf(" %d",best[k]);
  if(ac==2){printf("\n  R4(1..):");for(int i=n-1;i>=0;i--)printf(" %d",f[i]);}
  printf("\n");return 0;}
