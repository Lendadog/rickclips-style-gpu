#pragma once
#include "base.hpp"
#include <chrono>
#include <stdexcept>
#if !defined(_WIN64)
#error Esta edicao precisa do Windows x64
#endif
namespace placa {
// Sem SDK. Carregar somente o ICD instalado pelo sistema.
extern "C" __declspec(dllimport) void* __stdcall LoadLibraryExW(const wchar_t*,void*,unsigned long);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void*,const char*);
using ptr=void*;using u=uint32_t;using ul=uint64_t;using sz=size_t;
inline ptr simbolo(const char* name){
 static ptr lib=LoadLibraryExW(L"OpenCL.dll",nullptr,0x800);
 if(!lib)erro("OpenCL.dll ausente. Use o driver NVIDIA ou selecione CPU.");
 auto v=GetProcAddress(lib,name);if(!v)erro(string("Falta ")+name);return v;
}
#define API_CL(ret,fn,...) using fn##Type=ret(__stdcall*)(__VA_ARGS__); fn##Type fn=(fn##Type)simbolo(#fn)
struct Driver{
 API_CL(int,clGetPlatformIDs,u,ptr*,u*);
 API_CL(int,clGetDeviceIDs,ptr,ul,u,ptr*,u*);
 API_CL(int,clGetDeviceInfo,ptr,u,sz,ptr,sz*);
 API_CL(ptr,clCreateContext,const intptr_t*,u,const ptr*,ptr,ptr,int*);
 API_CL(ptr,clCreateCommandQueue,ptr,ptr,ul,int*);
 API_CL(ptr,clCreateProgramWithSource,ptr,u,const char**,const sz*,int*);
 API_CL(int,clBuildProgram,ptr,u,const ptr*,const char*,ptr,ptr);
 API_CL(int,clGetProgramBuildInfo,ptr,ptr,u,sz,ptr,sz*);
 API_CL(ptr,clCreateKernel,ptr,const char*,int*);
 API_CL(ptr,clCreateBuffer,ptr,ul,sz,ptr,int*);
 API_CL(int,clSetKernelArg,ptr,u,sz,const void*);
 API_CL(int,clEnqueueNDRangeKernel,ptr,ptr,u,const sz*,const sz*,const sz*,u,const ptr*,ptr*);
 API_CL(int,clEnqueueReadBuffer,ptr,ptr,u,sz,sz,ptr,u,const ptr*,ptr*);
 API_CL(int,clEnqueueWriteBuffer,ptr,ptr,u,sz,sz,const void*,u,const ptr*,ptr*);
 API_CL(int,clReleaseMemObject,ptr);
 API_CL(int,clReleaseCommandQueue,ptr);
 API_CL(int,clReleaseKernel,ptr);
 API_CL(int,clReleaseProgram,ptr);
 API_CL(int,clReleaseContext,ptr);
};
#undef API_CL
inline void ok(int e,const char* passo){if(e)erro(fmt("OpenCL %d (%s). Verifique VRAM/driver ou escolha CPU.",e,passo));}
inline double agora(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
struct Motor:Driver{
 ptr dev{},ctx{},program{};string nome;
 std::atomic<ul> raios{0},pixels{0},resgates{0};
 double inicio=0;
 string info(ptr d,u k){char r[1024]={};ok(clGetDeviceInfo(d,k,sizeof r,r,nullptr),"device info");return r;}
 Motor(){
   double t=agora();u n=0;ok(clGetPlatformIDs(0,nullptr,&n),"ICD");vector<ptr> p(n);
   ok(clGetPlatformIDs(n,p.data(),nullptr),"plataformas");
   for(ptr a:p){
     u nd=0;if(clGetDeviceIDs(a,4,0,nullptr,&nd)||!nd)continue;
     vector<ptr>d(nd);ok(clGetDeviceIDs(a,4,nd,d.data(),nullptr),"GPU");
     for(ptr b:d){
       auto s=info(b,0x102b);if(info(b,0x102c).find("NVIDIA")==string::npos)continue;
       if(!dev||s.find("5060")!=string::npos){dev=b;nome=s;}
     }
   }
   if(!dev)erro("GPU NVIDIA OpenCL indisponivel. Para CPU use RICK_DEVICE=cpu.");
   int e=0;ctx=clCreateContext(nullptr,1,&dev,nullptr,nullptr,&e);ok(e,"contexto");
   auto src=le_arquivo(PASTA_SKILL()/"cpp/luz.cl");auto s=src.c_str();
   program=clCreateProgramWithSource(ctx,1,&s,nullptr,&e);ok(e,"programa");
   e=clBuildProgram(program,1,&dev,"-cl-std=CL1.2 -cl-fp32-correctly-rounded-divide-sqrt",nullptr,nullptr);
   if(e){char log[16384]={};clGetProgramBuildInfo(program,dev,0x1183,sizeof log,log,nullptr);fprintf(stderr,"%s\n",log);ok(e,"kernel");}
   inicio=agora()-t;printf("GPU %s | %s | inicializacao %.4f s\n",nome.c_str(), info(dev,0x102f).c_str(),inicio);fflush(stdout);
 }
 ~Motor(){clReleaseProgram(program);clReleaseContext(ctx);}
};
inline Motor& motor(){static Motor m;return m;}
inline bool ligada(){const char* p=getenv("RICK_DEVICE");return !(p&&string(p)=="cpu");}
struct Buffer{
 ptr mem{};sz cap{};
 Buffer()=default;Buffer(const Buffer&)=delete;
 void reserva(sz bytes,const void* dados=nullptr){
   if(mem&&!dados&&bytes<=cap)return;
   if(mem)motor().clReleaseMemObject(mem);
   int e=0;cap=bytes?bytes:16;mem=motor().clCreateBuffer(motor().ctx,dados&&bytes?36:1,cap,bytes?const_cast<void*>(dados):nullptr,&e);ok(e,"alocacao");
 }
 template<class T> void copia(const vector<T>& v){reserva(v.size()*sizeof(T),v.data());}
 ~Buffer(){if(mem)motor().clReleaseMemObject(mem);}
};
struct Fila {
 ptr q{},k{};
 Fila(const char* name){int e=0;auto& m=motor();q=m.clCreateCommandQueue(m.ctx,m.dev,0,&e);ok(e,"fila");k=m.clCreateKernel(m.program,name,&e);ok(e,name);}
 ~Fila(){motor().clReleaseKernel(k);motor().clReleaseCommandQueue(q);}
 Fila(const Fila&)=delete;
 template<class T>void arg(int i,const T& v){ok(motor().clSetKernelArg(k,i,sizeof(T),&v),"argumento");}
 void arg(int i,const Buffer& b){arg(i,b.mem);}
 template<class T>void envia(Buffer& b,const vector<T>& a){
    auto l=a.size()*sizeof(T);b.reserva(l);ok(motor().clEnqueueWriteBuffer(q,b.mem,0,0,l,a.data(),0,nullptr,nullptr),"escrita");
 }
 template<class T>void recebe(const Buffer& b,vector<T>& a){ok(motor().clEnqueueReadBuffer(q,b.mem,1,0,a.size()*sizeof(T),a.data(),0,nullptr,nullptr),"leitura");}
 void roda(sz n){ok(motor().clEnqueueNDRangeKernel(q,k,1,nullptr,&n,nullptr,0,nullptr,nullptr),"execucao");}
};
}