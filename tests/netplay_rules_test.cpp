#undef NDEBUG  // the asserts below are the test, also in a release build
#include "netplay_hooks.h"
#include "event_contract.h"
#include "field_plan.h"
#include "match_rules.h"
#include "netplay_wire.h"
#include <algorithm>
#include "netplay_event_completion.h"
#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>
namespace {
int shared_rules=-1,calls=0;
int rules(){++calls;return shared_rules;}
constexpr std::array<netplay_hooks::RaceRule,5> flags={
 netplay_hooks::Turbo,netplay_hooks::Chickens,netplay_hooks::Invincible,
 netplay_hooks::Durability,netplay_hooks::ManualRecovery};
// Which seats are hunted, with people on any side.
void sides(){
 const auto count=[](const std::vector<bool>&v){return std::count(v.begin(),v.end(),true);};
 const auto person=[](int i){return i==3||i==7||i==9;};
 for(int cars:{1,2,10,24,64,128})for(int want:{1,2,8,50,127})for(int role:{0,1,2})for(int first:{-1,3,7}){
  const auto v=field_plan::hunted_seats(cars,want,role,first,person);
  assert(int(v.size())==cars&&count(v)>=1&&(cars==1||count(v)<cars));
  if(role==field_plan::kHunters&&cars>3+3)for(int i=0;i<cars;++i)assert(!v[size_t(i)]||!person(i));
  if(role==field_plan::kHunted)for(int i=0;i<cars&&cars>4;++i)assert(!person(i)||v[size_t(i)]);
  if(role==field_plan::kUsual&&first>=0&&first<cars)assert(v[size_t(first)]);
 }
 assert(count(field_plan::hunted_seats(128,50,field_plan::kHunters,3,person))==50);
 const auto all=[](int){return true;};
 assert(count(field_plan::hunted_seats(8,1,field_plan::kHunters,0,all))==1);    // nobody else could be hunted
 match_rules::Rules r{.kills=7,.targets=-1,.difficulty=5,.role=2,.hunted_car=505,.other_car=14,.hunt=1,.pairs=1};
 netplay::Writer w;netplay::put_rules(w,r);
 assert(int(w.b.size())==netplay::kRulesBytes);
 netplay::Reader in(w.b.data(),w.b.size());assert(netplay::get_rules(in)==r);
}
// The retail event list 0x3C3A70 in its own order, with what each event has always been online and in the rules menu.
void contracts(){
 using enum events::Online;
 using G=match_rules::ModeRuleGroup;
 struct Known{uint32_t type;events::Online online;G rules;};
 constexpr Known retail[]={
  {0x00002110,Race,G::Race},{0x00002B02,Race,G::Race},{0x00008125,Race,G::Race},{0x00003904,Race,G::Race},
  {0x01002105,Race,G::Race},{0x01002906,Race,G::Race},{0x00042108,Race,G::Race},{0x02002109,Race,G::Race},
  {0x0001210A,Race,G::Race},{0x0010210B,Race,G::Race},{0x0002210C,Race,G::Race},{0x0020210D,Race,G::Race},
  {0x0000210E,Race,G::Race},{0x0100210F,Race,G::Race},{0x00402112,Race,G::Race},{0x08882213,Native,G::Derby},
  {0x00004214,Native,G::Gauntlet},{0x18000215,Native,G::Soccer},{0x18800216,Native,G::Derby},{0x08000217,Native,G::Race},
  {0x00082118,LastMan,G::Race},{0x00042119,Race,G::Race},{0x0880421A,Native,G::Wrangling},{0x1800421C,Native,G::Derby},
  {0x1880221E,Derby,G::Derby},{0x0000011F,Race,G::Race},{0x18802220,Native,G::Derby},{0x18802221,Native,G::Derby},
  {0x18006222,Native,G::CaptureFlag},{0x09002223,Native,G::Detention},{0x18000224,Battle,G::Battle},
  {0x08000226,Native,G::Race},{0x00000127,Native,G::Race}};
 const auto check=[](bool ok,uint32_t type,const char*what){if(!ok){std::fprintf(stderr,"event %08x: %s\n",type,what);std::exit(1);}};
 for(const auto&k:retail){
  const auto*c=events::find(k.type);
  check(c&&&events::of(k.type)==c,k.type,"has no contract");
  check(netplay::event_completion_mode(k.type)==k.online,k.type,"closes differently online");
  check(match_rules::classify_mode("",k.type)==k.rules,k.type,"offers other rules");
  check(&events::of(k.type&0xFFu)==c,k.type,"is not found by its number");
 }
 for(const auto&c:events::kContracts){
  check(c.name&&*c.name&&int(c.start)&&int(c.out)&&int(c.finish)&&int(c.order),c.type,"contract has an empty part");
  // 0x1D99A8 builds a referee for these two bits only: everything else is a race for laps.
  check((c.referee!=events::Referee::None)==bool(c.type&0x600u),c.type,"lap race and referee are mixed up");
  if(c.referee==events::Referee::None)check(c.start==events::Start::Grid,c.type,"a lap race starts on the grid");
  for(const auto&o:events::kContracts)check(&o==&c||(o.type&0xFFu)!=(c.type&0xFFu),c.type,"shares its number");
 }
 check(!events::find(0x12345678)&&events::of(0x12345678).name,0x12345678,"unknown events still get rules");
 check(netplay::event_completion_mode(0x12345678)==Native,0x12345678,"unknown events are left to the game");
}
}
int main(){
 contracts();
 sides();
 using namespace netplay_hooks;
 // Disconnected hooks and an explicitly offline session preserve preferences.
 for(bool personal:{false,true})for(auto flag:flags)assert(rule(flag,personal)==personal);
 assert(race_scale(3.0f,1.0f)==3.0f);
 race_rules=rules;
 for(int offline:{-1,-2}){
  shared_rules=offline;
  for(bool personal:{false,true})for(auto flag:flags)assert(rule(flag,personal)==personal);
  assert(race_scale(3.0f,1.0f)==3.0f);
 }
 // Every advertised host rule combination wins over either saved local value.
 // The same interface serves both roles: there is no host preference exception.
 for(int mask=0;mask<32;++mask){
  shared_rules=mask;
  for(bool personal:{false,true})for(auto flag:flags){
   calls=0;assert(rule(flag,personal)==bool(mask&flag));assert(calls==1);
  }
  assert(race_scale(.1f,1.75f)==1.75f);
  assert(race_scale(50.f,1.f)==1.f);
  assert(race_scale(std::numeric_limits<float>::quiet_NaN(),1.f)==1.f);
  assert(race_scale(std::numeric_limits<float>::infinity(),1.f)==1.f);
 }
 // Unknown protocol bits cannot turn on any known optional advantage.
 shared_rules=0x4000;for(auto flag:flags)assert(!rule(flag,true));
 shared_rules=0;for(auto flag:flags)assert(!rule(flag,true));
 // Local rain/AI/master/native turbo/chicken remnants cannot bypass all-off.
 // Preserve unrelated native state bits while clearing documented combo bits.
 const uint32_t unrelated=0x80000000u;
 for(uint32_t stale=0;stale<256;++stale){
  for(bool turbo:{false,true})for(bool chickens:{false,true}){
   const auto race=online_cheats(stale|unrelated,false,turbo,chickens);
   assert((race&unrelated)==unrelated);
   assert((race&0xA4u)==0);
   assert(bool(race&0x02u)==turbo);
   assert(bool(race&0x08u)==chickens);
   assert(bool(race&0x01u)==(turbo||chickens));
   if(chickens)assert(!(race&0x10u));
   const auto battle=online_cheats(stale|unrelated,true,turbo,chickens);
   assert((battle&0xA4u)==0);
   assert(bool(battle&0x08u)==(chickens||bool(stale&0x08u)));
   assert(bool(battle&0x01u)==(turbo||bool(battle&0x08u)));
  }
 }
 // Leaving the room restores the offline preference immediately.
 shared_rules=-1;for(auto flag:flags)assert(rule(flag,true));
 race_rules=nullptr;assert(race_scale(2.f,1.f)==2.f);
 std::puts("Host race rules override local preferences and scales");
}
