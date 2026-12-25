#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>
#include "animation/animation.hpp"
#include "core/math.hpp"

namespace cote {
using V3=ue::core::Vec3;
struct Shot { V3 p,v; float life=3.0f,damage=1.0f; bool hostile=false,charged=false; };
struct Particle { V3 p,v; float life=.5f,size=1.0f; std::uint8_t kind=0; };
enum class EnemyKind { Patrol, Pursuit, Interceptor, Turret, Elite };
struct Enemy { V3 p; float hp=2.0f,phase=0.0f,cooldown=0.0f; bool alive=true; EnemyKind kind=EnemyKind::Pursuit; };
enum class State { Playing, Won, Lost };
enum class MissionPhase { Drones, Defenses, Core, Complete };
inline const char* BossName(int mission) {
 switch(std::clamp(mission,1,5)) {
  case 1:return "FORTRESS WARDEN";
  case 2:return "ASHEN SENTINEL";
  case 3:return "ORBITAL EXECUTOR";
  case 4:return "VOID REAVER";
  default:return "CITADEL OVERLORD";
 }
}
enum class AudioCue { PlayerFire, ChargedFire, EnemyFire, EnemyDestroyed, DefenseDestroyed, PlayerDamaged, FortressDamaged, BossTelegraph, BossAttack, BossVulnerable, BossStage, BossDestroyed, Victory, Defeat };
struct AudioEvent { int tick=0; AudioCue cue=AudioCue::PlayerFire; };
struct DeterministicAudioBackend { std::vector<AudioEvent> events; void Emit(int at,AudioCue cue){events.push_back({at,cue});} };
struct Game {
 V3 player{-8,-8,.65f},velocity{};
 float playerHp=100,coreHp=100,energy=100,wing=0;
 int lives=3,score=0,tick=0,invulnerable=0,chargeTicks=0,fireCooldown=0,mission=1;
 int coreVulnerabilityTicks=0,coreWindowCooldown=0,bossTelegraphTicks=0,bossAttackCooldown=0,bossAttackPattern=0,bossDamageStage=0;
 State state=State::Playing; MissionPhase phase=MissionPhase::Drones; bool paused=false; DeterministicAudioBackend audio;
 std::vector<Shot> shots,enemyShots;
 std::vector<Particle> particles;
 std::vector<Enemy> drones{
  {{-2,-1,.65f},2,0,0,true,EnemyKind::Patrol},
  {{1,-3,.65f},2,1,0,true,EnemyKind::Pursuit},
  {{-4,2,.65f},3,2,0,true,EnemyKind::Interceptor},
  {{-1,4,.65f},4,0,0,true,EnemyKind::Elite}};
 std::vector<Enemy> defenses{
  {{2,7,1.2f},5,0,1.0f,true,EnemyKind::Turret},
  {{5,8,1.2f},5,1,1.5f,true,EnemyKind::Turret},
  {{8,5,1.2f},5,2,2.0f,true,EnemyKind::Turret}};
 std::shared_ptr<ue::anim::AnimationClip> wingClip;
 ue::anim::AnimationPlayer wingPlayer;

 Game() {
  wingClip=std::make_shared<ue::anim::AnimationClip>();
  wingClip->name="yar-wing-flap"; wingClip->loop=true; wingClip->SetDuration(.32f);
  auto& track=wingClip->floatTracks["flap"];
  track.AddKey(0.0f,-.32f,ue::anim::Interp::Smooth);
  track.AddKey(.16f,.32f,ue::anim::Interp::Smooth);
  track.AddKey(.32f,-.32f,ue::anim::Interp::Smooth);
  wingPlayer.Play(wingClip);
 }
 void ConfigureMission() {
  mission=std::clamp(mission,1,5);
  bossAttackPattern=(mission-1)%5;
  if(mission==1)return;
  const float enemyHp=2.0f+static_cast<float>(mission-1)*.65f;
  const float turretHp=5.0f+static_cast<float>(mission-1)*1.1f;
  drones.clear();defenses.clear();
  auto addDrone=[&](float x,float y,EnemyKind kind,float phase) {
   drones.push_back({{x,y,.65f},enemyHp,phase,0,true,kind});
  };
  auto addTurret=[&](float x,float y,float cooldown) {
   defenses.push_back({{x,y,1.2f},turretHp,static_cast<float>(mission)*.7f,cooldown,true,EnemyKind::Turret});
  };
  if(mission==2) {
   addDrone(-6,-1,EnemyKind::Patrol,0);addDrone(-2,3,EnemyKind::Pursuit,1);
   addDrone(2,-3,EnemyKind::Interceptor,2);addDrone(5,2,EnemyKind::Elite,3);
   addDrone(-5,6,EnemyKind::Pursuit,4);
   addTurret(2,7,.8f);addTurret(6,7,1.2f);addTurret(8,3,1.6f);
  } else if(mission==3) {
   addDrone(-7,-5,EnemyKind::Interceptor,0);addDrone(-4,1,EnemyKind::Elite,1);
   addDrone(0,-5,EnemyKind::Pursuit,2);addDrone(4,-1,EnemyKind::Patrol,3);
   addDrone(-2,6,EnemyKind::Elite,4);addDrone(5,5,EnemyKind::Interceptor,5);
   addTurret(-1,8,.7f);addTurret(3,8,1.0f);addTurret(7,6,1.3f);addTurret(8,1,1.6f);
  } else if(mission==4) {
   addDrone(-8,-6,EnemyKind::Elite,0);addDrone(-6,0,EnemyKind::Interceptor,1);
   addDrone(-2,-4,EnemyKind::Pursuit,2);addDrone(2,-1,EnemyKind::Elite,3);
   addDrone(5,1,EnemyKind::Interceptor,4);addDrone(-3,7,EnemyKind::Pursuit,5);
   addDrone(4,7,EnemyKind::Patrol,6);
   addTurret(-2,8,.6f);addTurret(2,8,.8f);addTurret(6,8,1.0f);addTurret(8,3,1.2f);
  } else {
   addDrone(-8,-7,EnemyKind::Elite,0);addDrone(-7,-1,EnemyKind::Interceptor,1);
   addDrone(-4,4,EnemyKind::Pursuit,2);addDrone(0,-6,EnemyKind::Elite,3);
   addDrone(3,-2,EnemyKind::Interceptor,4);addDrone(6,2,EnemyKind::Elite,5);
   addDrone(-1,7,EnemyKind::Pursuit,6);addDrone(5,7,EnemyKind::Interceptor,7);
   addTurret(-4,8,.45f);addTurret(0,8,.6f);addTurret(4,8,.75f);
   addTurret(8,4,.9f);addTurret(8,0,1.05f);
  }
  coreHp=100.0f+static_cast<float>(mission-1)*22.0f;
 }
 void BeginMission(int number,bool resetScore=false) {
  const int total=resetScore?0:score;
  *this=Game{};
  score=total;mission=std::clamp(number,1,5);ConfigureMission();
 }
 void Restart(){BeginMission(1,true);}
 void RestartCurrentMission(){BeginMission(mission,false);}
 void AdvanceMission(){if(mission<5)BeginMission(mission+1,false);}
 bool SaveProgress(const std::string& path) const {
  // Reject invalid in-memory state rather than persisting a save that cannot be loaded.
  if(mission<1||mission>5||score<0||lives<1||lives>3||
     !std::isfinite(playerHp)||playerHp<=0||playerHp>100||
     !std::isfinite(energy)||energy<0||energy>100)return false;

  // Write beside the destination, then rename. On filesystems with atomic rename
  // replacement this prevents a crash from leaving a partially-written save.
  const std::filesystem::path destination(path);
  std::filesystem::path temporary=destination;
  temporary += ".tmp";
  std::ofstream out(temporary,std::ios::binary|std::ios::trunc);
  if(!out)return false;
  out<<"COTE_SAVE 1\\n"<<mission<<' '<<score<<' '<<lives<<' '<<playerHp<<' '<<energy<<'\\n';
  out.flush();
  if(!out.good()){
   out.close();
   std::error_code cleanupError;
   std::filesystem::remove(temporary,cleanupError);
   return false;
  }
  out.close();
  if(out.fail()){
   std::error_code cleanupError;
   std::filesystem::remove(temporary,cleanupError);
   return false;
  }
  std::error_code renameError;
  std::filesystem::rename(temporary,destination,renameError);
  if(renameError){
   std::error_code cleanupError;
   std::filesystem::remove(temporary,cleanupError);
   return false;
  }
  return true;
 }
 bool LoadProgress(const std::string& path) {
  std::ifstream in(path,std::ios::binary);
  std::string magic;int version=0,m=0,savedScore=0,savedLives=0;
  float savedHp=0,savedEnergy=0;
  if(!(in>>magic>>version)||magic!="COTE_SAVE"||version!=1||
     !(in>>m>>savedScore>>savedLives>>savedHp>>savedEnergy))return false;
  // Accept trailing whitespace only. Extra tokens, truncation, NaN and infinity
  // must not silently become a partially trusted campaign restore.
  in>>std::ws;
  if(in.peek()!=std::char_traits<char>::eof()||
     m<1||m>5||savedScore<0||savedLives<1||savedLives>3||
     !std::isfinite(savedHp)||savedHp<=0||savedHp>100||
     !std::isfinite(savedEnergy)||savedEnergy<0||savedEnergy>100)return false;
  BeginMission(m,true);score=savedScore;lives=savedLives;playerHp=savedHp;energy=savedEnergy;
  return true;
 }
 void Burst(const V3& at,int count,float speed,std::uint8_t kind) {
  for(int i=0;i<count;++i) {
   const float angle=static_cast<float>(i)*2.39996323f+static_cast<float>(tick)*.017f;
   const float scale=speed*(.65f+.35f*static_cast<float>((i%5)+1)/5.0f);
   particles.push_back({at,{std::cos(angle)*scale,std::sin(angle)*scale,0},
     .32f+.04f*static_cast<float>(i%5),.65f+.12f*static_cast<float>(i%4),kind});
  }
 }
 static float Length(float x,float y){return std::sqrt(x*x+y*y);}
 static V3 Direction(const V3& from,const V3& to){
  float x=to.x-from.x,y=to.y-from.y,n=Length(x,y);
  return n>.0001f?V3{x/n,y/n,0}:V3{0,0,0};
 }
 bool CoreUnlocked() const {
  return std::none_of(drones.begin(),drones.end(),[](const Enemy&e){return e.alive;}) &&
         std::none_of(defenses.begin(),defenses.end(),[](const Enemy&e){return e.alive;});
 }
 bool CoreVulnerable() const { return CoreUnlocked() && coreVulnerabilityTicks>0; }
 void RefreshPhase(){
  if(CoreUnlocked()) {
   if(phase!=MissionPhase::Core) {
    coreVulnerabilityTicks=std::max(65,120-(mission-1)*10); coreWindowCooldown=std::max(105,210-(mission-1)*18); bossAttackCooldown=std::max(42,75-(mission-1)*7);
    audio.Emit(tick,AudioCue::BossVulnerable);
   }
   phase=MissionPhase::Core;
  } else if(std::none_of(drones.begin(),drones.end(),[](const Enemy&e){return e.alive;})) phase=MissionPhase::Defenses;
  else phase=MissionPhase::Drones;
 }
 void UpdateBoss(){
  if(!CoreUnlocked()) return;
  if(coreVulnerabilityTicks>0) --coreVulnerabilityTicks;
  else if(coreWindowCooldown>0) --coreWindowCooldown;
  else { coreVulnerabilityTicks=90; coreWindowCooldown=210; audio.Emit(tick,AudioCue::BossVulnerable); }
  if(bossTelegraphTicks>0) {
   --bossTelegraphTicks;
   if(bossTelegraphTicks==0) {
    const V3 origin{8,8,1.2f}; const V3 aim=Direction(origin,player);
    const float base=std::atan2(aim.y,aim.x);
    int count=5+std::min(3,mission-1);
    if(bossAttackPattern==1)count=8+std::min(4,mission-1);
    else if(bossAttackPattern==2)count=3+std::min(6,mission-1);
    else if(bossAttackPattern==3)count=mission>=4?8:4;
    else if(bossAttackPattern==4)count=10+mission;
    for(int i=0;i<count;++i) {
     float angle=base;
     if(bossAttackPattern==0) angle+=(-.72f+.36f*static_cast<float>(i));
     else if(bossAttackPattern==1) angle=static_cast<float>(i)*6.283185307f/static_cast<float>(count);
     else if(bossAttackPattern==2) angle+=(-.28f+.28f*static_cast<float>(i));
     else if(bossAttackPattern==3) angle=static_cast<float>(i%4)*1.570796327f+(i>=4?.785398163f:0.0f);
     else angle=static_cast<float>(i)*6.283185307f/static_cast<float>(count)+static_cast<float>(tick)*.025f;
     const float baseSpeed=bossAttackPattern==1?.105f:(bossAttackPattern==4?.16f:(bossDamageStage==0?.145f:.17f));
     const float speed=baseSpeed*(1.0f+.055f*static_cast<float>(mission-1));
     enemyShots.push_back({origin,{std::cos(angle)*speed,std::sin(angle)*speed,0},5.0f,12.0f+2.0f*static_cast<float>(mission-1),true,false});
    }
    Burst(origin,18,.12f,2); audio.Emit(tick,AudioCue::BossAttack);
    bossAttackCooldown=std::max(62,180-bossDamageStage*25-(mission-1)*15);
   }
  } else if(bossAttackCooldown>0) --bossAttackCooldown;
  else { bossTelegraphTicks=45; bossAttackPattern=(bossAttackPattern+1)%5; audio.Emit(tick,AudioCue::BossTelegraph); }
 }

 void Step(float dx,float dy,bool fire,bool charge=false){
  if(state!=State::Playing||paused)return;
  ++tick; if(invulnerable>0)--invulnerable; if(fireCooldown>0)--fireCooldown;
  UpdateBoss();
  float n=Length(dx,dy); if(n>1.0f){dx/=n;dy/=n;}
  velocity.x=(velocity.x+dx*.035f)*.88f; velocity.y=(velocity.y+dy*.035f)*.88f;
  float speed=Length(velocity.x,velocity.y); if(speed>.25f){velocity.x*=.25f/speed;velocity.y*=.25f/speed;}
  player.x=std::clamp(player.x+velocity.x,-10.0f,10.0f);
  player.y=std::clamp(player.y+velocity.y,-10.0f,10.0f);
  if(player.x<=-10||player.x>=10)velocity.x=0;
  if(player.y<=-10||player.y>=10)velocity.y=0;
  wingPlayer.Update(1.0f/60.0f);
  auto sample=wingPlayer.Sample(); auto it=sample.floats.find("flap"); wing=it==sample.floats.end()?0.0f:it->second;
  if(charge&&energy>0){++chargeTicks;energy=std::max(0.0f,energy-.25f);}
  if(!charge&&chargeTicks>=30&&fireCooldown==0){
   V3 target=CoreVulnerable()?V3{8,8,4.8f}:NearestTarget();
   V3 dir=Direction(player,target); shots.push_back({player,{dir.x*.34f,dir.y*.34f,0},4.0f,4.0f,false,true}); audio.Emit(tick,AudioCue::ChargedFire);
   chargeTicks=0;fireCooldown=24;
  } else if(!charge&&fire&&fireCooldown==0){
   V3 target=NearestTarget(); V3 dir=Direction(player,target);
   shots.push_back({player,{dir.x*.48f,dir.y*.48f,0},3.0f,1.0f,false,false});fireCooldown=8; audio.Emit(tick,AudioCue::PlayerFire);
  }
  for(auto&s:shots){s.p.x+=s.v.x;s.p.y+=s.v.y;s.life-=1.0f/60.0f;}
  for(auto&s:shots){
   if(s.life<=0)continue;
   if(CoreVulnerable()&&std::hypot(s.p.x-8,s.p.y-8)<.9f){
    coreHp=std::max(0.0f,coreHp-s.damage*3.0f);s.life=0;score+=100;
    const int nextStage=coreHp<=35.0f?2:(coreHp<=70.0f?1:0);
    if(nextStage>bossDamageStage){bossDamageStage=nextStage;audio.Emit(tick,AudioCue::BossStage);Burst({8,8,1.2f},24,.18f,4);}
    Burst(s.p,14,.14f,2);audio.Emit(tick,AudioCue::FortressDamaged);continue;
   }
   auto hit=[&](std::vector<Enemy>& list,int points){
    for(auto&e:list)if(e.alive&&std::hypot(s.p.x-e.p.x,s.p.y-e.p.y)<.7f){
     e.hp-=s.damage;s.life=0;
     if(e.hp<=0){e.alive=false;score+=points;Burst(e.p,e.kind==EnemyKind::Turret?18:12,.15f,e.kind==EnemyKind::Turret?1:0);audio.Emit(tick,points>=500?AudioCue::DefenseDestroyed:AudioCue::EnemyDestroyed);}
     else Burst(s.p,4,.07f,4);
     return true;
    }return false;
   };
   if(!hit(drones,250))hit(defenses,500);
  }
  shots.erase(std::remove_if(shots.begin(),shots.end(),[](const Shot&s){return s.life<=0;}),shots.end());
  for(auto&e:drones)if(e.alive){
   e.phase+=1.0f/60.0f;
   V3 d=Direction(e.p,player);
   switch(e.kind){
    case EnemyKind::Patrol:e.p.x+=std::sin(e.phase*2.0f)*.025f;e.p.y+=std::cos(e.phase*1.5f)*.018f;break;
    case EnemyKind::Pursuit:e.p.x+=d.x*.020f;e.p.y+=d.y*.020f;break;
    case EnemyKind::Interceptor:e.p.x+=d.x*.013f+std::cos(e.phase*3)*.025f;e.p.y+=d.y*.013f+std::sin(e.phase*3)*.025f;break;
    case EnemyKind::Elite:e.p.x+=d.x*.014f+std::sin(e.phase*5)*.03f;e.p.y+=d.y*.014f+std::cos(e.phase*4)*.03f;break;
    case EnemyKind::Turret:break;
   }
   e.cooldown-=1.0f/60.0f;
   if(e.cooldown<=0&&std::hypot(player.x-e.p.x,player.y-e.p.y)<13){
    V3 aim=Direction(e.p,player);enemyShots.push_back({e.p,{aim.x*.16f,aim.y*.16f,0},4,12,true,false});audio.Emit(tick,AudioCue::EnemyFire);
    e.cooldown=(e.kind==EnemyKind::Elite?.9f:1.8f)*std::max(.48f,1.0f-.09f*static_cast<float>(mission-1));
   }
   if(std::hypot(player.x-e.p.x,player.y-e.p.y)<.65f&&invulnerable==0)DamagePlayer(15);
  }
  for(auto&e:defenses)if(e.alive){
   e.cooldown-=1.0f/60.0f;
   if(e.cooldown<=0){V3 aim=Direction(e.p,player);enemyShots.push_back({e.p,{aim.x*.13f*(1.0f+.04f*(mission-1)),aim.y*.13f*(1.0f+.04f*(mission-1)),0},5,10.0f+1.5f*(mission-1),true,false});audio.Emit(tick,AudioCue::EnemyFire);e.cooldown=2.2f*std::max(.5f,1.0f-.08f*(mission-1));}
  }
  for(auto&s:enemyShots){s.p.x+=s.v.x;s.p.y+=s.v.y;s.life-=1.0f/60.0f;
   if(s.life>0&&std::hypot(s.p.x-player.x,s.p.y-player.y)<.55f){if(invulnerable==0)DamagePlayer(s.damage);s.life=0;}}
  enemyShots.erase(std::remove_if(enemyShots.begin(),enemyShots.end(),[](const Shot&s){return s.life<=0;}),enemyShots.end());
  for(auto&p:particles){p.p.x+=p.v.x;p.p.y+=p.v.y;p.v.x*=.94f;p.v.y*=.94f;p.life-=1.0f/60.0f;}
  particles.erase(std::remove_if(particles.begin(),particles.end(),[](const Particle&p){return p.life<=0;}),particles.end());
  energy=std::min(100.0f,energy+.08f);RefreshPhase();
  if(coreHp<=0){Burst({8,8,1.2f},64,.30f,1);bossTelegraphTicks=0;state=State::Won;phase=MissionPhase::Complete;score+=5000;audio.Emit(tick,AudioCue::BossDestroyed);audio.Emit(tick,AudioCue::Victory);}
 }
 void DamagePlayer(float damage){
  if(invulnerable>0||state!=State::Playing)return;
  playerHp-=damage;invulnerable=90;Burst(player,12,.16f,3);audio.Emit(tick,AudioCue::PlayerDamaged);
  if(playerHp<=0){--lives;if(lives<=0){state=State::Lost;audio.Emit(tick,AudioCue::Defeat);return;}
   playerHp=100;player={-8,-8,.65f};velocity={0,0,0};invulnerable=150;enemyShots.clear();}
 }
 V3 NearestTarget() const {
  V3 best{8,8,1};float distance=1e9f;
  auto scan=[&](const std::vector<Enemy>& list){for(const auto&e:list)if(e.alive){float d=std::hypot(e.p.x-player.x,e.p.y-player.y);if(d<distance){distance=d;best=e.p;}}};
  scan(drones);scan(defenses);return best;
 }
};
}
