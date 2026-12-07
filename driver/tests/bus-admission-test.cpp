#include "BusAdmission.hpp"
#include <cassert>
#include <cstdio>
int main(){
 dbhw::BusAdmission<8> bus;
 assert(bus.acquire(0));assert(bus.owner==0);
 assert(!bus.acquire(0));assert(!bus.acquire(1)&&bus.parked(1));
 uint32_t ready=bus.release(0);assert(ready==(uint32_t{1}<<1)&&bus.owner==8);
 bus.forget(1);assert(!bus.parked(1));
 assert(bus.acquire(1)&&bus.parked(1)==false);assert(bus.release(1)==0);

 dbhw::BusAdmission<2> waitingBus;dbstate::BootstrapWindow window;
 assert(dbhw::admitVisit(waitingBus,0,window,false,10)==dbhw::VisitAdmission::Ready);
 assert(window.rounds==1);
 assert(dbhw::admitVisit(waitingBus,1,window,false,20)==dbhw::VisitAdmission::Parked);
 assert(window.rounds==1); // Bus wait does not consume the second probe budget.
 waitingBus.release(0);
 assert(dbhw::admitVisit(waitingBus,1,window,false,30)==dbhw::VisitAdmission::Ready);
 assert(window.rounds==2);
 waitingBus.release(1);
 assert(dbhw::admitVisit(waitingBus,1,window,true,60000000030ULL)==dbhw::VisitAdmission::Ready);
 puts("bus admission: parked slots, retirement, owner release and startup deadline pass");
}
