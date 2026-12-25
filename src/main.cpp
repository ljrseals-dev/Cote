#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
#include "graphics/renderer3d.hpp"
#include "graphics/image_io.hpp"
#include "pipeline/hdr.hpp"
namespace cote {
using namespace ue; using namespace ue::graphics; using namespace ue::graphics::three_d;
using V3=ue::core::Vec3;
struct Shot{V3 p,v;float life=4;};
struct Drone{V3 p;float hp=2;bool alive=true;};
enum class State{Playing,Won,Lost};
struct Game{
 V3 player{-8,-8,0.65f};float playerHp=100,coreHp=100;int lives=3,score=0,tick=0;State state=State::Playing;
 std::vector<Shot> shots;std::vector<Drone>drones{{{-2,-1,.55f}},{{1,-3,.55f}},{{-4,2,.55f}}};
 void Restart(){*this=Game{};}
 void Step(float dx,float dy,bool fire){
  if(state!=State::Playing) return;
  ++tick;
  float n=std::sqrt(dx*dx+dy*dy);
  if(n>1e-5f){dx/=std::max(1.0f,n);dy/=std::max(1.0f,n);}
  player.x=std::clamp(player.x+dx*.18f,-10.0f,10.0f);player.y=std::clamp(player.y+dy*.18f,-10.0f,10.0f);
  if(fire&&tick%8==0){V3 d{8-player.x,8-player.y,0};float l=std::hypot(d.x,d.y);if(l>.01f){d.x/=l;d.y/=l;}shots.push_back({player,d*.48f,4});}
  for(auto&s:shots){s.p.x+=s.v.x;s.p.y+=s.v.y;s.life-=.04f;}
  for(auto&s:shots){if(s.life<=0)continue;if(std::hypot(s.p.x-8,s.p.y-8)<.8f){coreHp=std::max(0.0f,coreHp-12.5f);s.life=0;score+=100;continue;}
   for(auto&d:drones)if(d.alive&&std::hypot(s.p.x-d.p.x,s.p.y-d.p.y)<.65f){d.hp-=1;s.life=0;if(d.hp<=0){d.alive=false;score+=250;}break;}}
  shots.erase(std::remove_if(shots.begin(),shots.end(),[](const Shot&s){return s.life<=0;}),shots.end());
  for(auto&d:drones)if(d.alive){V3 v{player.x-d.p.x,player.y-d.p.y,0};float l=std::hypot(v.x,v.y);if(l>.7f){d.p.x+=v.x/l*.018f;d.p.y+=v.y/l*.018f;}if(l<.8f&&tick%30==0)playerHp-=12.5f;}
  if(playerHp<=0){--lives;if(lives<=0)state=State::Lost;else playerHp=100;}
  if(coreHp<=0)state=State::Won;
 }
};
static void Face(Mesh3D&m,V3 a,V3 b,V3 c,V3 d,V3 n){uint32_t k=(uint32_t)m.vertices.size();m.vertices.push_back({a,n,{0,0},{1,1,1}});m.vertices.push_back({b,n,{1,0},{1,1,1}});m.vertices.push_back({c,n,{1,1},{1,1,1}});m.vertices.push_back({d,n,{0,1},{1,1,1}});m.indices.insert(m.indices.end(),{k,k+1,k+2,k,k+2,k+3});}
static Mesh3D Box(float x,float y,float z){Mesh3D m;float a=x/2,b=y/2,c=z/2;
 Face(m,{-a,-b,c},{a,-b,c},{a,b,c},{-a,b,c},{0,0,1});Face(m,{a,-b,-c},{-a,-b,-c},{-a,b,-c},{a,b,-c},{0,0,-1});
 Face(m,{a,-b,c},{a,-b,-c},{a,b,-c},{a,b,c},{1,0,0});Face(m,{-a,-b,-c},{-a,-b,c},{-a,b,c},{-a,b,-c},{-1,0,0});
 Face(m,{-a,b,c},{a,b,c},{a,b,-c},{-a,b,-c},{0,1,0});Face(m,{-a,-b,-c},{a,-b,-c},{a,-b,c},{-a,-b,c},{0,-1,0});return m;}
static Mat4 At(V3 p){Mat4 m=Mat4::Identity();m.At(0,3)=p.x;m.At(1,3)=p.y;m.At(2,3)=p.z;return m;}
static bool Draw(SoftwareRenderer3D&r,const Mesh3D&m,V3 p,V3 color,const Camera3D&c){Material3D a;a.baseColor=color;a.ambientColor={.22f,.22f,.25f};a.lightColor={1,.88f,.72f};a.lightDirection={-.35f,-.45f,.82f};a.doubleSided=true;return(bool)r.DrawMesh(m,At(p),c,a);}
static bool Render(const Game&g,const std::string&path){
 auto fb=Framebuffer::Create(960,540);if(!fb)return false;auto cam=Camera3D::Create({5,-17,27},{0,0,0},{0,0,1},ue::core::DegToRad(48),960.0f/540.0f,.1f,100,{0,0,960,540});if(!cam)return false;
 fb.value().Clear(.012f,.025f,.065f,1);SoftwareRenderer3D r(fb.value());const auto ground=Box(23,23,.5f),platform=Box(5.5f,5.5f,1),tower=Box(2.5f,2.5f,4.2f),ship=Box(1.25f,.38f,.28f),wing=Box(.62f,1.05f,.12f),head=Box(.42f,.42f,.3f),tail=Box(.32f,.72f,.16f),drone=Box(.9f,.9f,.7f),bolt=Box(.22f,.22f,.22f);
 if(!Draw(r,ground,{0,0,-.35f},{.12f,.19f,.22f},cam.value()))return false;
 Draw(r,platform,{-4,1,.25f},{.16f,.28f,.34f},cam.value());Draw(r,Box(8,1.2f,.5f),{1,2,.1f},{.19f,.31f,.37f},cam.value());Draw(r,platform,{7,7,.25f},{.25f,.16f,.29f},cam.value());
 Draw(r,tower,{8,8,2.5f},{.35f,.13f,.28f},cam.value());Draw(r,Box(1.2f,1.2f,.35f),{8,8,4.8f},g.coreHp>0?V3{.95f,.2f,.48f}:V3{.15f,.8f,.35f},cam.value());
 Draw(r,ship,g.player,{.12f,.72f,.56f},cam.value());
 Draw(r,wing,{g.player.x-.42f,g.player.y+.42f,g.player.z+.08f},{.2f,.92f,.78f},cam.value());
 Draw(r,wing,{g.player.x+.42f,g.player.y-.42f,g.player.z+.08f},{.2f,.92f,.78f},cam.value());
 Draw(r,head,{g.player.x+.34f,g.player.y+.34f,g.player.z+.12f},{.55f,1.0f,.72f},cam.value());
 Draw(r,tail,{g.player.x-.38f,g.player.y-.38f,g.player.z-.04f},{.08f,.42f,.4f},cam.value());
 for(const auto&d:g.drones)if(d.alive)Draw(r,drone,{d.p.x,d.p.y,.7f},{.92f,.36f,.12f},cam.value());for(const auto&s:g.shots)Draw(r,bolt,{s.p.x,s.p.y,.85f},{.95f,.82f,.2f},cam.value());
 Image8 im;im.width=fb.value().Width();im.height=fb.value().Height();im.rgb.resize((size_t)im.width*im.height*3);const auto&rgba=fb.value().Color();
 for(size_t i=0,j=0;i<rgba.size();i+=4,j+=3){im.rgb[j]=ue::pipeline::ToByte(ue::pipeline::LinearToSrgb(rgba[i]));im.rgb[j+1]=ue::pipeline::ToByte(ue::pipeline::LinearToSrgb(rgba[i+1]));im.rgb[j+2]=ue::pipeline::ToByte(ue::pipeline::LinearToSrgb(rgba[i+2]));}
 auto png=EncodePng(im);return png&&WriteFile(path,png.value()).ok();
}
static bool SelfTest(){
 Game a,b;for(int i=0;i<80;++i){a.Step(1,1,i%2==0);b.Step(1,1,i%2==0);}if(a.player.x<=-8||a.player.y<=-8||a.player.x>10||a.player.y>10||a.score!=b.score||a.coreHp!=b.coreHp)return false;
 Game bounds;for(int i=0;i<500;++i)bounds.Step(-1,-1,false);if(bounds.player.x < -10||bounds.player.y < -10)return false;
 Game fire;fire.player={5,5,.65f};for(int i=0;i<400&&fire.state==State::Playing;++i)fire.Step(0,0,true);if(fire.coreHp>=100||fire.score<=0)return false;
 Game defeat;defeat.playerHp=1;defeat.drones[0].p=defeat.player;for(int i=0;i<200&&defeat.state==State::Playing;++i)defeat.Step(0,0,false);if(defeat.lives>=3)return false;defeat.Restart();if(defeat.lives!=3||defeat.coreHp!=100||defeat.state!=State::Playing)return false;
 Game win;win.player={7.8f,7.8f,.65f};for(int i=0;i<1000&&win.state==State::Playing;++i)win.Step(0,0,true);return win.state==State::Won;
}
}
int main(int argc,char**argv){using namespace cote;
 if(argc>1&&std::string(argv[1])=="--self-test"){if(!SelfTest()){std::cerr<<"Cote gameplay acceptance FAILED\n";return 1;}std::cout<<"Cote gameplay acceptance PASS\n";return 0;}
 if(argc>1&&std::string(argv[1])=="--screenshot"){Game g;for(int i=0;i<48;++i)g.Step(.6f,.45f,i%3==0);std::string p=argc>2?argv[2]:"cote-mission-1-1.png";if(!Render(g,p)){std::cerr<<"screenshot render failed\n";return 2;}std::cout<<"screenshot="<<p<<" tick="<<g.tick<<" core_hp="<<g.coreHp<<"\n";return 0;}
 Game g;std::cout<<"COTE // MISSION 1-1: THE ALIEN FORTRESS\nW/A/S/D move, F fire, P pause, R restart, Q quit.\n";bool pause=false;char c;
 while(std::cin>>c&&c!='q'&&c!='Q'){if(c=='p'||c=='P'){pause=!pause;continue;}if(c=='r'||c=='R'){g.Restart();pause=false;continue;}if(!pause){float x=0,y=0;if(c=='a'||c=='A')x=-1;if(c=='d'||c=='D')x=1;if(c=='w'||c=='W')y=1;if(c=='s'||c=='S')y=-1;g.Step(x,y,c=='f'||c=='F');}
 std::cout<<"tick "<<g.tick<<" score "<<g.score<<" shields "<<g.playerHp<<" lives "<<g.lives<<" fortress "<<g.coreHp<<"%\n";if(g.state!=State::Playing)std::cout<<(g.state==State::Won?"FORTRESS DESTROYED — VICTORY\n":"SHIP LOST — GAME OVER\n");}
 return 0;
}
