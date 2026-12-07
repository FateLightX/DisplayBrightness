#include "ReplyMode.hpp"
#include <cassert>
#include <cstdio>
int main(){
 dbhw::ReplyMode reply;using dbhw::ReplyKind;
 assert(reply.select(false,false)==ReplyKind::Simple);
 assert(reply.select(true,false)==ReplyKind::Simple);
 reply.bootstrapReadFinished(ReplyKind::Simple,false);
 assert(reply.select(false,false)==ReplyKind::Simple);
 assert(reply.select(true,false)==ReplyKind::Framed);
 reply.bootstrapReadFinished(ReplyKind::Framed,false);
 assert(reply.select(true,false)==ReplyKind::Simple);
 reply.bootstrapReadFinished(ReplyKind::Framed,true);
 assert(reply.select(true,true)==ReplyKind::Framed);
 assert(reply.select(false,true)==ReplyKind::Unavailable);
 puts("reply mode: simple baseline, advertised fallback and verified binding pass");
}
