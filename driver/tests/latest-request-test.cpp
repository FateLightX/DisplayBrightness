#include "LatestRequest.hpp"
#include <cassert>
#include <cstdio>
int main(){
 dbhw::LatestRequest q;bool start=false;
 assert(q.submit(10,start)&&start);assert(q.take()==10);
 assert(q.submit(30,start)&&!start);
 assert(q.complete(false)); // failure must schedule automatic recovery
 assert(q.failed&&q.busy);assert(q.submit(80,start)&&!start);
 assert(q.take()==80);assert(!q.complete(true));assert(!q.failed);
 for(unsigned i=0;i<1000;i++){
  unsigned v=i%101;assert(q.submit(v,start)&&start);assert(q.take()==v);assert(!q.complete(true));
 }
 assert(!q.submit(101,start));
 assert(q.submit(70,start));assert(q.take()==70);
 for(unsigned i=0;i<10;i++){assert(q.complete(false));assert(q.take()==70);}
 assert(!q.complete(true));

 // A hardware-bound failure has a per-target budget. Repeating the same value
 // cannot extend it, while a genuinely new target starts a fresh cycle.
 dbhw::LatestRequest bounded;bounded.submit(40,start);assert(start&&bounded.take()==40);
 assert(bounded.complete(false,true,2));assert(bounded.take()==40);
 assert(bounded.complete(false,true,2));assert(bounded.take()==40);
 assert(!bounded.complete(false,true,2));assert(bounded.failed&&!bounded.busy);
 assert(bounded.submit(40,start)&&start);assert(bounded.take()==40);
 assert(bounded.complete(false,true,2));assert(bounded.take()==40);
 assert(bounded.complete(false,true,2));assert(bounded.take()==40);
 assert(!bounded.complete(false,true,2));assert(!bounded.busy); // A new user cycle resets the budget.
 assert(bounded.submit(10,start)&&start);assert(bounded.take()==10);
 assert(bounded.complete(false,true,2));assert(bounded.busy);
 assert(bounded.take()==10);assert(bounded.complete(false,true,2));
 dbhw::LatestRequest deferred;deferred.submit(20,start);assert(deferred.take()==20);
 assert(deferred.defer()&&deferred.busy&&deferred.pending&&!deferred.failed);
 assert(deferred.take()==20);assert(!deferred.complete(true));
 assert(deferred.submit(30,start)&&start);assert(deferred.defer(true));assert(deferred.take()==30);assert(!deferred.complete(true));
 dbhw::LatestRequest retry;assert(retry.submit(20,start));assert(retry.take()==20);retry.waitingForRetry=true;
 assert(retry.submit(30,start)&&!start);bool cancelled=false;
 assert(retry.advanceRetry([&](){cancelled=true;return true;}));assert(cancelled&&!retry.waitingForRetry);
 puts("unlimited normal requests; automatic startup recovery; same-target retry budget; new-target recovery; latest target pass");
}
