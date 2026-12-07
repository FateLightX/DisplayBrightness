#include "DisplayUpdateGuard.hpp"
#include "LatestRequest.hpp"
#include <cassert>
#include <cstdio>
int main(){
 using dbhw::DisplayUpdateGuard;
 DisplayUpdateGuard guard;
 assert(guard.ready(0));
 guard.begin();auto old=guard.generation;assert(!guard.ready(10000000000ULL));
 guard.begin();guard.end(100);assert(!guard.ready(3000000000ULL));
 guard.end(1000000000ULL);assert(!guard.ready(2999999999ULL));assert(guard.ready(3000000000ULL));
 guard.begin();guard.end(2500000000ULL);assert(!guard.ready(3000000000ULL));assert(guard.ready(4500000000ULL));
 assert(!guard.permits(4500000000ULL,old));assert(guard.permits(4500000000ULL,guard.generation));

 dbhw::LatestRequest request;bool schedule=false;assert(request.submit(20,schedule)&&schedule);
 unsigned desired=request.take();assert(desired==20);
 guard.begin();guard.end(5000000000ULL);
 assert(request.submit(80,schedule)&&!schedule);
 assert(!guard.permits(7000000000ULL,old));
 assert(request.defer()&&request.busy&&request.pending&&!request.failed);
 desired=request.take();assert(desired==80);assert(!request.complete(true));

 dbhw::LatestRequest bootstrap;assert(bootstrap.submit(0,schedule));bootstrap.take();assert(!bootstrap.defer(true));
 assert(bootstrap.submit(90,schedule));assert(bootstrap.defer(true));assert(bootstrap.take()==90);assert(!bootstrap.complete(true));
 puts("display update guard: nested updates, stale cycle deferral and latest target pass");
}
