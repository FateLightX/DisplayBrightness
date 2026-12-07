#include "EndpointRefresh.hpp"
#include <cassert>
#include <cstdio>
int main(){
 using dbhw::Refresh;using dbhw::endpointRefresh;
 assert(dbhw::interfaceUsable(1,true,false,true));
 assert(!dbhw::interfaceUsable(1,true,true,true));
 assert(!dbhw::interfaceUsable(2,true,false,true));
 assert(!dbhw::interfaceUsable(0,false,false,false));

 int oldBus=0,newBus=0;
 dbhw::ActiveInterfaces<int> buses;
 buses.observe(&oldBus,true);buses.observe(&newBus,false);
 assert(buses.count==1&&buses.unique()==&newBus);
 buses.observe(&oldBus,false);assert(buses.count==2&&!buses.unique());

 // A stopped initialized endpoint must not remain permanently ineligible.
 assert(endpointRefresh(true,true,true,true,true,false,true)==Refresh::Reprobe);
 assert(endpointRefresh(true,false,true,false,true,false,true)==Refresh::Reprobe);
 assert(endpointRefresh(true,false,true,true,false,false,true)==Refresh::Reprobe);
 assert(endpointRefresh(true,false,false,true,true,false,true)==Refresh::Reprobe);
 assert(endpointRefresh(true,false,true,true,true,true,true)==Refresh::Retire);

 // Default recovery is event-triggered. An absent interface keeps the ticket
 // bounded until a usable replacement appears.
 assert(endpointRefresh(true,false,true,false,true,false,false,false,false)==Refresh::Keep);
 assert(endpointRefresh(true,false,true,false,true,false,false,false,true)==Refresh::Reprobe);
 assert(endpointRefresh(true,false,false,true,true,false,false,false,true)==Refresh::Reprobe);
 assert(endpointRefresh(true,false,true,true,true,false,false,false,true)==Refresh::Keep);

 // First probe failed, then the same display gained a different usable bus or
 // binding. A repeated event for the same stopped resources stays bounded.
 assert(endpointRefresh(false,true,true,false,false,false,false,false,true)==Refresh::Reprobe);
 assert(endpointRefresh(false,true,false,false,false,false,false,false,true)==Refresh::Reprobe);
 assert(endpointRefresh(false,true,true,true,false,false,false,false,true)==Refresh::Keep);
 assert(endpointRefresh(false,false,true,false,false,false,false,true,true)==Refresh::Keep);
 assert(endpointRefresh(false,false,true,false,false,true,false,true,true)==Refresh::Keep);
 assert(endpointRefresh(false,false,true,true,false,true,true)==Refresh::Retire);

 // Mode-change/enabled path retains the upstream provider and binding policy.
 assert(endpointRefresh(true,false,true,true,true,true,true,false,true)==Refresh::Retire);
 assert(endpointRefresh(true,false,false,true,true,false,true,false,true)==Refresh::Reprobe);
 assert(endpointRefresh(true,false,true,false,true,false,true,false,true)==Refresh::Reprobe);
 assert(endpointRefresh(true,false,true,true,false,false,true,false,true)==Refresh::Reprobe);
 assert(endpointRefresh(true,false,true,true,true,false,true,false,true)==Refresh::Keep);
 puts("endpoint refresh: active replacement, stopped readmit, native ownership and bounded startup policy pass");
}
