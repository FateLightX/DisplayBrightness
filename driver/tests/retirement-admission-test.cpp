#include "RetirePolicy.hpp"
#include "BootstrapPending.hpp"
#include "EndpointRequests.hpp"
#include <cassert>
#include <cstdio>
int main(){
 dbhw::EndpointRequests old;bool schedule=false,retiring=false;assert(old.submitBootstrap(schedule));
 old.initialized=true;assert(old.submitBrightness(50,schedule));
 assert(!dbhw::canRetire(true,true,old.busy,retiring,false));
 dbstate::BootstrapPending<int,1> tickets;int display=1,frame=2;
 if(dbhw::retirementExpected(true,true,retiring))assert(tickets.offer(&display,&frame)==dbstate::Offer::Inserted);
 assert(tickets.peek(0).display==&display);
 old.stop();assert(dbhw::markInactiveForRetirement(true,retiring));assert(retiring&&!old.busy);
 assert(!dbhw::markInactiveForRetirement(true,retiring));
 auto ticket=tickets.takeMatching(0,&display,&frame);assert(ticket.display==&display&&ticket.frame==&frame);
 assert(!tickets.peek(0).display);assert(!dbhw::retirementExpected(true,false,false));
 assert(dbhw::retirementExpected(true,false,true));
 puts("retirement admission: disconnected delayed slot preserves one bounded ticket");
}
