#pragma once
#include <stdint.h>
namespace dbhw {
// doUpdate is a wake/topology hint. DDC work waits for the update to finish and
// for a short quiet interval, then checks that the generation is still current.
struct DisplayUpdateGuard {
 static constexpr uint64_t quietNs=2000000000ULL;
 uint64_t generation=0,untilNs=0;
 unsigned depth=0;
 void begin(){++depth;++generation;}
 void end(uint64_t now){
  if(depth)--depth;
  const uint64_t deadline=now>UINT64_MAX-quietNs?UINT64_MAX:now+quietNs;
  if(deadline>untilNs)untilNs=deadline;
 }
 bool ready(uint64_t now)const{return !depth&&now>=untilNs;}
 bool permits(uint64_t now,uint64_t captured)const{return ready(now)&&captured==generation;}
};
}
