#pragma once
namespace dbhw {
// A disconnected busy endpoint becomes reclaimable after its callback returns.
inline bool retirementExpected(bool occupied,bool inactive,bool retiring){
 return occupied&&(inactive||retiring);
}
// Queue held. Mark disconnection once; retireWorker performs cleanup.
inline bool markInactiveForRetirement(bool inactive,bool &retiring){
 if(!inactive||retiring)return false;
 retiring=true;return true;
}
inline bool canRetire(bool occupied,bool inactive,bool busy,bool retiring,bool parked=false){
 return occupied && inactive && (!busy || parked) && !retiring;
}
}
