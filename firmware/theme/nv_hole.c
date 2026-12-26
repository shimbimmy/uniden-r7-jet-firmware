static int sm(int a,int b,int x){ int t=clampi((x-a)*256/(b-a),0,256); return t*t*(768-2*t)>>16; }          /* smooth step, 0-256 */
static int root(int v){ int r=0; for(int b=v>>16?1<<15:1<<7;b;b>>=1) if((r+b)*(r+b)<=v) r+=b; return r; }


#define FQ(a) ({ int a_=(a), i_=a_>>4&63; sn[i_]+((sn[i_+1]-sn[i_])*(a_&15)>>4); })                              /* Q and by, written out where they are used thousands of times a picture */
