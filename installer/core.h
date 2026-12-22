#ifndef CORE_H
#define CORE_H
typedef unsigned char byte;
typedef unsigned int u32;
enum { COPY_SOURCE=0, COPY_LITERAL=1, FILL_ZERO=2 };
typedef struct {u32 kind,offset,len;} Command;
typedef struct {wchar_t name[64]; u32 source_size,target_size; byte source_sha[32],target_sha[32];u32 start,count;} Recipe;
#include "recipe.inc"
static void copy_bytes(byte*d,const byte*s,u32 n){while(n--)*d++=*s++;}
static int equal_bytes(const byte*a,const byte*b,u32 n){while(n--)if(*a++!=*b++)return 0;return 1;}
static int digest(const byte*,u32,byte*);
static int identity(const byte*b,u32 n,u32 expected,const byte*h){byte actual[32];return n==expected&&digest(b,n,actual)&&equal_bytes(actual,h,32);}
/* No source bytes embedded; only authenticated source copies, new literals and zeros. */
static int apply_commands(const Command*c,u32 count,const byte*src,u32 size,const byte*lit,u32 lit_size,byte*dst,u32 capacity){
 u32 out=0;
 for(u32 i=0;i<count;i++){
  u32 p=c[i].offset,n=c[i].len;
  if(!n||n>capacity-out)return 0;
  if(c[i].kind==COPY_SOURCE){if(p>size||n>size-p)return 0;copy_bytes(dst+out,src+p,n);}
  else if(c[i].kind==COPY_LITERAL){if(p>lit_size||n>lit_size-p)return 0;copy_bytes(dst+out,lit+p,n);}
  else if(c[i].kind==FILL_ZERO){if(p)return 0;for(u32 j=0;j<n;j++)dst[out+j]=0;}
  else return 0;
  out+=n;
 }
 return out==capacity;
}
static int apply_recipe(const Recipe*r,const byte*src,u32 size,byte*dst){
 if(r->target_size>MAX_FILE||size>MAX_FILE||r->start>NCOMMANDS||r->count>NCOMMANDS-r->start)return 0;
 if(!identity(src,size,r->source_size,r->source_sha))return 0;
 if(!apply_commands(commands+r->start,r->count,src,size,payload,PAYLOAD_SIZE,dst,r->target_size))return 0;
 return identity(dst,r->target_size,r->target_size,r->target_sha);
}
#endif
