#include <stddef.h>
#include <stdio.h>
#include <assert.h>
#include <openssl/sha.h>
#include "core.h"
static int digest(const byte*b,u32 n,byte*out){return SHA256(b,n,out)!=0;}
int main(void){
 byte src[]={1,2,3}, lit[]={4,5}, dst[9], expected[]={2,3,4,0,0,1};
 Command good[]={{COPY_SOURCE,1,2},{COPY_LITERAL,0,1},{FILL_ZERO,0,2},{COPY_SOURCE,0,1}};
 assert(apply_commands(good,4,src,3,lit,2,dst,6)&&equal_bytes(dst,expected,6));
 Command bad[]={{COPY_SOURCE,4,1},{COPY_SOURCE,2,2},{COPY_SOURCE,0xffffffff,1},{COPY_SOURCE,0,0xffffffff},{COPY_LITERAL,2,1},{COPY_LITERAL,0,3},{COPY_LITERAL,0xffffffff,1},{FILL_ZERO,1,1},{FILL_ZERO,0,0},{42,0,1}};
 for(u32 i=0;i<sizeof(bad)/sizeof(*bad);i++){for(int j=0;j<9;j++)dst[j]=0xa5;assert(!apply_commands(bad+i,1,src,3,lit,2,dst,6));assert(dst[6]==0xa5&&dst[7]==0xa5&&dst[8]==0xa5);}
 assert(!apply_commands(good,4,src,3,lit,2,dst,5));
 assert(!apply_commands(good,4,src,3,lit,2,dst,7));
 assert(!apply_commands(good,0,src,3,lit,2,dst,6));
 Recipe r=recipes[0];r.start=0xffffffff;assert(!apply_recipe(&r,src,3,dst));
 r=recipes[0];r.count=0xffffffff;assert(!apply_recipe(&r,src,3,dst));
 puts("Command validation: copy/literal/zero, bounds, overflow, unknown operation, length, command range passed.");
}
