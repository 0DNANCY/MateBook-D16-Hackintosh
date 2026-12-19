#include "BLTPModeGuard.hpp"
#include <cassert>
int main(){
 BLTPModeGuard guard;
 unsigned long long t=0;
 auto mouse=[&](){return guard.observe(7,1,t+=10000000);};
 auto pad=[&](){assert(!guard.observe(32,4,t+=10000000));};
 auto trip=[&](){assert(!mouse());assert(!mouse());assert(mouse());};
 for(int i=0;i<500;i++){pad();assert(!mouse());assert(!mouse());}
 assert(!guard.observe(32,1,t));assert(!mouse());t+=300000000;
 trip();for(int i=0;i<199;i++)assert(!mouse());assert(mouse());
 for(int i=0;i<900;i++)assert(!mouse());
 for(int i=0;i<50;i++){pad();t+=2100000000;trip();}
}
