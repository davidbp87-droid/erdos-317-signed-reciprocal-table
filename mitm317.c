// Erdős #317 exact B(n)=L_n * min nonzero |sum_{k<=n} delta_k/k|,
// delta_k in {-1,0,1}, L_n=lcm(1..n). Meet in the middle with chunked
// streaming of the second half (bounded memory).
// Usage: mitm317 n
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
static int64_t w[64]; static int n;
static int cmp64(const void*a,const void*b){int64_t x=*(int64_t*)a,y=*(int64_t*)b;return (x>y)-(x<y);}
static uint64_t pow3(int e){uint64_t r=1;while(e--)r*=3;return r;}
static void gen(int k,int kend,int64_t sum,int64_t*out,uint64_t*pos){
  if(k>kend){out[(*pos)++]=sum;return;}
  gen(k+1,kend,sum,out,pos);
  gen(k+1,kend,sum+w[k],out,pos);
  gen(k+1,kend,sum-w[k],out,pos);
}
int main(int argc,char**argv){
  n=atoi(argv[1]);
  __int128 L=1;
  for(int k=2;k<=n;k++){__int128 a=L;int b=k;while(b){int t=(int)(a%b);a=b;b=t;}L=L/(int64_t)a*k;}
  for(int k=1;k<=n;k++)w[k]=(int64_t)(L/k);
  int n1=n<16?n:16; int n2=n-n1;
  uint64_t na=pow3(n1);
  int64_t*A=malloc(na*sizeof(int64_t)); uint64_t pos=0;
  gen(1,n1,0,A,&pos);
  qsort(A,na,sizeof(int64_t),cmp64);
  int chunk_vars=n2<16?n2:16;
  int prefix_vars=n2-chunk_vars;
  uint64_t nchunk=pow3(prefix_vars), csize=pow3(chunk_vars);
  int64_t*B=malloc(csize*sizeof(int64_t));
  int64_t best=INT64_MAX;
  for(uint64_t c=0;c<nchunk;c++){
    uint64_t t=c; int64_t base=0;
    for(int k=n1+1;k<=n1+prefix_vars;k++){int d=t%3;t/=3;if(d==1)base+=w[k];else if(d==2)base-=w[k];}
    pos=0; gen(n1+prefix_vars+1,n,base,B,&pos);
    qsort(B,csize,sizeof(int64_t),cmp64);
    uint64_t i=0; int64_t j=(int64_t)csize-1;
    while(i<na && j>=0){
      __int128 s=(__int128)A[i]+B[j];
      if(s>0){if(s<best)best=(int64_t)s;j--;}
      else if(s<0){if(-s<best)best=(int64_t)(-s);i++;}
      else{
        if(j>0){__int128 s2=(__int128)A[i]+B[j-1]; if(s2!=0 && llabs((int64_t)s2)<best)best=llabs((int64_t)s2);}
        if(i+1<na){__int128 s2=(__int128)A[i+1]+B[j]; if(s2!=0 && llabs((int64_t)s2)<best)best=llabs((int64_t)s2);}
        i++;j--;
      }
      if(best==1)break;
    }
    fprintf(stderr,"chunk %llu/%llu best=%lld\n",(unsigned long long)(c+1),(unsigned long long)nchunk,(long long)best);
    if(best==1)break;
  }
  printf("n=%d L=%lld B=%lld\n",n,(long long)L,(long long)best);

  // witness recovery: find deltas with total = best or -best
  {
    int found=0; int delta[64]={0};
    for(uint64_t c=0;c<nchunk && !found;c++){
      uint64_t t=c; int64_t base=0; int pdelta[64]={0};
      for(int k=n1+1;k<=n1+prefix_vars;k++){int d=t%3;t/=3;pdelta[k]=(d==1)?1:(d==2)?-1:0;base+=pdelta[k]*w[k];}
      pos=0; gen(n1+prefix_vars+1,n,base,B,&pos);
      for(uint64_t idx=0;idx<csize && !found;idx++){
        int64_t b=B[idx];
        for(int sgn=0;sgn<2 && !found;sgn++){
          int64_t target=(sgn? -best: best)-b;
          // binary search A
          uint64_t lo=0,hi=na; while(lo<hi){uint64_t mid=(lo+hi)/2; if(A[mid]<target)lo=mid+1;else hi=mid;}
          if(lo<na && A[lo]==target){
            // decode chunk idx: base3 digits, first var most significant; digit 0,1,2 -> 0,+1,-1
            uint64_t tmp=idx; int cdelta[64]={0};
            for(int k=n;k>=n1+prefix_vars+1;k--){int d=tmp%3;tmp/=3;cdelta[k]=(d==1)?1:(d==2)?-1:0;}
            // half1 exact via split 8/rest hash by brute force over first half of n1
            int h=n1/2; uint64_t m1=pow3(h);
            int64_t *sums=malloc(m1*sizeof(int64_t)); uint64_t pp=0; gen(1,h,0,sums,&pp);
            // sort copy with codes via simple arrays and qsort of structs
            typedef struct{int64_t v;uint64_t code;} VC;
            VC *vc=malloc(m1*sizeof(VC)); for(uint64_t i=0;i<m1;i++){vc[i].v=sums[i];vc[i].code=i;}
            int cmpvc(const void*a,const void*b){int64_t x=((VC*)a)->v,y=((VC*)b)->v;return (x>y)-(x<y);}
            qsort(vc,m1,sizeof(VC),cmpvc);
            uint64_t m2=pow3(n1-h); int64_t *sums2=malloc(m2*sizeof(int64_t)); pp=0; gen(h+1,n1,0,sums2,&pp);
            for(uint64_t i2=0;i2<m2 && !found;i2++){
              int64_t need=target-sums2[i2];
              uint64_t lo2=0,hi2=m1; while(lo2<hi2){uint64_t mid=(lo2+hi2)/2; if(vc[mid].v<need)lo2=mid+1;else hi2=mid;}
              if(lo2<m1 && vc[lo2].v==need){
                uint64_t code1=vc[lo2].code; uint64_t tmp2=code1;
                for(int k=h;k>=1;k--){int d=tmp2%3;tmp2/=3;delta[k]=(d==1)?1:(d==2)?-1:0;}
                tmp2=i2; for(int k=n1;k>=h+1;k--){int d=tmp2%3;tmp2/=3;delta[k]=(d==1)?1:(d==2)?-1:0;}
                for(int k=n1+1;k<=n1+prefix_vars;k++)delta[k]=pdelta[k];
                for(int k=n1+prefix_vars+1;k<=n;k++)delta[k]=cdelta[k];
                found=1;
              }
            }
            free(sums);free(vc);free(sums2);
          }
        }
      }
    }
    printf("witness delta:");
    for(int k=1;k<=n;k++)printf(" %d",delta[k]);
    printf("\n");
  }
  return 0;
}
