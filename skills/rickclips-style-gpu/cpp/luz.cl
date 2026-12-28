// OpenCL C 1.2. A mesma aritmética de interseção do raio.hpp, em dois níveis.
#pragma OPENCL FP_CONTRACT OFF
typedef struct {float4 x0,y0,z0,x1,y1,z1; int4 f,n;} No;
typedef struct {float4 ax,ay,az,bx,by,bz,cx,cy,cz; int4 id;} Face;
typedef struct {float4 a,b,c,t; int raiz,base,mask,obj;} Inst;
typedef struct {float4 o,d;} Consulta;
typedef struct {float t,u,v; int tri,obj;} Hit;
typedef struct {uint id; float t;} Item;
inline float inv(float x){return 1.f/(fabs(x)<1.e-20f?copysign(1.e-20f,x):x);}
inline float3 inversa(float3 d){return (float3)(inv(d.x),inv(d.y),inv(d.z));}
inline int filhos(__global const No *a,int pos,float3 o,float3 r,float fim,Item *pilha,int sp){
 const No q=a[pos];
 float4 x=(q.x0-o.x)*r.x,X=(q.x1-o.x)*r.x,y=(q.y0-o.y)*r.y,Y=(q.y1-o.y)*r.y,z=(q.z0-o.z)*r.z,Z=(q.z1-o.z)*r.z;
 float4 t=fmax(fmax(fmin(x,X),fmin(y,Y)),fmax(fmin(z,Z),0.f));
 float4 f=fmin(fmin(fmax(x,X),fmax(y,Y)),fmin(fmax(z,Z),fim))*1.0000004f;
 int4 sim=(t<=f)&(q.n>=0);int begin=sp;
 for(int i=0;i<4;i++) if(sim[i]){
    if(sp>=48)return -1;
    Item u={(uint)q.f[i]|((uint)q.n[i]<<30),t[i]};int j=sp++;
    while(j>begin&&pilha[j-1].t<u.t){pilha[j]=pilha[j-1];j--;}
    pilha[j]=u;
 }
 return sp;
}
__kernel void lancar(__global const No* arv,__global const Face* tri,__global const Inst* ins,
                     __global const Consulta* raios,__global Hit* out){
 int p=get_global_id(0);Consulta entrada=raios[p];float3 o=entrada.o.xyz,d=entrada.d.xyz,iv=inversa(d);int tipo=(int)entrada.d.w;
 Hit b={entrada.o.w,0,0,-1,-1};
 Item top[48],sub[48];int s=1;top[0]=(Item){0,0};
 while(s>0){
   Item v=top[--s];if(v.t>b.t)continue;int a=v.id&0x3fffffff,qt=v.id>>30;
   if(qt==0){s=filhos(arv,a,o,iv,b.t,top,s);if(s<0){b.obj=-2;break;}continue;}
   for(int h=a;h<a+qt;h++){
     const Inst c=ins[h];if(!(c.mask&(1<<tipo)))continue;
     float3 rel=o-c.t.xyz;
     float3 O=c.a.xyz*rel.x+c.b.xyz*rel.y+c.c.xyz*rel.z;
     float3 D=c.a.xyz*d.x+c.b.xyz*d.y+c.c.xyz*d.z;
     float3 ii=inversa(D);
     int r=1;sub[0]=(Item){0,0};
     while(r>0){
       Item w=sub[--r];if(w.t>b.t)continue;
       if((w.id>>30)==0){r=filhos(arv,c.raiz+w.id,O,ii,b.t,sub,r);if(r<0){b.obj=-2;out[p]=b;return;}continue;}
       const Face T=tri[c.base+(w.id&0x3fffffff)];
       float4 px=D.y*T.cz-D.z*T.cy, py=D.z*T.cx-D.x*T.cz, pz=D.x*T.cy-D.y*T.cx;
       float4 de=T.bx*px+T.by*py+T.bz*pz;
       float4 sx=O.x-T.ax,sy=O.y-T.ay,sz=O.z-T.az;
       float4 qx=sy*T.bz-sz*T.by,qy=sz*T.bx-sx*T.bz,qz=sx*T.by-sy*T.bx;
       float4 invD=1.f/de;
       float4 u=(sx*px+sy*py+sz*pz)*invD,vv=(D.x*qx+D.y*qy+D.z*qz)*invD,tt=(T.cx*qx+T.cy*qy+T.cz*qz)*invD;
       int4 vale=(u>=0.f)&(vv>=0.f)&(u+vv<=1.f)&(tt>1e-5f)&(tt<b.t)&(T.id>=0);
       for(int k=0;k<4;k++)if(vale[k]&&tt[k]<b.t){
         b=(Hit){tt[k],u[k],vv[k],T.id[k],c.obj};
         if(tipo==1){out[p]=b;return;}
       }
     }
   }
 }
 out[p]=b;
}
inline float brilho(float3 a){return a.x*.3f+a.y*.59f+a.z*.11f;}
__kernel void limpar(__global const float *L,__global const float *V,__global const float *N,__global const float *Z,
  __global float *O,__global float *OV,int W,int H,int c,int p,float fl){
 int k=get_global_id(0),y=k/W,x=k-y*W;
 float3 n=vload3(k,N),l=vload3(0,L+k*c);float z=Z[k];
 if(z>9000.f){vstore3(l,0,O+k*c);if(c==4)O[k*c+3]=L[k*c+3];OV[k]=0;return;}
 float K[3]={.375f,.25f,.0625f};float la=brilho(l),iv=1.f/(fl*sqrt(fmax(0.f,V[k]))+.012f+.02f*la),iz=1.f/(.012f*z*p*.35f+.02f),sw=0,sv=0;
 float4 s=(float4)(0.f);
 for(int j=-2;j<=2;j++){
    int Y=y+j*p;if(Y<0||Y>=H)continue;
    for(int i=-2;i<=2;i++){
       int X=x+i*p;if(X<0||X>=W)continue;
       int h=Y*W+X;float3 m=vload3(h,N);float d=m.x*n.x+m.y*n.y+m.z*n.z;if(d<.55f)continue;
       float3 q=vload3(0,L+h*c);float e=fabs(Z[h]-z)*iz+fabs(brilho(q)-la)*iv;if(e>6.f)continue;
       d*=d;d*=d;d*=d;d*=d;float w=K[abs(i)]*K[abs(j)]*d*exp(-e);
       sw+=w;sv+=w*w*V[h];s.xyz+=q*w;if(c==4)s.w+=L[h*4+3]*w;
    }
 }
 if(sw>1.e-6f){s/=sw;vstore3(s.xyz,0,O+k*c);if(c==4)O[k*c+3]=s.w;OV[k]=sv/(sw*sw);}
 else{vstore3(l,0,O+k*c);if(c==4)O[k*c+3]=L[k*c+3];OV[k]=V[k];}
}