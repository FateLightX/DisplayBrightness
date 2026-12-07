#include "RetirePolicy.hpp"
#include <cassert>
#include <cstdio>
int main(){
 for(unsigned bits=0;bits<32;bits++){
  bool occupied=bits&1,inactive=bits&2,busy=bits&4,retiring=bits&8,parked=bits&16;
  assert(dbhw::canRetire(occupied,inactive,busy,retiring,parked)==
   (occupied&&inactive&&(!busy||parked)&&!retiring));
 }
 for(unsigned bits=0;bits<8;bits++){
  bool occupied=bits&1,inactive=bits&2,retiring=bits&4;
  assert(dbhw::retirementExpected(occupied,inactive,retiring)==(occupied&&(inactive||retiring)));
 }
 bool retiring=false;assert(dbhw::markInactiveForRetirement(true,retiring)&&retiring);
 assert(!dbhw::markInactiveForRetirement(true,retiring));
 puts("retirement: inactive/parked slots, admission expectation and single transition pass");
}
