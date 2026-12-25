#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <iostream>
#include <string>
#include <vector>
#include "gameplay.hpp"
#include "window_runtime.hpp"
#include "graphics/renderer3d.hpp"
#include "graphics/image_io.hpp"
#include "pipeline/hdr.hpp"

namespace cote {
using namespace ue::graphics;
using namespace ue::graphics::three_d;
static void Face(Mesh3D&m,V3 a,V3 b,V3 c,V3 d,V3 n){
 uint32_t k=(uint32_t)m.vertices.size();
 m.vertices.push_back({a,n,{0,0},{1,1,1}});m.vertices.push_back({b,n,{1,0},{1,1,1}});
 m.vertices.push_back({c,n,{1,1},{1,1,1}});m.vertices.push_back({d,n,{0,1},{1,1,1}});
 m.indices.insert(m.indices.end(),{k,k+1,k+2,k,k+2,k+3});
}
static Mesh3D Box(float x,float y,float z){
 Mesh3D m;float a=x/2,b=y/2,c=z/2;
 Face(m,{-a,-b,c},{a,-b,c},{a,b,c},{-a,b,c},{0,0,1});
 Face(m,{a,-b,-c},{-a,-b,-c},{-a,b,-c},{a,b,-c},{0,0,-1});
 Face(m,{a,-b,c},{a,-b,-c},{a,b,-c},{a,b,c},{1,0,0});
 Face(m,{-a,-b,-c},{-a,-b,c},{-a,b,c},{-a,b,-c},{-1,0,0});
 Face(m,{-a,b,c},{a,b,c},{a,b,-c},{-a,b,-c},{0,1,0});
 Face(m,{-a,-b,-c},{a,-b,-c},{a,-b,c},{-a,-b,c},{0,-1,0});return m;
}
static Mat4 At(V3 p){
 Mat4 m=Mat4::Identity();m.At(0,3)=p.x;m.At(1,3)=p.y;m.At(2,3)=p.z;return m;
}
static bool Draw(SoftwareRenderer3D&r,const Mesh3D&m,V3 p,V3 color,const Camera3D&c){
 Material3D a;a.baseColor=color;a.ambientColor={.22f,.22f,.25f};a.lightColor={1,.88f,.72f};
 a.lightDirection={-.35f,-.45f,.82f};a.doubleSided=true;return(bool)r.DrawMesh(m,At(p),c,a);
}
static void Bar(Framebuffer&fb,int x,int y,int w,float amount,V3 color){
 amount=std::clamp(amount,0.0f,1.0f);
 for(int yy=y;yy<y+9;++yy)for(int xx=x;xx<x+w;++xx)fb.SetPixel(xx,yy,.025f,.045f,.075f,1);
 for(int yy=y+1;yy<y+8;++yy)for(int xx=x+1;xx<x+1+(int)((w-2)*amount);++xx)fb.SetPixel(xx,yy,color.x,color.y,color.z,1);
}
static bool Render(const Game&g,const std::string&path){
 auto fb=Framebuffer::Create(960,540);if(!fb)return false;
 V3 eye{5.0f+std::clamp((g.player.x+8)*.16f,-2.0f,2.0f),-17.0f+std::clamp((g.player.y+8)*.12f,-1.5f,1.5f),27};
 V3 look{0,0,0};auto cam=Camera3D::Create(eye,look,{0,0,1},ue::core::DegToRad(48),960.0f/540.0f,.1f,100,{0,0,960,540});
 if(!cam)return false;
 const V3 palettes[5]={{.012f,.025f,.065f},{.055f,.018f,.045f},{.012f,.055f,.075f},{.045f,.025f,.085f},{.065f,.018f,.025f}};
 const V3 backdrop=palettes[std::clamp(g.mission-1,0,4)];
 fb.value().Clear(backdrop.x,backdrop.y,backdrop.z,1);SoftwareRenderer3D r(fb.value());
 const auto ground=Box(23,23,.5f),platform=Box(5.5f,5.5f,1),tower=Box(2.5f,2.5f,4.2f);
 const auto ship=Box(1.25f,.38f,.28f),wing=Box(.62f,1.05f,.12f),head=Box(.42f,.42f,.3f);
 const auto tail=Box(.32f,.72f,.16f),drone=Box(.9f,.9f,.7f),turret=Box(1.1f,1.1f,1.1f),bolt=Box(.22f,.22f,.22f);
 if(!Draw(r,ground,{0,0,-.35f},{.12f,.19f,.22f},cam.value()))return false;
 Draw(r,platform,{-4,1,.25f},{.16f,.28f,.34f},cam.value());
 Draw(r,Box(8,1.2f,.5f),{1,2,.1f},{.19f,.31f,.37f},cam.value());
 Draw(r,platform,{7,7,.25f},{.25f,.16f,.29f},cam.value());
 Draw(r,tower,{8,8,2.5f},{.35f,.13f,.28f},cam.value());
 Draw(r,Box(1.2f,1.2f,.35f),{8,8,4.8f},g.CoreVulnerable()?V3{.95f,.2f,.48f}:V3{.28f,.12f,.2f},cam.value());
 Draw(r,ship,g.player,{.12f,.72f,.56f},cam.value());
 Draw(r,wing,{g.player.x-.42f,g.player.y+.42f+g.wing,g.player.z+.08f},{.2f,.92f,.78f},cam.value());
 Draw(r,wing,{g.player.x+.42f,g.player.y-.42f-g.wing,g.player.z+.08f},{.2f,.92f,.78f},cam.value());
 Draw(r,head,{g.player.x+.34f,g.player.y+.34f,g.player.z+.12f},{.55f,1.0f,.72f},cam.value());
 Draw(r,tail,{g.player.x-.38f,g.player.y-.38f,g.player.z-.04f},{.08f,.42f,.4f},cam.value());
 for(const auto&e:g.drones)if(e.alive)Draw(r,drone,{e.p.x,e.p.y,e.p.z},{.92f,.36f,.12f},cam.value());
 for(const auto&e:g.defenses)if(e.alive)Draw(r,turret,e.p,{.75f,.22f,.34f},cam.value());
 for(const auto&s:g.shots)Draw(r,bolt,{s.p.x,s.p.y,.85f},s.charged?V3{.2f,.9f,1}:V3{.95f,.82f,.2f},cam.value());
 for(const auto&s:g.enemyShots)Draw(r,bolt,{s.p.x,s.p.y,.85f},{1,.18f,.12f},cam.value());
 for(const auto&p:g.particles) {
  V3 color{1.0f,.58f,.22f};
  if(p.kind==1)color={1.0f,.22f,.4f};
  else if(p.kind==2)color={.25f,.82f,1.0f};
  else if(p.kind==3)color={1.0f,.16f,.18f};
  else if(p.kind==4)color={1.0f,.9f,.48f};
  Draw(r,bolt,{p.p.x,p.p.y,.9f},color,cam.value());
 }
 Bar(fb.value(),24,22,190,g.playerHp/100.0f,{.12f,.88f,.62f});
 Bar(fb.value(),24,36,190,g.energy/100.0f,{.2f,.65f,1});
 Bar(fb.value(),746,22,190,g.coreHp/100.0f,g.CoreVulnerable()?V3{1,.22f,.48f}:V3{.35f,.25f,.3f});
 Image8 im;im.width=fb.value().Width();im.height=fb.value().Height();im.rgb.resize((size_t)im.width*im.height*3);
 const auto&rgba=fb.value().Color();
 for(size_t i=0,j=0;i<rgba.size();i+=4,j+=3){im.rgb[j]=ue::pipeline::ToByte(ue::pipeline::LinearToSrgb(rgba[i]));im.rgb[j+1]=ue::pipeline::ToByte(ue::pipeline::LinearToSrgb(rgba[i+1]));im.rgb[j+2]=ue::pipeline::ToByte(ue::pipeline::LinearToSrgb(rgba[i+2]));}
 auto png=EncodePng(im);return png&&WriteFile(path,png.value()).ok();
}
static bool CaptureGallery(const std::string& directory) {
 std::error_code ec;
 std::filesystem::create_directories(directory,ec);
 if(ec){std::cerr<<"cannot create screenshot directory: "<<ec.message()<<"\n";return false;}
 SDL_Surface* surface=SDL_CreateRGBSurfaceWithFormat(0,1280,720,32,SDL_PIXELFORMAT_RGBA32);
 if(!surface){std::cerr<<"screenshot surface creation failed: "<<SDL_GetError()<<"\n";return false;}
 SDL_Renderer* renderer=SDL_CreateSoftwareRenderer(surface);
 if(!renderer){std::cerr<<"screenshot renderer creation failed: "<<SDL_GetError()<<"\n";SDL_FreeSurface(surface);return false;}
 bool ok=true;
 auto save=[&](const std::string& name,const std::function<void()>& draw){
  draw(); SDL_RenderPresent(renderer);
  std::vector<Uint8> rgba((size_t)1280*720*4);
  if(SDL_RenderReadPixels(renderer,nullptr,SDL_PIXELFORMAT_RGBA32,rgba.data(),1280*4)!=0){
   std::cerr<<"screenshot readback failed for "<<name<<": "<<SDL_GetError()<<"\n";ok=false;return;
  }
  Image8 image;image.width=1280;image.height=720;image.rgb.resize((size_t)1280*720*3);
  for(size_t src=0,dst=0;src<rgba.size();src+=4,dst+=3){
   image.rgb[dst]=rgba[src];image.rgb[dst+1]=rgba[src+1];image.rgb[dst+2]=rgba[src+2];
  }
  auto png=EncodePng(image);
  const std::string path=(std::filesystem::path(directory)/(name+".png")).string();
  if(!png||!WriteFile(path,png.value()).ok()){std::cerr<<"PNG write failed: "<<path<<"\n";ok=false;return;}
  std::cout<<"screenshot="<<path<<"\n";
 };
 Game gameplay;for(int i=0;i<48;++i)gameplay.Step(.6f,.45f,i%3==0);
 Game boss;for(auto& enemy:boss.drones)enemy.alive=false;for(auto& defense:boss.defenses)defense.alive=false;
 boss.RefreshPhase();boss.bossTelegraphTicks=22;
 Game victory;victory.state=State::Won;victory.phase=MissionPhase::Complete;victory.coreHp=0;
 Game defeat;defeat.state=State::Lost;defeat.lives=0;
 Game ending;ending.BeginMission(5);ending.state=State::Won;ending.phase=MissionPhase::Complete;ending.coreHp=0;
 save("01-studio", [&]{DrawStudio(renderer,90);});
 save("02-console-transition", [&]{DrawConsoleIntro(renderer,75);});
 save("03-title", [&]{DrawTitle(renderer,45);});
 save("04-opening-cinematic", [&]{DrawCinematic(renderer,320);});
 save("05-main-menu", [&]{DrawMainMenu(renderer,90,0);});
 save("06-instructions", [&]{DrawInstructions(renderer);});
 save("07-mission-briefing", [&]{DrawBriefing(renderer,&gameplay);});
 for(int mission=1;mission<=5;++mission){
  Game scene;scene.BeginMission(mission);
  for(int tick=0;tick<48;++tick)scene.Step(.6f,.45f,tick%3==0);
  save("mission-"+std::to_string(mission),[&]{DrawFrame(renderer,scene,48);});
  for(auto& enemy:scene.drones)enemy.alive=false;
  for(auto& defense:scene.defenses)defense.alive=false;
  scene.RefreshPhase();scene.bossTelegraphTicks=22;
  save("boss-"+std::to_string(mission),[&]{DrawFrame(renderer,scene,120);});
 }
 save("08-gameplay", [&]{DrawFrame(renderer,gameplay,48);});
 save("09-boss-encounter", [&]{DrawFrame(renderer,boss,120);});
 save("10-victory", [&]{DrawFrame(renderer,ending,120);DrawOverlay(renderer,FrontEnd::Victory,&ending);});
 save("11-defeat", [&]{DrawFrame(renderer,defeat,120);DrawOverlay(renderer,FrontEnd::Defeat,&defeat);});
 save("12-credits", [&]{DrawCredits(renderer);});
 SDL_DestroyRenderer(renderer);SDL_FreeSurface(surface);
 return ok;
}
static bool Test(const char*name,bool ok){std::cout<<(ok?"PASS ":"FAIL ")<<name<<"\n";return ok;}
static void StepAcceptancePilot(Game& game,int tick) {
 float dx=std::cos(static_cast<float>(tick)*.031f);
 float dy=std::sin(static_cast<float>(tick)*.043f);
 const bool boss=game.CoreUnlocked();
 if(boss) {
  const float ox=game.player.x-8.0f,oy=game.player.y-8.0f;
  const float distance=std::max(.001f,std::hypot(ox,oy));
  if(distance>2.8f){dx=-ox/distance;dy=-oy/distance;}
  else {dx=-oy/distance;dy=ox/distance;}
 }
 float avoidX=0,avoidY=0;
 for(const auto& shot:game.enemyShots) {
  const float x=game.player.x-shot.p.x,y=game.player.y-shot.p.y;
  const float distance=std::hypot(x,y);
  if(distance>0.05f&&distance<2.4f) {
   const float weight=(2.4f-distance)/(distance*distance);
   avoidX+=x*weight;avoidY+=y*weight;
  }
 }
 dx+=avoidX*1.4f;dy+=avoidY*1.4f;
 const bool charge=boss&&(tick%55<30);
 game.Step(dx,dy,!charge,charge);
}
static bool SameReplay(const Game& a,const Game& b) {
 if(a.tick!=b.tick||a.score!=b.score||a.lives!=b.lives||a.playerHp!=b.playerHp||
    a.coreHp!=b.coreHp||a.player.x!=b.player.x||a.player.y!=b.player.y||
    a.phase!=b.phase||a.state!=b.state||a.drones.size()!=b.drones.size()||
    a.defenses.size()!=b.defenses.size())return false;
 for(size_t i=0;i<a.drones.size();++i)
  if(a.drones[i].alive!=b.drones[i].alive||a.drones[i].hp!=b.drones[i].hp||
     a.drones[i].p.x!=b.drones[i].p.x||a.drones[i].p.y!=b.drones[i].p.y)return false;
 for(size_t i=0;i<a.defenses.size();++i)
  if(a.defenses[i].alive!=b.defenses[i].alive||a.defenses[i].hp!=b.defenses[i].hp)return false;
 return true;
}
static bool AcceptancePlaythrough() {
 bool ok=true;
 FrontEnd screen=FrontEnd::Studio;int frame=0,menu=0;bool instructionsToMission=false,running=true;
 size_t audioCursor=0;Game flow;
 auto dispatch=[&](FrontendCommand command){
  return HandleFrontendCommand(command,screen,frame,menu,instructionsToMission,running,flow,0,audioCursor);
 };
 bool route=dispatch(FrontendCommand::Advance)&&screen==FrontEnd::ConsoleIntro;
 route=route&&dispatch(FrontendCommand::Confirm)&&screen==FrontEnd::Title;
 route=route&&dispatch(FrontendCommand::Confirm)&&screen==FrontEnd::Cinematic;
 route=route&&dispatch(FrontendCommand::Back)&&screen==FrontEnd::MainMenu;
 route=route&&dispatch(FrontendCommand::Confirm)&&screen==FrontEnd::Briefing;
 route=route&&dispatch(FrontendCommand::Advance)&&screen==FrontEnd::Instructions&&instructionsToMission;
 route=route&&dispatch(FrontendCommand::Confirm)&&screen==FrontEnd::Playing&&!instructionsToMission;
 route=route&&dispatch(FrontendCommand::Pause)&&screen==FrontEnd::Paused&&flow.paused;
 route=route&&dispatch(FrontendCommand::Advance)&&screen==FrontEnd::Playing&&!flow.paused;
 ok&=Test("runtime opening, menu, instructions, briefing, pause and resume route",route);

 Game victory;
 int victoryTicks=0;
 for(;victoryTicks<36000&&victory.state==State::Playing;++victoryTicks)
  StepAcceptancePilot(victory,victoryTicks);
 const bool won=victory.state==State::Won&&victory.phase==MissionPhase::Complete&&victory.bossDamageStage>=2;
 ok&=Test("normal player inputs clear defenses and defeat all boss stages",won);
 FrontEnd victoryScreen=ResolveGameplayScreen(FrontEnd::Playing,victory);
 bool victoryRestart=won&&victoryScreen==FrontEnd::Victory&&
  HandleFrontendCommand(FrontendCommand::Confirm,victoryScreen,frame,menu,instructionsToMission,running,victory,0,audioCursor)&&
  victoryScreen==FrontEnd::Briefing&&victory.mission==2&&victory.state==State::Playing&&victory.lives==3;
 ok&=Test("mission victory advances to the next campaign briefing",victoryRestart);

 Game defeat;int defeatTicks=0;
 for(;defeatTicks<12000&&defeat.state==State::Playing;++defeatTicks)defeat.Step(0,0,false);
 FrontEnd defeatScreen=ResolveGameplayScreen(FrontEnd::Playing,defeat);
 const bool lost=defeat.state==State::Lost&&defeatScreen==FrontEnd::Defeat;
 ok&=Test("ordinary hostile simulation can defeat a stationary player",lost);
 bool defeatRestart=lost&&HandleFrontendCommand(FrontendCommand::Confirm,defeatScreen,frame,menu,instructionsToMission,running,defeat,0,audioCursor)&&
  defeatScreen==FrontEnd::Playing&&defeat.state==State::Playing&&defeat.lives==3&&defeat.score==0;
 ok&=Test("defeat presentation restarts through production dispatcher",defeatRestart);

 Game replayA,replayB;
 for(int i=0;i<1800&&replayA.state==State::Playing;++i) {
  const float x=std::sin(static_cast<float>(i)*.037f),y=std::cos(static_cast<float>(i)*.029f);
  replayA.Step(x,y,(i%3)==0);replayB.Step(x,y,(i%3)==0);
 }
 ok&=Test("full simulation replay is deterministic for identical player inputs",SameReplay(replayA,replayB));
 int campaignMission=1;bool campaignComplete=true;int campaignTicks=0;
 Game campaign;
 for(;campaignMission<=5;++campaignMission){
  if(campaignMission>1)campaign.AdvanceMission();
  int elapsed=0;
  for(;elapsed<48000&&campaign.state==State::Playing;++elapsed)
   StepAcceptancePilot(campaign,elapsed+campaignMission*97);
  campaignTicks+=elapsed;
  if(campaign.state!=State::Won||campaign.mission!=campaignMission){campaignComplete=false;break;}
 }
 ok&=Test("production-input acceptance completes all five campaign bosses",campaignComplete&&campaignMission==6);
 std::cout<<"acceptance_ticks victory="<<victoryTicks<<" defeat="<<defeatTicks
          <<" replay="<<replayA.tick<<" campaign="<<campaignTicks<<"\n";
 return ok;
}
static bool SelfTest(){
 bool ok=true;
 const int directions[8][2]={{1,0},{-1,0},{0,1},{0,-1},{1,1},{1,-1},{-1,1},{-1,-1}};
 bool allDirections=true;
 for(const auto&d:directions){Game m;for(int i=0;i<20;++i)m.Step((float)d[0],(float)d[1],false);allDirections&=((d[0]==0)||((m.player.x+8)*d[0]>0))&&((d[1]==0)||((m.player.y+8)*d[1]>0));}
 Game cardinal,diagonal;for(int i=0;i<20;++i){cardinal.Step(1,0,false);diagonal.Step(1,1,false);}
 allDirections&=std::abs(Game::Length(cardinal.velocity.x,cardinal.velocity.y)-Game::Length(diagonal.velocity.x,diagonal.velocity.y))<.001f;
 ok&=Test("eight-direction movement and diagonal normalization",allDirections);
 Game accel;accel.Step(1,0,false);float first=accel.velocity.x;accel.Step(1,0,false);float second=accel.velocity.x;for(int i=0;i<40;++i)accel.Step(0,0,false);
 ok&=Test("acceleration and deceleration",second>first&&accel.velocity.x<second);
 Game bounds;for(int i=0;i<1000;++i)bounds.Step(-1,-1,false);
 ok&=Test("world boundary enforcement",bounds.player.x>=-10&&bounds.player.y>=-10);
 Game fire;for(int i=0;i<16;++i)fire.Step(0,0,true);
 ok&=Test("primary weapon cooldown and firing",fire.shots.size()>=1);
 Game charge;for(int i=0;i<30;++i)charge.Step(0,0,false,true);charge.Step(0,0,false,false);
 ok&=Test("charged energy attack",std::any_of(charge.shots.begin(),charge.shots.end(),[](const Shot&s){return s.charged;}));
 Game patrol;V3 before=patrol.drones[0].p;for(int i=0;i<60;++i)patrol.Step(0,0,false);
 ok&=Test("patrol behavior",std::hypot(patrol.drones[0].p.x-before.x,patrol.drones[0].p.y-before.y)>.01f);
 Game pursuit;V3 pursueBefore=pursuit.drones[1].p;for(int i=0;i<60;++i)pursuit.Step(0,0,false);
 ok&=Test("pursuit behavior",std::hypot(pursuit.drones[1].p.x-pursueBefore.x,pursuit.drones[1].p.y-pursueBefore.y)>.01f);
 Game interceptor;V3 interceptorBefore=interceptor.drones[2].p;for(int i=0;i<60;++i)interceptor.Step(0,0,false);
 ok&=Test("interceptor behavior",std::hypot(interceptor.drones[2].p.x-interceptorBefore.x,interceptor.drones[2].p.y-interceptorBefore.y)>.01f);
 Game elite;V3 eliteBefore=elite.drones[3].p;for(int i=0;i<60;++i)elite.Step(0,0,false);
 ok&=Test("elite behavior",std::hypot(elite.drones[3].p.x-eliteBefore.x,elite.drones[3].p.y-eliteBefore.y)>.01f);
 Game gate;gate.shots.push_back({{8,8,.7f},{0,0,0},1,20,false,true});gate.Step(0,0,false);
 ok&=Test("fortress core vulnerability gating",!gate.CoreVulnerable()&&gate.coreHp==100);
 Game target;target.shots.push_back({target.drones[0].p,{0,0,0},1,5,false,false});target.Step(0,0,false);
 ok&=Test("projectile collision and enemy destruction",!target.drones[0].alive);
 Game turretTest;turretTest.shots.push_back({turretTest.defenses[0].p,{0,0,0},1,6,false,true});turretTest.Step(0,0,false);
 ok&=Test("defensive installation destruction",!turretTest.defenses[0].alive);
 Game phaseTest;for(auto&e:phaseTest.drones)e.alive=false;phaseTest.RefreshPhase();
 bool defensePhase=phaseTest.phase==MissionPhase::Defenses;
 for(auto&e:phaseTest.defenses)e.alive=false;
 phaseTest.RefreshPhase();
 ok&=Test("mission progression advances through defenses to core",defensePhase&&phaseTest.phase==MissionPhase::Core);
 Game missionOne,missionTwo,missionThree,missionFour,missionFive;
 missionTwo.BeginMission(2);missionThree.BeginMission(3);missionFour.BeginMission(4);missionFive.BeginMission(5);
 ok&=Test("five missions have distinct enemy and defense compositions",
   missionOne.mission==1&&missionTwo.drones.size()==5&&missionTwo.defenses.size()==3&&
   missionThree.drones.size()==6&&missionThree.defenses.size()==4&&
   missionFour.drones.size()==7&&missionFour.defenses.size()==4&&
   missionFive.drones.size()==8&&missionFive.defenses.size()==5);
 ok&=Test("campaign difficulty scales enemy and final-core durability",
   missionFive.drones.front().hp>missionTwo.drones.front().hp&&missionFive.coreHp>missionTwo.coreHp);
 ok&=Test("five boss identities and attack profiles are distinct",
   std::string(BossName(1))!=BossName(2)&&std::string(BossName(2))!=BossName(3)&&
   std::string(BossName(3))!=BossName(4)&&std::string(BossName(4))!=BossName(5)&&
   missionTwo.bossAttackPattern==1&&missionFive.bossAttackPattern==4);
 Game transition;transition.score=1234;transition.AdvanceMission();
 ok&=Test("campaign transition preserves score and resets mission simulation",
   transition.mission==2&&transition.score==1234&&transition.tick==0&&transition.state==State::Playing);
 Game saved;saved.BeginMission(4,true);saved.score=9876;saved.lives=2;saved.playerHp=67.5f;saved.energy=42.0f;
 const std::string savePath="cote-campaign-selftest.sav";
 const bool saveWritten=saved.SaveProgress(savePath);
 Game loaded;const bool saveLoaded=loaded.LoadProgress(savePath);
 std::error_code saveError;std::filesystem::remove(savePath,saveError);
 ok&=Test("campaign save and resume restores mission, score and pilot resources",
   saveWritten&&saveLoaded&&loaded.mission==4&&loaded.score==9876&&loaded.lives==2&&
   loaded.playerHp==67.5f&&loaded.energy==42.0f);
 ok&=Test("campaign save records reject malformed versions",
   [&](){std::ofstream bad(savePath);bad<<"COTE_SAVE 99\\n";bad.close();Game invalid;bool rejected=!invalid.LoadProgress(savePath);std::error_code ec;std::filesystem::remove(savePath,ec);return rejected;}());
 auto rejectsSave=[&](const std::string& payload){
  {std::ofstream bad(savePath,std::ios::binary|std::ios::trunc);bad<<payload;}
  Game invalid;invalid.score=321;const bool rejected=!invalid.LoadProgress(savePath)&&invalid.score==321;
  std::error_code ec;std::filesystem::remove(savePath,ec);return rejected;
 };
 ok&=Test("campaign save rejects truncated payloads",rejectsSave("COTE_SAVE 1\\n4 9876 2 67.5"));
 ok&=Test("campaign save rejects trailing untrusted data",rejectsSave("COTE_SAVE 1\\n4 9876 2 67.5 42\\nEXTRA"));
 ok&=Test("campaign save rejects non-finite pilot values",rejectsSave("COTE_SAVE 1\\n4 9876 2 nan 42\\n"));
 Game unlock;for(auto&e:unlock.drones)e.alive=false;for(auto&e:unlock.defenses)e.alive=false;unlock.RefreshPhase();
 unlock.shots.push_back({{8,8,.7f},{0,0,0},1,40,false,true});unlock.Step(0,0,false);
 ok&=Test("core unlock and core damage",unlock.CoreVulnerable()&&unlock.coreHp<100);
 Game bossTelegraph;for(auto&e:bossTelegraph.drones)e.alive=false;for(auto&e:bossTelegraph.defenses)e.alive=false;bossTelegraph.RefreshPhase();
 for(int i=0;i<76;++i)bossTelegraph.Step(0,0,false);
 ok&=Test("boss attack has a readable telegraph window",bossTelegraph.bossTelegraphTicks>0);
 Game bossAttack;for(auto&e:bossAttack.drones)e.alive=false;for(auto&e:bossAttack.defenses)e.alive=false;bossAttack.RefreshPhase();
 for(int i=0;i<130;++i)bossAttack.Step(0,0,false);
 ok&=Test("boss executes a multi-projectile attack pattern",bossAttack.enemyShots.size()>=5);
 Game bossWindow;for(auto&e:bossWindow.drones)e.alive=false;for(auto&e:bossWindow.defenses)e.alive=false;bossWindow.RefreshPhase();
 for(int i=0;i<121;++i)bossWindow.Step(0,0,false);
 ok&=Test("boss vulnerability window closes between attacks",!bossWindow.CoreVulnerable());
 bossWindow.shots.push_back({{8,8,.7f},{0,0,0},1,20,false,true});bossWindow.Step(0,0,false);
 ok&=Test("shielded boss rejects damage outside vulnerability windows",bossWindow.coreHp==100);
 Game bossStage;for(auto&e:bossStage.drones)e.alive=false;for(auto&e:bossStage.defenses)e.alive=false;bossStage.RefreshPhase();bossStage.coreHp=72;
 bossStage.shots.push_back({{8,8,.7f},{0,0,0},1,1,false,true});bossStage.Step(0,0,false);
 ok&=Test("boss damage advances a visible damage stage",bossStage.bossDamageStage==1);
 Game victory;for(auto&e:victory.drones)e.alive=false;for(auto&e:victory.defenses)e.alive=false;victory.coreHp=12;victory.RefreshPhase();
 victory.shots.push_back({{8,8,.7f},{0,0,0},1,4,false,true});victory.Step(0,0,false);
 ok&=Test("fortress core destruction reaches victory",victory.state==State::Won&&victory.phase==MissionPhase::Complete);
 Game damage;damage.DamagePlayer(25);
 ok&=Test("player damage and invulnerability",damage.playerHp==75&&damage.invulnerable>0);
 damage.DamagePlayer(25);
 ok&=Test("invulnerability rejects repeated damage",damage.playerHp==75);
 Game hostile;hostile.enemyShots.push_back({hostile.player,{0,0,0},1,25,true,false});hostile.Step(0,0,false);
 ok&=Test("enemy projectile collision damages player",hostile.playerHp==75&&hostile.invulnerable>0);
 ok&=Test("deterministic damage particle burst",damage.particles.size()==12&&damage.particles.front().life>0);
 Game audioTest;audioTest.Step(0,0,true);
 ok&=Test("deterministic audio event backend",!audioTest.audio.events.empty()&&audioTest.audio.events.front().cue==AudioCue::PlayerFire);
 Game respawn;respawn.playerHp=1;respawn.DamagePlayer(5);
 ok&=Test("lives and respawn",respawn.lives==2&&respawn.playerHp==100&&respawn.invulnerable>0);
 Game defeat;defeat.lives=1;defeat.playerHp=1;defeat.DamagePlayer(5);
 ok&=Test("player defeat",defeat.state==State::Lost);
 Game replayA,replayB;for(int i=0;i<240;++i){float x=(i%3)-1,y=(i%5)-2;replayA.Step(x,y,i%4==0);replayB.Step(x,y,i%4==0);}
 ok&=Test("deterministic replay",replayA.tick==replayB.tick&&replayA.score==replayB.score&&replayA.player.x==replayB.player.x&&replayA.coreHp==replayB.coreHp);
 Game pause;pause.paused=true;pause.Step(1,0,false);
 ok&=Test("pause freezes simulation",pause.tick==0&&pause.player.x==-8);pause.paused=false;pause.Step(1,0,false);
 ok&=Test("resume advances simulation",pause.tick==1&&pause.player.x>-8);
 ok&=Test("studio intro transition is deterministic",AdvancePresentation(FrontEnd::Studio,179)==FrontEnd::Studio&&AdvancePresentation(FrontEnd::Studio,180)==FrontEnd::ConsoleIntro);
 ok&=Test("console intro completes into title",AdvancePresentation(FrontEnd::ConsoleIntro,149)==FrontEnd::ConsoleIntro&&AdvancePresentation(FrontEnd::ConsoleIntro,150)==FrontEnd::Title);
 ok&=Test("opening cinematic completes into main menu",AdvancePresentation(FrontEnd::Cinematic,599)==FrontEnd::Cinematic&&AdvancePresentation(FrontEnd::Cinematic,600)==FrontEnd::MainMenu);
 ok&=Test("cinematic skip returns to main menu",SkipCinematic()==FrontEnd::MainMenu);
 ok&=Test("menu navigation wraps in both directions",MoveMenuSelection(0,-1)==4&&MoveMenuSelection(4,1)==0&&MoveMenuSelection(1,1)==2);
 ok&=Test("keyboard and controller share canonical navigation mapping",
   MapKeyboardCommand(SDLK_UP)==FrontendCommand::Up&&MapControllerCommand(SDL_CONTROLLER_BUTTON_DPAD_UP)==FrontendCommand::Up&&
   MapKeyboardCommand(SDLK_DOWN)==FrontendCommand::Down&&MapControllerCommand(SDL_CONTROLLER_BUTTON_DPAD_DOWN)==FrontendCommand::Down);
 ok&=Test("save and resume keyboard shortcuts map to campaign commands",
   MapKeyboardCommand(SDLK_F5)==FrontendCommand::Save&&MapKeyboardCommand(SDLK_F9)==FrontendCommand::Load);
 ok&=Test("keyboard confirm and controller A share canonical mapping",
   MapKeyboardCommand(SDLK_RETURN)==FrontendCommand::Confirm&&MapControllerCommand(SDL_CONTROLLER_BUTTON_A)==FrontendCommand::Confirm);
 ok&=Test("controller Start and keyboard confirm map to supported advance actions",
   MapControllerCommand(SDL_CONTROLLER_BUTTON_START)==FrontendCommand::Advance&&MapKeyboardCommand(SDLK_RETURN)==FrontendCommand::Confirm);
 FrontEnd routedScreen=FrontEnd::Studio;int routedFrame=77,routedMenu=0;bool routedInstructions=false,routedRunning=true;size_t routedAudio=0;Game routedGame;
 bool routed=HandleFrontendCommand(MapControllerCommand(SDL_CONTROLLER_BUTTON_START),routedScreen,routedFrame,routedMenu,routedInstructions,routedRunning,routedGame,0,routedAudio);
 ok&=Test("runtime dispatcher advances studio using controller Start",routed&&routedScreen==FrontEnd::ConsoleIntro&&routedFrame==0);
 routed=HandleFrontendCommand(MapKeyboardCommand(SDLK_RETURN),routedScreen,routedFrame,routedMenu,routedInstructions,routedRunning,routedGame,0,routedAudio);
 ok&=Test("runtime dispatcher advances console intro using keyboard Enter",routed&&routedScreen==FrontEnd::Title);
 routed=HandleFrontendCommand(FrontendCommand::Confirm,routedScreen,routedFrame,routedMenu,routedInstructions,routedRunning,routedGame,0,routedAudio);
 ok&=Test("runtime dispatcher enters cinematic from title",routed&&routedScreen==FrontEnd::Cinematic);
 routed=HandleFrontendCommand(MapControllerCommand(SDL_CONTROLLER_BUTTON_B),routedScreen,routedFrame,routedMenu,routedInstructions,routedRunning,routedGame,0,routedAudio);
 ok&=Test("runtime dispatcher skips cinematic with controller B",routed&&routedScreen==FrontEnd::MainMenu);
 routedMenu=0;routed=HandleFrontendCommand(FrontendCommand::Down,routedScreen,routedFrame,routedMenu,routedInstructions,routedRunning,routedGame,0,routedAudio);
 ok&=Test("runtime dispatcher navigates menu selection",routed&&routedMenu==1);
 routed=HandleFrontendCommand(FrontendCommand::Confirm,routedScreen,routedFrame,routedMenu,routedInstructions,routedRunning,routedGame,0,routedAudio);
 ok&=Test("runtime dispatcher opens instructions from menu",routed&&routedScreen==FrontEnd::Instructions);
 routed=HandleFrontendCommand(FrontendCommand::Back,routedScreen,routedFrame,routedMenu,routedInstructions,routedRunning,routedGame,0,routedAudio);
 ok&=Test("runtime dispatcher backs out of instructions",routed&&routedScreen==FrontEnd::MainMenu);
 routedMenu=0;HandleFrontendCommand(FrontendCommand::Confirm,routedScreen,routedFrame,routedMenu,routedInstructions,routedRunning,routedGame,0,routedAudio);
 routed=HandleFrontendCommand(FrontendCommand::Advance,routedScreen,routedFrame,routedMenu,routedInstructions,routedRunning,routedGame,0,routedAudio);
 ok&=Test("runtime dispatcher enforces briefing then instructions before mission",routed&&routedScreen==FrontEnd::Instructions&&routedInstructions);
 routed=HandleFrontendCommand(FrontendCommand::Confirm,routedScreen,routedFrame,routedMenu,routedInstructions,routedRunning,routedGame,0,routedAudio);
 ok&=Test("runtime dispatcher starts mission from required instructions step",routed&&routedScreen==FrontEnd::Playing&&!routedInstructions&&!routedGame.paused);
 routed=HandleFrontendCommand(FrontendCommand::Advance,routedScreen,routedFrame,routedMenu,routedInstructions,routedRunning,routedGame,0,routedAudio);
 ok&=Test("runtime dispatcher pauses and resumes through the same Start action",routed&&routedScreen==FrontEnd::Paused&&routedGame.paused);
 routed=HandleFrontendCommand(FrontendCommand::Advance,routedScreen,routedFrame,routedMenu,routedInstructions,routedRunning,routedGame,0,routedAudio);
 ok&=Test("runtime dispatcher resumes gameplay",routed&&routedScreen==FrontEnd::Playing&&!routedGame.paused);
 const auto cinematicMusic=BuildOriginalMusicSamples(FrontEnd::Cinematic,0,22050);
 const auto menuMusic=BuildOriginalMusicSamples(FrontEnd::MainMenu,0,22050);
 const auto gameplayMusic=BuildOriginalMusicSamples(FrontEnd::Playing,0,22050);
 const bool audibleSamples=std::any_of(gameplayMusic.begin(),gameplayMusic.end(),[](Sint16 v){return v!=0;});
 ok&=Test("original background score generates deterministic non-silent PCM",cinematicMusic.size()==22050&&menuMusic.size()==22050&&gameplayMusic.size()==22050&&audibleSamples&&gameplayMusic==BuildOriginalMusicSamples(FrontEnd::Playing,0,22050));
 ok&=Test("cinematic, menu and gameplay use distinct original score arrangements",cinematicMusic!=menuMusic&&menuMusic!=gameplayMusic&&UsesBackgroundMusic(FrontEnd::Cinematic)&&UsesBackgroundMusic(FrontEnd::MainMenu)&&UsesBackgroundMusic(FrontEnd::Playing));
 ok&=Test("studio and console identification remain cue-only screens",!UsesBackgroundMusic(FrontEnd::Studio)&&!UsesBackgroundMusic(FrontEnd::ConsoleIntro));
 Game restart;restart.score=100;restart.Restart();
 ok&=Test("restart resets mission state",restart.score==0&&restart.lives==3&&restart.coreHp==100);
 return ok;
}
}
int main(int argc,char**argv){using namespace cote;
 if(argc>1&&std::string(argv[1])=="--version"){
  std::cout<<"COTE "<<COTE_VERSION<<" ("<<COTE_BUILD_REVISION<<")\n";
  return 0;
 }
 if(argc>1&&std::string(argv[1])=="--self-test")return SelfTest()?0:1;
 if(argc>1&&std::string(argv[1])=="--acceptance-playthrough")return AcceptancePlaythrough()?0:1;
 if(argc>1&&std::string(argv[1])=="--screenshot-gallery"){std::string p=argc>2?argv[2]:"cote-screenshots";return CaptureGallery(p)?0:1;}
 if(argc>1&&std::string(argv[1])=="--screenshot"){Game g;for(int i=0;i<48;++i)g.Step(.6f,.45f,i%3==0);std::string p=argc>2?argv[2]:"cote-mission-1-1.png";if(!Render(g,p)){std::cerr<<"screenshot render failed\n";return 2;}std::cout<<"screenshot="<<p<<" tick="<<g.tick<<" core_hp="<<g.coreHp<<"\n";return 0;}
 if(argc>1&&std::string(argv[1])=="--smoke-test"){Game smoke;return smoke.state==State::Playing&&smoke.lives==3?0:1;}
 Game g;
 return RunWindow(g);
}
