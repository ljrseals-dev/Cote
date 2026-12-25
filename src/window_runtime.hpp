#pragma once
#include <SDL.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cctype>
#include <string>
#include <vector>
#include "gameplay.hpp"

namespace cote {
enum class FrontEnd { Studio, ConsoleIntro, Title, MainMenu, Cinematic, Instructions, Briefing, Playing, Paused, Victory, Defeat, Credits };
inline FrontEnd AdvancePresentation(FrontEnd state,int frame) {
  if(state==FrontEnd::Studio&&frame>=180)return FrontEnd::ConsoleIntro;
  if(state==FrontEnd::ConsoleIntro&&frame>=150)return FrontEnd::Title;
  if(state==FrontEnd::Cinematic&&frame>=600)return FrontEnd::MainMenu;
  return state;
}
inline FrontEnd SkipCinematic(){return FrontEnd::MainMenu;}
inline int MoveMenuSelection(int selected,int delta){return (selected+delta+5)%5;}
inline void PlayPresentationTone(SDL_AudioDeviceID device,int frequency,int milliseconds);
enum class FrontendCommand { None, Up, Down, Confirm, Back, Skip, Advance, Pause, Restart, ReturnTitle, Save, Load };
inline FrontendCommand MapKeyboardCommand(SDL_Keycode key) {
  switch(key) {
    case SDLK_UP: case SDLK_w: return FrontendCommand::Up;
    case SDLK_DOWN: case SDLK_s: return FrontendCommand::Down;
    case SDLK_RETURN: case SDLK_KP_ENTER: return FrontendCommand::Confirm;
    case SDLK_ESCAPE: return FrontendCommand::Back;
    case SDLK_SPACE: return FrontendCommand::Skip;
    case SDLK_p: return FrontendCommand::Pause;
    case SDLK_r: return FrontendCommand::Restart;
    case SDLK_q: return FrontendCommand::ReturnTitle;
    case SDLK_F5: return FrontendCommand::Save;
    case SDLK_F9: return FrontendCommand::Load;
    default: return FrontendCommand::None;
  }
}
inline FrontendCommand MapControllerCommand(Uint8 button) {
  switch(button) {
    case SDL_CONTROLLER_BUTTON_DPAD_UP: return FrontendCommand::Up;
    case SDL_CONTROLLER_BUTTON_DPAD_DOWN: return FrontendCommand::Down;
    case SDL_CONTROLLER_BUTTON_A: return FrontendCommand::Confirm;
    case SDL_CONTROLLER_BUTTON_B: return FrontendCommand::Back;
    case SDL_CONTROLLER_BUTTON_START: return FrontendCommand::Advance;
    default: return FrontendCommand::None;
  }
}
inline bool HandleFrontendCommand(FrontendCommand command,FrontEnd& screen,int& frame,
    int& menuIndex,bool& instructionsToMission,bool& running,Game& game,
    SDL_AudioDeviceID audioDevice,size_t& audioCursor) {
  auto startMission=[&](){game.RestartCurrentMission();game.paused=false;audioCursor=0;screen=FrontEnd::Playing;frame=0;};
  switch(screen) {
    case FrontEnd::Studio:
      if(command==FrontendCommand::Advance||command==FrontendCommand::Confirm||command==FrontendCommand::Back){screen=FrontEnd::ConsoleIntro;frame=0;return true;}
      break;
    case FrontEnd::ConsoleIntro:
      if(command==FrontendCommand::Advance||command==FrontendCommand::Confirm||command==FrontendCommand::Back){screen=FrontEnd::Title;frame=0;return true;}
      break;
    case FrontEnd::Title:
      if(command==FrontendCommand::Advance||command==FrontendCommand::Confirm){screen=FrontEnd::Cinematic;frame=0;return true;}
      if(command==FrontendCommand::Back){running=false;return true;}
      break;
    case FrontEnd::MainMenu:
      if(command==FrontendCommand::Up){menuIndex=MoveMenuSelection(menuIndex,-1);PlayPresentationTone(audioDevice,560,85);return true;}
      if(command==FrontendCommand::Down){menuIndex=MoveMenuSelection(menuIndex,1);PlayPresentationTone(audioDevice,590,85);return true;}
      if(command==FrontendCommand::Back){screen=FrontEnd::Title;return true;}
      if(command==FrontendCommand::Confirm||command==FrontendCommand::Advance) {
        if(menuIndex==0){game.Restart();screen=FrontEnd::Briefing;}
        else if(menuIndex==1)screen=FrontEnd::Instructions;
        else if(menuIndex==2){screen=FrontEnd::Cinematic;frame=0;}
        else if(menuIndex==3)screen=FrontEnd::Title;
        else screen=FrontEnd::Credits;
        return true;
      }
      break;
    case FrontEnd::Cinematic:
      if(command==FrontendCommand::Back||command==FrontendCommand::Skip||command==FrontendCommand::Advance||command==FrontendCommand::Confirm){screen=SkipCinematic();frame=0;return true;}
      break;
    case FrontEnd::Instructions:
      if(command==FrontendCommand::Back){screen=instructionsToMission?FrontEnd::Briefing:FrontEnd::MainMenu;return true;}
      if(command==FrontendCommand::Confirm||command==FrontendCommand::Advance){
        if(instructionsToMission){instructionsToMission=false;startMission();}
        else screen=FrontEnd::MainMenu;
        return true;
      }
      break;
    case FrontEnd::Credits:
      if(command==FrontendCommand::Back||command==FrontendCommand::Confirm||command==FrontendCommand::Advance){screen=FrontEnd::MainMenu;frame=0;return true;}
      break;
    case FrontEnd::Briefing:
      if(command==FrontendCommand::Back){screen=FrontEnd::MainMenu;return true;}
      if(command==FrontendCommand::Confirm||command==FrontendCommand::Advance){instructionsToMission=true;screen=FrontEnd::Instructions;return true;}
      break;
    case FrontEnd::Playing:
      if(command==FrontendCommand::Save)return game.SaveProgress("cote-campaign.sav");
      if(command==FrontendCommand::Load){if(game.LoadProgress("cote-campaign.sav")){game.paused=false;audioCursor=game.audio.events.size();frame=0;return true;}return false;}
      if(command==FrontendCommand::Pause||command==FrontendCommand::Advance||command==FrontendCommand::Back){screen=FrontEnd::Paused;game.paused=true;return true;}
      if(command==FrontendCommand::Restart){game.RestartCurrentMission();game.paused=false;audioCursor=0;frame=0;return true;}
      break;
    case FrontEnd::Paused:
      if(command==FrontendCommand::Save)return game.SaveProgress("cote-campaign.sav");
      if(command==FrontendCommand::Load){if(game.LoadProgress("cote-campaign.sav")){screen=FrontEnd::Playing;game.paused=false;audioCursor=game.audio.events.size();frame=0;return true;}return false;}
      if(command==FrontendCommand::Pause||command==FrontendCommand::Advance||command==FrontendCommand::Confirm||command==FrontendCommand::Back){screen=FrontEnd::Playing;game.paused=false;return true;}
      if(command==FrontendCommand::Restart){game.RestartCurrentMission();game.paused=false;audioCursor=0;frame=0;return true;}
      if(command==FrontendCommand::ReturnTitle){screen=FrontEnd::Title;game.paused=true;return true;}
      break;
    case FrontEnd::Victory:
      if(command==FrontendCommand::Restart){startMission();return true;}
      if(command==FrontendCommand::Confirm||command==FrontendCommand::Advance){
        if(game.mission<5){game.AdvanceMission();screen=FrontEnd::Briefing;instructionsToMission=true;frame=0;}
        else {screen=FrontEnd::Credits;frame=0;}
        return true;
      }
      if(command==FrontendCommand::Back||command==FrontendCommand::ReturnTitle){screen=FrontEnd::Title;game.paused=true;return true;}
      break;
    case FrontEnd::Defeat:
      if(command==FrontendCommand::Restart||command==FrontendCommand::Advance||command==FrontendCommand::Confirm){startMission();return true;}
      if(command==FrontendCommand::Back||command==FrontendCommand::ReturnTitle){screen=FrontEnd::Title;game.paused=true;return true;}
      break;
  }
  return false;
}
inline FrontEnd ResolveGameplayScreen(FrontEnd screen,const Game& game) {
  if(screen==FrontEnd::Playing&&game.state==State::Won)return FrontEnd::Victory;
  if(screen==FrontEnd::Playing&&game.state==State::Lost)return FrontEnd::Defeat;
  return screen;
}
inline int ScreenX(float x) { return 640 + static_cast<int>(x * 25.0f); }
inline int ScreenY(float y) { return 360 - static_cast<int>(y * 25.0f); }
inline void Fill(SDL_Renderer* r, int x, int y, int w, int h, Uint8 red, Uint8 green, Uint8 blue) {
  SDL_SetRenderDrawColor(r, red, green, blue, 255);
  SDL_Rect rect{x, y, w, h};
  SDL_RenderFillRect(r, &rect);
}
inline void Circle(SDL_Renderer* r, int cx, int cy, int radius, Uint8 red, Uint8 green, Uint8 blue) {
  SDL_SetRenderDrawColor(r, red, green, blue, 255);
  for (int y = -radius; y <= radius; ++y) {
    const int half = static_cast<int>(std::sqrt(static_cast<float>(radius * radius - y * y)));
    SDL_RenderDrawLine(r, cx - half, cy + y, cx + half, cy + y);
  }
}
inline void DrawEnemy(SDL_Renderer* r,const Enemy& enemy,int frame) {
  const int x=ScreenX(enemy.p.x),y=ScreenY(enemy.p.y);
  const int pulse=static_cast<int>(std::sin(enemy.phase*5.0f)*3.0f);
  switch(enemy.kind) {
    case EnemyKind::Patrol:
      Circle(r,x,y,12,232,112,48);
      SDL_SetRenderDrawColor(r,255,205,112,255);
      SDL_RenderDrawLine(r,x-15,y,x+15,y);
      SDL_RenderDrawLine(r,x,y-15,x,y+15);
      Circle(r,x,y,4,255,232,170);
      break;
    case EnemyKind::Pursuit:
      SDL_SetRenderDrawColor(r,255,92,62,255);
      SDL_RenderDrawLine(r,x,y-15,x-13,y+11);
      SDL_RenderDrawLine(r,x-13,y+11,x+13,y+11);
      SDL_RenderDrawLine(r,x+13,y+11,x,y-15);
      Circle(r,x,y+1,4,255,220,155);
      break;
    case EnemyKind::Interceptor: {
      const int wing=16+pulse;
      SDL_SetRenderDrawColor(r,255,170,62,255);
      SDL_RenderDrawLine(r,x-wing,y+8,x,y-7);
      SDL_RenderDrawLine(r,x,y-7,x+wing,y+8);
      SDL_RenderDrawLine(r,x-wing,y+8,x,y+3);
      SDL_RenderDrawLine(r,x,y+3,x+wing,y+8);
      Circle(r,x,y,5,255,238,175);
      break;
    }
    case EnemyKind::Elite:
      Circle(r,x,y,19,190,65,150);
      Circle(r,x,y,12,255,105,174);
      Circle(r,x,y,5,255,225,245);
      SDL_SetRenderDrawColor(r,255,170,220,255);
      for(int a=0;a<4;++a) {
        const float angle=enemy.phase*1.8f+static_cast<float>(a)*1.5707963f;
        const int ex=x+static_cast<int>(std::cos(angle)*23.0f);
        const int ey=y+static_cast<int>(std::sin(angle)*23.0f);
        SDL_RenderDrawLine(r,x,y,ex,ey);
      }
      break;
    case EnemyKind::Turret:
      Circle(r,x,y,12,190,55,75);
      break;
  }
  (void)frame;
}
inline std::array<Uint8, 7> Glyph(char c) {
  switch (static_cast<char>(std::toupper(static_cast<unsigned char>(c)))) {
    case 'A': return {{14,17,17,31,17,17,17}};
    case 'B': return {{30,17,17,30,17,17,30}};
    case 'C': return {{14,17,16,16,16,17,14}};
    case 'D': return {{30,17,17,17,17,17,30}};
    case 'E': return {{31,16,16,30,16,16,31}};
    case 'F': return {{31,16,16,30,16,16,16}};
    case 'G': return {{14,17,16,23,17,17,15}};
    case 'H': return {{17,17,17,31,17,17,17}};
    case 'I': return {{14,4,4,4,4,4,14}};
    case 'J': return {{7,2,2,2,18,18,12}};
    case 'K': return {{17,18,20,24,20,18,17}};
    case 'L': return {{16,16,16,16,16,16,31}};
    case 'M': return {{17,27,21,21,17,17,17}};
    case 'N': return {{17,25,21,19,17,17,17}};
    case 'O': return {{14,17,17,17,17,17,14}};
    case 'P': return {{30,17,17,30,16,16,16}};
    case 'Q': return {{14,17,17,17,21,18,13}};
    case 'R': return {{30,17,17,30,20,18,17}};
    case 'S': return {{15,16,16,14,1,1,30}};
    case 'T': return {{31,4,4,4,4,4,4}};
    case 'U': return {{17,17,17,17,17,17,14}};
    case 'V': return {{17,17,17,17,17,10,4}};
    case 'W': return {{17,17,17,21,21,21,10}};
    case 'X': return {{17,17,10,4,10,17,17}};
    case 'Y': return {{17,17,10,4,4,4,4}};
    case 'Z': return {{31,1,2,4,8,16,31}};
    case '0': return {{14,17,19,21,25,17,14}};
    case '1': return {{4,12,4,4,4,4,14}};
    case '2': return {{14,17,1,2,4,8,31}};
    case '3': return {{30,1,1,14,1,1,30}};
    case '4': return {{2,6,10,18,31,2,2}};
    case '5': return {{31,16,16,30,1,1,30}};
    case '6': return {{14,16,16,30,17,17,14}};
    case '7': return {{31,1,2,4,8,8,8}};
    case '8': return {{14,17,17,14,17,17,14}};
    case '9': return {{14,17,17,15,1,1,14}};
    case '-': return {{0,0,0,31,0,0,0}};
    case ':': return {{0,4,4,0,4,4,0}};
    case '/': return {{1,2,2,4,8,8,16}};
    case '.': return {{0,0,0,0,0,12,12}};
    case '!': return {{4,4,4,4,4,0,4}};
    case '>': return {{16,8,4,2,4,8,16}};
    case '<': return {{1,2,4,8,4,2,1}};
    case '+': return {{0,4,4,31,4,4,0}};
    case '%': return {{17,2,4,8,17,0,0}};
    default: return {{0,0,0,0,0,0,0}};
  }
}
inline void DrawText(SDL_Renderer* r, const std::string& value, int x, int y, int scale,
                     Uint8 red=190, Uint8 green=220, Uint8 blue=235) {
  SDL_SetRenderDrawColor(r, red, green, blue, 255);
  int cursor=x;
  for(char c:value) {
    if(c==' ') { cursor+=6*scale; continue; }
    const auto rows=Glyph(c);
    for(int yy=0;yy<7;++yy) for(int xx=0;xx<5;++xx)
      if((rows[yy] & (1u << (4-xx)))!=0) {
        SDL_Rect pixel{cursor+xx*scale,y+yy*scale,scale,scale};
        SDL_RenderFillRect(r,&pixel);
      }
    cursor+=6*scale;
  }
}
inline void DrawBar(SDL_Renderer* r, int x, int y, int width, float value, Uint8 red, Uint8 green, Uint8 blue) {
  Fill(r, x, y, width, 12, 22, 34, 49);
  Fill(r, x + 2, y + 2, static_cast<int>((width - 4) * std::clamp(value / 100.0f, 0.0f, 1.0f)), 8, red, green, blue);
}
inline void PlayAudioCue(SDL_AudioDeviceID device, AudioCue cue) {
  if (device == 0) return;
  double frequency=440.0;
  switch(cue) {
    case AudioCue::PlayerFire: frequency=660.0; break;
    case AudioCue::ChargedFire: frequency=220.0; break;
    case AudioCue::EnemyFire: frequency=330.0; break;
    case AudioCue::EnemyDestroyed: frequency=180.0; break;
    case AudioCue::DefenseDestroyed: frequency=125.0; break;
    case AudioCue::PlayerDamaged: frequency=95.0; break;
    case AudioCue::FortressDamaged: frequency=260.0; break;
    case AudioCue::BossTelegraph: frequency=520.0; break;
    case AudioCue::BossAttack: frequency=145.0; break;
    case AudioCue::BossVulnerable: frequency=740.0; break;
    case AudioCue::BossStage: frequency=190.0; break;
    case AudioCue::BossDestroyed: frequency=62.0; break;
    case AudioCue::Victory: frequency=880.0; break;
    case AudioCue::Defeat: frequency=70.0; break;
  }
  constexpr int sampleRate=22050;
  constexpr int count=3308;
  std::vector<Sint16> samples(count);
  for(int i=0;i<count;++i) {
    const double t=static_cast<double>(i)/sampleRate;
    const double envelope=std::max(0.0,1.0-static_cast<double>(i)/count);
    const double sweep=cue==AudioCue::ChargedFire?1.0+0.8*t:1.0;
    const double wave=std::sin(6.283185307179586*frequency*sweep*t);
    samples[static_cast<size_t>(i)]=static_cast<Sint16>(wave*envelope*5200.0);
  }
  // Keep latency bounded if a device stalls or gameplay emits a burst of cues.
  const Uint32 queued=SDL_GetQueuedAudioSize(device);
  if(queued>static_cast<Uint32>(sampleRate*sizeof(Sint16)/2))return;
  if(SDL_QueueAudio(device,samples.data(),static_cast<Uint32>(samples.size()*sizeof(Sint16)))!=0)
    SDL_ClearQueuedAudio(device);
}
inline void PlayPresentationTone(SDL_AudioDeviceID device,int frequency,int milliseconds) {
  if(device==0)return;
  constexpr int rate=22050;
  const int count=rate*milliseconds/1000;
  std::vector<Sint16> samples(static_cast<size_t>(count));
  for(int i=0;i<count;++i){
    const double t=static_cast<double>(i)/rate;
    const double envelope=std::max(0.0,1.0-static_cast<double>(i)/count);
    const double fundamental=std::sin(6.283185307179586*frequency*t);
    const double overtone=std::sin(6.283185307179586*frequency*1.5*t)*.32;
    samples[static_cast<size_t>(i)]=static_cast<Sint16>((fundamental+overtone)*envelope*4200.0);
  }
  if(SDL_GetQueuedAudioSize(device)>rate*sizeof(Sint16)/2)return;
  if(SDL_QueueAudio(device,samples.data(),static_cast<Uint32>(samples.size()*sizeof(Sint16)))!=0)SDL_ClearQueuedAudio(device);
}
inline std::vector<Sint16> BuildOriginalMusicSamples(FrontEnd screen,uint64_t firstSample,int count) {
  constexpr int rate=22050;
  constexpr uint64_t beatSamples=static_cast<uint64_t>(rate/4);
  int root[8]={48,55,51,58,48,55,53,58};
  if(screen==FrontEnd::MainMenu||screen==FrontEnd::Instructions||screen==FrontEnd::Briefing)
    {const int notes[8]={53,60,65,60,56,63,68,63};std::copy(notes,notes+8,root);}
  else if(screen==FrontEnd::Playing||screen==FrontEnd::Paused)
    {const int notes[8]={40,47,52,55,43,50,55,59};std::copy(notes,notes+8,root);}
  else if(screen==FrontEnd::Victory||screen==FrontEnd::Credits)
    {const int notes[8]={60,67,64,72,60,67,72,76};std::copy(notes,notes+8,root);}
  else if(screen==FrontEnd::Defeat)
    {const int notes[8]={50,57,53,60,50,57,53,58};std::copy(notes,notes+8,root);}
  std::vector<Sint16> samples(static_cast<size_t>(std::max(0,count)));
  for(int i=0;i<count;++i) {
    const uint64_t absolute=firstSample+static_cast<uint64_t>(i);
    const uint64_t beat=(absolute/beatSamples)%8;
    const double local=static_cast<double>(absolute%beatSamples)/static_cast<double>(beatSamples);
    const int midi=root[beat];
    const double bass=440.0*std::pow(2.0,(static_cast<double>(midi)-69.0)/12.0);
    const double lead=440.0*std::pow(2.0,(static_cast<double>(midi+12+(beat%2?7:0))-69.0)/12.0);
    const double t=static_cast<double>(absolute)/rate;
    const double pluck=std::max(0.0,1.0-local*1.45);
    const double wave=.18*std::sin(6.283185307179586*bass*t)+
      .13*pluck*std::sin(6.283185307179586*lead*t)+
      .035*std::sin(6.283185307179586*(bass*1.5)*t);
    samples[static_cast<size_t>(i)]=static_cast<Sint16>(std::clamp(wave,-.95,.95)*10500.0);
  }
  return samples;
}
inline bool UsesBackgroundMusic(FrontEnd screen) {
  return screen==FrontEnd::Cinematic||screen==FrontEnd::MainMenu||
    screen==FrontEnd::Instructions||screen==FrontEnd::Briefing||screen==FrontEnd::Credits||
    screen==FrontEnd::Playing||screen==FrontEnd::Paused||
    screen==FrontEnd::Victory||screen==FrontEnd::Defeat;
}
inline void MaintainOriginalMusic(SDL_AudioDeviceID device,FrontEnd screen,uint64_t& cursor) {
  if(device==0||!UsesBackgroundMusic(screen))return;
  constexpr int rate=22050;
  if(SDL_GetQueuedAudioSize(device)>static_cast<Uint32>(rate*sizeof(Sint16)/3))return;
  auto samples=BuildOriginalMusicSamples(screen,cursor,rate/2);
  if(SDL_QueueAudio(device,samples.data(),static_cast<Uint32>(samples.size()*sizeof(Sint16)))!=0) {
    SDL_ClearQueuedAudio(device);
    return;
  }
  cursor+=samples.size();
}
inline void DrawPanel(SDL_Renderer* r,int x,int y,int w,int h) {
  Fill(r,x,y,w,h,8,18,34);
  SDL_SetRenderDrawColor(r,48,117,139,255);
  SDL_Rect outline{x,y,w,h}; SDL_RenderDrawRect(r,&outline);
  SDL_SetRenderDrawColor(r,27,68,88,255);
  SDL_RenderDrawLine(r,x+12,y+2,x+w-12,y+2);
}
inline void DrawFrame(SDL_Renderer* r, const Game& game, int frame) {
  const Uint8 backdrops[5][3]={{5,12,28},{27,8,25},{5,25,34},{20,10,38},{34,7,18}};
  const int palette=std::clamp(game.mission-1,0,4);
  SDL_SetRenderDrawColor(r,backdrops[palette][0],backdrops[palette][1],backdrops[palette][2],255); SDL_RenderClear(r);
  // Three slow star layers add depth without assets or frame-time-dependent simulation.
  for(int i=0;i<56;++i) {
    const int layer=1+(i%3);
    const int x=(i*197+frame*layer)%1280;
    const int y=(i*113+frame*(layer-1))%720;
    Fill(r,x,y,layer==3?2:1,layer==3?2:1,static_cast<Uint8>(24+layer*7),
      static_cast<Uint8>(48+layer*8),static_cast<Uint8>(68+layer*9));
  }
  if(palette==1) {
    for(int band=0;band<12;++band) {
      const int y=90+band*48+static_cast<int>(std::sin(frame*.018f+band)*12.0f);
      SDL_SetRenderDrawColor(r,92,38,56,150);SDL_RenderDrawLine(r,55,y,1225,y-18);
    }
  } else if(palette==2) {
    for(int ring=0;ring<5;++ring) {
      SDL_SetRenderDrawColor(r,28,100,125,180);
      const int radius=75+ring*38+static_cast<int>(std::sin(frame*.01f+ring)*8.0f);
      for(int segment=0;segment<64;++segment) {
        const float a=segment*.09817477f,b=a+.09817477f;
        SDL_RenderDrawLine(r,640+static_cast<int>(std::cos(a)*radius),350+static_cast<int>(std::sin(a)*radius*.52f),
          640+static_cast<int>(std::cos(b)*radius),350+static_cast<int>(std::sin(b)*radius*.52f));
      }
    }
  } else if(palette==3) {
    for(int fracture=0;fracture<18;++fracture) {
      const int x=70+fracture*67;
      SDL_SetRenderDrawColor(r,82,54,132,180);
      SDL_RenderDrawLine(r,x,60,x+95,190+(fracture%3)*90);
      SDL_RenderDrawLine(r,x+95,190+(fracture%3)*90,x+32,380+(fracture%4)*55);
    }
  } else if(palette==4) {
    for(int tower=0;tower<6;++tower) {
      const int x=95+tower*205;
      const int height=190+(tower%3)*70;
      Fill(r,x,665-height,38,height,48,20,42);
      Fill(r,x+9,665-height-22,20,22,115,45,66);
      SDL_SetRenderDrawColor(r,125,55,80,220);
      SDL_RenderDrawLine(r,x+19,665-height-22,x+19,665);
    }
  }
  for (int x = 40; x < 1240; x += 50) {
    SDL_SetRenderDrawColor(r, 18, 38, 55, 255); SDL_RenderDrawLine(r, x, 40, x, 680);
  }
  for (int y = 40; y < 680; y += 50) {
    SDL_SetRenderDrawColor(r, 18, 38, 55, 255); SDL_RenderDrawLine(r, 40, y, 1240, y);
  }
  Fill(r, 60, 55, 1160, 610, 12, 26, 40);
  SDL_SetRenderDrawColor(r, 23, 48, 64, 255);
  for (int x = 60; x < 1200; x += 50) SDL_RenderDrawLine(r, x, 55, x, 665);
  for (int y = 55; y < 665; y += 50) SDL_RenderDrawLine(r, 60, y, 1200, y);
  const int bx=ScreenX(8),by=ScreenY(8);
  const int pulse=static_cast<int>(std::sin(frame*.09f)*7.0f);
  Fill(r,bx-78,by-78,156,156,58,28,67);
  Fill(r,bx-45,by-45,90,90,112,38,74);
  for(int ring=0;ring<3;++ring) {
    const int radius=31+ring*17+pulse;
    SDL_SetRenderDrawColor(r,game.CoreVulnerable()?255:105,game.CoreVulnerable()?110:65,game.CoreVulnerable()?175:120,255);
    for(int segment=0;segment<32;++segment) {
      const float a=static_cast<float>(segment)*.19634954f+frame*(.004f+ring*.002f);
      const float b=a+.19634954f;
      SDL_RenderDrawLine(r,bx+static_cast<int>(std::cos(a)*radius),by+static_cast<int>(std::sin(a)*radius),
        bx+static_cast<int>(std::cos(b)*radius),by+static_cast<int>(std::sin(b)*radius));
    }
  }
  SDL_SetRenderDrawColor(r,255,125,170,255);
  for(int fin=0;fin<8;++fin) {
    const float a=static_cast<float>(fin)*.78539816f+frame*.012f;
    SDL_RenderDrawLine(r,bx+static_cast<int>(std::cos(a)*50),by+static_cast<int>(std::sin(a)*50),
      bx+static_cast<int>(std::cos(a)*70),by+static_cast<int>(std::sin(a)*70));
  }
  Circle(r,bx,by,20+pulse/3,game.CoreVulnerable()?255:92,game.bossDamageStage==2?95:48,100);
  for (const auto& defense : game.defenses) if (defense.alive) {
    Fill(r, ScreenX(defense.p.x)-19, ScreenY(defense.p.y)-19, 38, 38, 173, 48, 65);
    Circle(r, ScreenX(defense.p.x), ScreenY(defense.p.y), 8, 255, 128, 72);
  }
  for (const auto& enemy : game.drones) if (enemy.alive) DrawEnemy(r,enemy,frame);
  for (const auto& shot : game.shots)
    Circle(r,ScreenX(shot.p.x),ScreenY(shot.p.y),shot.charged?8:4,
      shot.charged?60:255,shot.charged?220:218,shot.charged?255:96);
  for (const auto& shot : game.enemyShots)
    Circle(r,ScreenX(shot.p.x),ScreenY(shot.p.y),5,255,55,58);
  for(const auto& particle:game.particles) {
    const float fade=std::clamp(particle.life/.52f,0.0f,1.0f);
    const int radius=std::max(1,static_cast<int>(particle.size*5.0f*fade));
    Uint8 red=255,green=150,blue=65;
    if(particle.kind==1){red=255;green=75;blue=115;}
    else if(particle.kind==2){red=85;green=225;blue=255;}
    else if(particle.kind==3){red=255;green=55;blue=65;}
    else if(particle.kind==4){red=255;green=235;blue=155;}
    Circle(r,ScreenX(particle.p.x),ScreenY(particle.p.y),radius,red,green,blue);
  }
  const int px=ScreenX(game.player.x),py=ScreenY(game.player.y);
  const int flap=static_cast<int>(std::sin(frame*.22f)*7.0f);
  const bool visible=game.invulnerable==0||(frame/5)%2==0;
  if(visible) {
    SDL_SetRenderDrawColor(r,255,132,66,255);
    SDL_RenderDrawLine(r,px-7,py+12,px-11,py+30+static_cast<int>(std::sin(frame*.35f)*5));
    SDL_RenderDrawLine(r,px+7,py+12,px+11,py+30+static_cast<int>(std::sin(frame*.35f+1)*5));
    SDL_SetRenderDrawColor(r,68,245,190,255);
    SDL_RenderDrawLine(r,px-24,py+15+flap,px,py-20);
    SDL_RenderDrawLine(r,px,py-20,px+24,py+15-flap);
    SDL_RenderDrawLine(r,px-24,py+15+flap,px+24,py+15-flap);
    SDL_RenderDrawLine(r,px-24,py+15+flap,px,py+7);
    SDL_RenderDrawLine(r,px+24,py+15-flap,px,py+7);
    Circle(r,px,py,7,110,255,210);
  }
  DrawPanel(r,22,18,340,142); DrawPanel(r,918,18,340,180);
  DrawText(r,"PILOT",38,28,2,125,220,213);
  DrawText(r,"HULL",38,48,1,170,200,215); DrawBar(r,104,46,230,game.playerHp,52,226,157);
  DrawText(r,"ENERGY",38,68,1,170,200,215); DrawBar(r,104,66,230,game.energy,55,166,255);
  DrawText(r,"LIVES",38,90,1,170,200,215);
  for(int i=0;i<game.lives;++i) Circle(r,112+i*24,94,6,90,245,190);
  DrawText(r,"SCORE",38,112,1,170,200,215);
  DrawText(r,std::to_string(game.score),104,110,1,240,225,160);
  DrawText(r,"FORTRESS",934,28,2,255,135,160);
  DrawText(r,"CORE",934,52,1,190,205,220); DrawBar(r,982,50,250,game.coreHp,244,70,118);
  DrawText(r,game.CoreVulnerable()?"CORE EXPOSED":"CORE SHIELDED",934,76,1,game.CoreVulnerable()?255:180,game.CoreVulnerable()?120:185,game.CoreVulnerable()?160:205);
  DrawText(r,"BOSS STAGE: "+std::to_string(game.bossDamageStage+1),934,90,1,255,175,195);
  DrawText(r,BossName(game.mission),934,166,1,255,185,195);
  if(game.bossTelegraphTicks>0) DrawText(r,"ATTACK INCOMING",934,151,1,255,90,120);
  DrawText(r,game.phase==MissionPhase::Drones?"OBJECTIVE: CLEAR DRONES":game.phase==MissionPhase::Defenses?"OBJECTIVE: DESTROY DEFENSES":"OBJECTIVE: DESTROY CORE",934,100,1,205,220,230);
  const auto dronesLeft=std::count_if(game.drones.begin(),game.drones.end(),[](const Enemy&e){return e.alive;});
  const auto defensesLeft=std::count_if(game.defenses.begin(),game.defenses.end(),[](const Enemy&e){return e.alive;});
  DrawText(r,"DRONES LEFT: "+std::to_string(dronesLeft),934,120,1,190,205,220);
  DrawText(r,"DEFENSES LEFT: "+std::to_string(defensesLeft),934,136,1,190,205,220);
  DrawText(r,"WASD MOVE  SPACE FIRE  C CHARGE  P PAUSE",320,642,1,140,190,210);
}
inline void DrawStudio(SDL_Renderer* r,int frame) {
  SDL_SetRenderDrawColor(r,2,3,8,255); SDL_RenderClear(r);
  for(int i=0;i<48;++i){int x=(i*191+frame/2)%1280,y=(i*109+frame/3)%720;Circle(r,x,y,1,35,43,55);}
  const int pulse=static_cast<int>(std::sin(frame*.035f)*5.0f);
  SDL_SetRenderDrawColor(r,205,213,224,255);
  SDL_RenderDrawLine(r,510,300,640,220); SDL_RenderDrawLine(r,640,220,760,305);
  SDL_RenderDrawLine(r,760,305,690,350); SDL_RenderDrawLine(r,690,350,625,315);
  SDL_SetRenderDrawColor(r,154,35,55,255);
  SDL_RenderDrawLine(r,640,220,665,160+pulse); SDL_RenderDrawLine(r,665,160+pulse,685,213);
  DrawText(r,"BLACK SWAN STUDIOS",440,405,3,210,218,230);
  DrawText(r,"ORIGINAL ARCADE ENTERTAINMENT",432,455,1,145,158,176);
  SDL_SetRenderDrawColor(r,120,25,43,255); SDL_RenderDrawLine(r,470,490,810,490);
}
inline void DrawConsoleIntro(SDL_Renderer* r,int frame) {
  SDL_SetRenderDrawColor(r,1,4,12,255); SDL_RenderClear(r);
  for(int i=0;i<12;++i){int size=30+i*18,offset=(frame*7+i*43)%420;
    SDL_SetRenderDrawColor(r,static_cast<Uint8>(90+i*10),static_cast<Uint8>(105+i*7),static_cast<Uint8>(125+i*6),220);
    SDL_Rect a{640-size-offset/3,360-size/2,size,size}; SDL_RenderDrawRect(r,&a);
    SDL_Rect b{640+offset/3,360-size/2,size,size}; SDL_RenderDrawRect(r,&b);}
  SDL_SetRenderDrawColor(r,170,35,60,255); SDL_RenderDrawLine(r,160,360,1120,360); SDL_RenderDrawLine(r,640,90,640,630);
  DrawText(r,"SYSTEM INITIALIZING",430,320,3,220,226,238);
  DrawText(r,"JAGUAR-INSPIRED GEOMETRIC TRANSITION - ORIGINAL DESIGN",365,390,1,150,170,190);
}
inline void DrawCinematic(SDL_Renderer* r,int frame) {
  SDL_SetRenderDrawColor(r,2,7,20,255); SDL_RenderClear(r);
  for(int i=0;i<90;++i){int x=(i*173+frame/2)%1280,y=(i*97+frame/4)%720;Circle(r,x,y,1+(i%2),55,90,125);}
  const int scene=std::min(3,frame/150);
  for(int i=0;i<7;++i){int w=90+i*24,h=80+i*13;Fill(r,640-w/2,300-h/2,w,h,static_cast<Uint8>(38+i*5),static_cast<Uint8>(24+i*2),static_cast<Uint8>(58+i*4));}
  SDL_SetRenderDrawColor(r,255,70,100,255);
  SDL_RenderDrawLine(r,430,310,640,245); SDL_RenderDrawLine(r,640,245,850,310);
  SDL_RenderDrawLine(r,430,310,640,375); SDL_RenderDrawLine(r,640,375,850,310);
  const int shipX=scene<2?180+(frame%150)*2:760;
  SDL_SetRenderDrawColor(r,90,245,210,255);
  SDL_RenderDrawLine(r,shipX-55,510,shipX+55,510); SDL_RenderDrawLine(r,shipX+55,510,shipX+20,480);
  SDL_RenderDrawLine(r,shipX+20,480,shipX-55,510);
  DrawPanel(r,95,565,1090,105);
  const char* captions[]={"A REMOTE CIVILIZATION BUILT A FORTRESS NETWORK.","ITS PLANETARY DEFENSES ARE COMING ONLINE.","AN INDEPENDENT PILOT ENTERS THE HOSTILE REGION.","BREAK THE DEFENSES. DESTROY THE CORE. ESCAPE."};
  DrawText(r,captions[scene],130,600,2,220,230,242);
  DrawText(r,"ENTER / SPACE / ESC / B / START  SKIP CINEMATIC",350,690,1,255,195,145);
}
inline void DrawTitle(SDL_Renderer* r,int frame);
inline void DrawMainMenu(SDL_Renderer* r,int frame,int selected) {
  DrawTitle(r,frame); DrawPanel(r,820,130,360,470);
  const char* items[]={"NEW CAMPAIGN","INSTRUCTIONS","REPLAY CINEMATIC","TITLE PRESENTATION","CREDITS"};
  for(int i=0;i<5;++i){bool active=i==selected;if(active)Fill(r,845,220+i*76,310,48,92,28,48);
    DrawText(r,items[i],865,236+i*76,1,active?255:165,active?225:190,active?175:210);}
  DrawText(r,"D-PAD / UP-DOWN SELECT   A / ENTER CONFIRM",835,585,1,175,195,215);
}
inline void DrawInstructions(SDL_Renderer* r) {
  SDL_SetRenderDrawColor(r,3,9,22,255); SDL_RenderClear(r); DrawPanel(r,75,42,1130,635);
  DrawText(r,"FLIGHT MANUAL",115,62,3,110,245,210);
  DrawText(r,"MISSION OBJECTIVES",115,112,2,255,175,190);
  DrawText(r,"1 DESTROY HOSTILE DRONES.  2 ELIMINATE DEFENSIVE INSTALLATIONS.",115,145,1,225,230,238);
  DrawText(r,"3 SURVIVE INTERCEPTORS.  4 WAIT FOR THE FORTRESS CORE TO OPEN.",115,170,1,225,230,238);
  DrawText(r,"5 DODGE TELEGRAPHED BOSS ATTACKS.  6 DAMAGE THE CORE WHEN EXPOSED.",115,195,1,225,230,238);
  DrawText(r,"7 DESTROY THE CORE.  8 COMPLETE THE MISSION AND ESCAPE.",115,220,1,225,230,238);
  DrawText(r,"KEYBOARD CONTROLS",115,260,2,110,245,210);
  DrawText(r,"WASD / ARROWS MOVE   SPACE OR F PRIMARY FIRE   HOLD C TO CHARGE.",115,290,1,195,220,235);
  DrawText(r,"P PAUSE   ENTER CONFIRM   ESC BACK / PAUSE   R RESTART MISSION.",115,315,1,195,220,235);
  DrawText(r,"F5 SAVE CAMPAIGN   F9 RESUME SAVED MISSION",115,330,1,195,220,235);
  DrawText(r,"CONTROLLER: LEFT STICK MOVE   A PRIMARY FIRE   X CHARGED FIRE.",115,350,1,195,220,235);
  DrawText(r,"D-PAD NAVIGATES MENUS   A FIRE / CONFIRM   X CHARGE.",115,375,1,195,220,235);
  DrawText(r,"START ADVANCES / CONFIRMS / PAUSES   B BACK / SKIP CINEMATIC.",115,395,1,195,220,235);
  DrawText(r,"WEAPONS AND FORTRESS",115,415,2,110,245,210);
  DrawText(r,"PRIMARY: 8-FRAME COOLDOWN. CHARGED: HOLD 30 FRAMES, RELEASE TO FIRE;",115,445,1,195,220,235);
  DrawText(r,"CHARGED SHOT USES A 24-FRAME COOLDOWN. ENERGY REGENERATES OVER TIME.",115,470,1,195,220,235);
  DrawText(r,"BOSS: 45-FRAME WARNING; FAN, RADIAL AND AIMED SPREAD ATTACKS.",115,495,1,255,175,190);
  DrawText(r,"CORE WINDOWS OPEN BRIEFLY. HULL DAMAGE GRANTS INVULNERABILITY;",115,520,1,195,220,235);
  DrawText(r,"RESPAWN GRANTS 150 FRAMES OF PROTECTION. YOU HAVE THREE LIVES.",115,545,1,195,220,235);
  DrawText(r,"ESC / B BACK. ENTER / A CONTINUE.",430,615,2,255,215,145);
}
inline void DrawTitle(SDL_Renderer* r,int frame) {
  SDL_SetRenderDrawColor(r,4,10,25,255);SDL_RenderClear(r);
  for(int i=0;i<80;++i){int x=(i*173+frame/3)%1280,y=(i*97+frame/5)%720;Circle(r,x,y,1+(i%2),50,100,132);}
  Circle(r,990,250,150,24,48,76);Circle(r,990,250,118,44,68,100);Circle(r,990,250,82,90,40,90);
  Fill(r,910,232,160,36,140,42,80);Circle(r,990,250,28,255,88,120);
  DrawPanel(r,86,96,690,490);
  DrawText(r,"COTE",132,142,7,90,250,205);
  DrawText(r,"THE ALIEN FORTRESS",142,218,3,205,225,240);
  DrawText(r,"FIVE-MISSION CAMPAIGN",144,300,2,255,150,175);
  DrawText(r,"AN ORIGINAL SCI-FICTION ARCADE ADVENTURE",144,354,2,130,205,225);
  DrawText(r,"HISTORICAL INSPIRATION: CLASSIC ALIEN-FORTRESS ARCADE GAMES",144,402,1,145,175,195);
  DrawText(r,"NOT AN OFFICIAL ATARI PRODUCT",144,426,1,145,175,195);
  DrawText(r,"PRESS ENTER / START TO CONTINUE",144,456,2,255,225,145);
  DrawText(r,"WASD / ARROWS MOVE  SPACE FIRE  C CHARGE",144,514,1,175,205,220);
  DrawText(r,"F11 FULLSCREEN  ESC QUIT",144,542,1,135,170,190);
}
inline void DrawBriefing(SDL_Renderer* r,const Game* game=nullptr) {
  DrawTitle(r,0);
  const int mission=game?game->mission:1;
  DrawPanel(r,260,170,760,390);
  DrawText(r,"MISSION BRIEFING",310,210,3,110,245,205);
  DrawText(r,"MISSION "+std::to_string(mission)+" / 5",310,250,2,255,175,190);
  DrawText(r,BossName(mission),310,310,2,255,185,195);
  const char* environments[]={"FORTRESS APPROACH","ASHEN DEFENSE GRID","ORBITAL RUINS","VOID INTERCEPT","THE CITADEL"};
  DrawText(r,environments[std::clamp(mission-1,0,4)],310,282,2,130,220,245);
  DrawText(r,"HOSTILE FORMATIONS ARE GUARDING THE FORTRESS.",310,326,1,210,225,235);
  DrawText(r,"CLEAR THE WAVES AND DESTROY THE DEFENSE GRID.",310,358,1,210,225,235);
  DrawText(r,"EXPOSE THE CORE AND SURVIVE ITS ATTACK PHASES.",310,390,1,210,225,235);
  DrawText(r,"ENTER / START CONTINUES TO FLIGHT MANUAL",310,478,2,255,220,140);
}
inline void DrawCredits(SDL_Renderer* r) {
  SDL_SetRenderDrawColor(r,2,6,18,255);SDL_RenderClear(r);
  DrawPanel(r,170,95,940,530);
  DrawText(r,"COTE CAMPAIGN COMPLETE",300,135,3,100,255,195);
  DrawText(r,"BLACK SWAN STUDIOS",365,225,3,220,230,240);
  DrawText(r,"DESIGNED AND BUILT AS AN ORIGINAL ARCADE EXPERIENCE",260,295,1,170,210,230);
  DrawText(r,"ART / CODE / MUSIC: BLACK SWAN STUDIOS",330,335,2,255,185,155);
  DrawText(r,"WITH THANKS TO THE OPEN SOURCE ENGINE COMMUNITY",260,395,1,180,205,225);
  DrawText(r,"AIDS-RELATED WORK IN AFRICA AND ASIA: INTENDED MISSION",245,455,1,180,235,205);
  DrawText(r,"NO DONATION OR PARTNERSHIP IS IMPLIED BY THIS CREDIT.",270,485,1,155,185,205);
  DrawText(r,"ENTER / ESC TO RETURN TO THE MAIN MENU",350,560,2,255,220,145);
}
inline void DrawOverlay(SDL_Renderer* r,FrontEnd screen,const Game* game=nullptr) {
  SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
  SDL_SetRenderDrawColor(r,0,0,0,190);
  SDL_Rect shade{0,0,1280,720}; SDL_RenderFillRect(r,&shade);
  SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_NONE);
  DrawPanel(r,300,210,680,300);
  if(screen==FrontEnd::Paused) {
    DrawText(r,"MISSION PAUSED",420,260,4,120,245,210);
    DrawText(r,"ENTER OR P TO RESUME",410,360,2,220,230,240);
    DrawText(r,"R RESTART   Q TITLE",410,420,2,255,205,140);
  } else if(screen==FrontEnd::Victory) {
    DrawText(r,"FORTRESS DESTROYED",370,260,3,100,255,190);
    DrawText(r,game&&game->mission>=5?"CAMPAIGN COMPLETE":"MISSION COMPLETE",400,330,2,220,235,245);
    if(game)DrawText(r,"MISSION "+std::to_string(game->mission)+" / 5",500,365,1,170,205,225);
    DrawText(r,game&&game->mission>=5?"ENTER CREDITS":"ENTER NEXT MISSION",390,420,2,255,220,140);
  } else {
    DrawText(r,"SHIP LOST",500,260,4,255,105,125);
    DrawText(r,"MISSION FAILED",455,330,2,220,235,245);
    DrawText(r,"R RETRY   ENTER TITLE",410,420,2,255,220,140);
  }
}
inline void DrawFade(SDL_Renderer* r,int frame,int duration) {
  constexpr int fadeFrames=24;
  int alpha=0;
  if(frame<fadeFrames)alpha=(fadeFrames-frame)*255/fadeFrames;
  else if(frame>duration-fadeFrames)alpha=(frame-(duration-fadeFrames))*255/fadeFrames;
  alpha=std::clamp(alpha,0,255);
  if(alpha==0)return;
  SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
  SDL_SetRenderDrawColor(r,0,0,0,static_cast<Uint8>(alpha));
  SDL_Rect cover{0,0,1280,720};SDL_RenderFillRect(r,&cover);
  SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_NONE);
}
inline int RunWindow(Game& game) {
  if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)!=0){SDL_Log("SDL initialization failed: %s",SDL_GetError());return 2;}
  SDL_AudioDeviceID audioDevice=0;
  if(SDL_InitSubSystem(SDL_INIT_AUDIO)==0) {
    SDL_AudioSpec wanted{};wanted.freq=22050;wanted.format=AUDIO_S16SYS;wanted.channels=1;wanted.samples=512;
    audioDevice=SDL_OpenAudioDevice(nullptr,0,&wanted,nullptr,0);
    if(audioDevice!=0)SDL_PauseAudioDevice(audioDevice,0);
    else SDL_Log("Native audio unavailable; deterministic audio events remain active: %s",SDL_GetError());
  } else SDL_Log("SDL audio subsystem unavailable; continuing without audible output: %s",SDL_GetError());
  SDL_Window* window=SDL_CreateWindow("COTE // THE ALIEN FORTRESS",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,
    1280,720,SDL_WINDOW_SHOWN|SDL_WINDOW_RESIZABLE|SDL_WINDOW_ALLOW_HIGHDPI);
  if(!window){SDL_Log("Window creation failed: %s",SDL_GetError());if(audioDevice!=0)SDL_CloseAudioDevice(audioDevice);SDL_Quit();return 2;}
  SDL_Renderer* renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);
  if(!renderer)renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_SOFTWARE);
  if(!renderer){SDL_Log("Renderer creation failed: %s",SDL_GetError());SDL_DestroyWindow(window);if(audioDevice!=0)SDL_CloseAudioDevice(audioDevice);SDL_Quit();return 2;}
  SDL_RenderSetLogicalSize(renderer,1280,720);
  SDL_GameController* controller=nullptr;
  auto openFirstController=[&](){
    if(controller)return;
    for(int i=0;i<SDL_NumJoysticks();++i)if(SDL_IsGameController(i)){
      controller=SDL_GameControllerOpen(i);
      if(controller)break;
    }
  };
  openFirstController();
  bool running=true,fullscreen=false,instructionsToMission=false; FrontEnd screen=FrontEnd::Studio,lastScreen=FrontEnd::Defeat; int frame=0,menuIndex=0; size_t audioCursor=0; uint64_t musicCursor=0;
  Uint64 previous=SDL_GetPerformanceCounter();double accumulator=0.0;const double step=1.0/60.0;
  while(running) {
    bool frontendActionConsumed=false;
    SDL_Event event;
    while(SDL_PollEvent(&event)) {
      if(event.type==SDL_QUIT)running=false;
      if(event.type==SDL_WINDOWEVENT&&event.window.event==SDL_WINDOWEVENT_FOCUS_LOST&&screen==FrontEnd::Playing){
        screen=FrontEnd::Paused;game.paused=true;
      }
      if(event.type==SDL_CONTROLLERDEVICEADDED&&!controller)
        controller=SDL_GameControllerOpen(event.cdevice.which);
      if(event.type==SDL_CONTROLLERDEVICEREMOVED&&controller&&
         SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(controller))==event.cdevice.which){
        SDL_GameControllerClose(controller);controller=nullptr;openFirstController();
      }
      if(event.type==SDL_KEYDOWN&&!event.key.repeat) {
        const SDL_Keycode key=event.key.keysym.sym;
        if(key==SDLK_F11) {
          fullscreen=!fullscreen;SDL_SetWindowFullscreen(window,fullscreen?SDL_WINDOW_FULLSCREEN_DESKTOP:0);
        } else if(!frontendActionConsumed) {
          const FrontendCommand command=MapKeyboardCommand(key);
          frontendActionConsumed=HandleFrontendCommand(command,screen,frame,menuIndex,
            instructionsToMission,running,game,audioDevice,audioCursor);
        }
      }
      if(event.type==SDL_CONTROLLERBUTTONDOWN&&!frontendActionConsumed) {
        const FrontendCommand command=MapControllerCommand(event.cbutton.button);
        frontendActionConsumed=HandleFrontendCommand(command,screen,frame,menuIndex,
          instructionsToMission,running,game,audioDevice,audioCursor);
      }
    }
    if(screen!=lastScreen){
      if(audioDevice!=0)SDL_ClearQueuedAudio(audioDevice);
      musicCursor=0;
      int tone=360;
      if(screen==FrontEnd::Studio)tone=220;else if(screen==FrontEnd::ConsoleIntro)tone=310;
      else if(screen==FrontEnd::Title)tone=440;else if(screen==FrontEnd::Cinematic)tone=180;
      else if(screen==FrontEnd::MainMenu)tone=520;else if(screen==FrontEnd::Instructions)tone=620;
      else if(screen==FrontEnd::Briefing)tone=480;else if(screen==FrontEnd::Victory)tone=880;else if(screen==FrontEnd::Defeat)tone=90;
      PlayPresentationTone(audioDevice,tone,screen==FrontEnd::Studio?700:220);lastScreen=screen;
    }
    const Uint8* keys=SDL_GetKeyboardState(nullptr);
    float dx=(keys[SDL_SCANCODE_D]||keys[SDL_SCANCODE_RIGHT]?1.0f:0.0f)-(keys[SDL_SCANCODE_A]||keys[SDL_SCANCODE_LEFT]?1.0f:0.0f);
    float dy=(keys[SDL_SCANCODE_W]||keys[SDL_SCANCODE_UP]?1.0f:0.0f)-(keys[SDL_SCANCODE_S]||keys[SDL_SCANCODE_DOWN]?1.0f:0.0f);
    bool fire=keys[SDL_SCANCODE_SPACE]||keys[SDL_SCANCODE_F],charge=keys[SDL_SCANCODE_C]!=0;
    if(controller&&screen==FrontEnd::Playing) {
      const Sint16 ax=SDL_GameControllerGetAxis(controller,SDL_CONTROLLER_AXIS_LEFTX),ay=SDL_GameControllerGetAxis(controller,SDL_CONTROLLER_AXIS_LEFTY);
      if(std::abs(ax)>7000)dx=static_cast<float>(ax)/32767.0f;
      if(std::abs(ay)>7000)dy=-static_cast<float>(ay)/32767.0f;
      fire=fire||SDL_GameControllerGetButton(controller,SDL_CONTROLLER_BUTTON_A);
      charge=charge||SDL_GameControllerGetButton(controller,SDL_CONTROLLER_BUTTON_X);
    }
    const Uint64 now=SDL_GetPerformanceCounter();
    accumulator+=static_cast<double>(now-previous)/static_cast<double>(SDL_GetPerformanceFrequency());previous=now;
    accumulator=std::min(accumulator,.20);
    while(accumulator>=step){
      const FrontEnd advanced=AdvancePresentation(screen,frame);
    if(advanced!=screen){screen=advanced;frame=0;}
    if(screen==FrontEnd::Playing) {
        game.Step(dx,dy,fire,charge);
        while(audioCursor<game.audio.events.size())PlayAudioCue(audioDevice,game.audio.events[audioCursor++].cue);
      }
      accumulator-=step;
    }
    screen=ResolveGameplayScreen(screen,game);
    MaintainOriginalMusic(audioDevice,screen,musicCursor);
    if(screen==FrontEnd::Studio)DrawStudio(renderer,frame);
    else if(screen==FrontEnd::ConsoleIntro)DrawConsoleIntro(renderer,frame);
    else if(screen==FrontEnd::Title)DrawTitle(renderer,frame);
    else if(screen==FrontEnd::MainMenu)DrawMainMenu(renderer,frame,menuIndex);
    else if(screen==FrontEnd::Cinematic)DrawCinematic(renderer,frame);
    else if(screen==FrontEnd::Instructions)DrawInstructions(renderer);
    else if(screen==FrontEnd::Briefing)DrawBriefing(renderer,&game);
    else if(screen==FrontEnd::Credits)DrawCredits(renderer);
    else {
      DrawFrame(renderer,game,frame);
      if(screen==FrontEnd::Paused||screen==FrontEnd::Victory||screen==FrontEnd::Defeat)DrawOverlay(renderer,screen,&game);
    }
    if(screen==FrontEnd::Studio)DrawFade(renderer,frame,180);
    else if(screen==FrontEnd::ConsoleIntro)DrawFade(renderer,frame,150);
    else if(screen==FrontEnd::Cinematic)DrawFade(renderer,frame,600);
    else if(screen==FrontEnd::Title)DrawFade(renderer,frame,100000);
    const char* title=screen==FrontEnd::Studio?"BLACK SWAN STUDIOS":screen==FrontEnd::ConsoleIntro?"COTE // SYSTEM INTRO":
      screen==FrontEnd::Title?"COTE // THE ALIEN FORTRESS":screen==FrontEnd::MainMenu?"COTE // MAIN MENU":
      screen==FrontEnd::Cinematic?"COTE // OPENING CINEMATIC":screen==FrontEnd::Instructions?"COTE // FLIGHT MANUAL":screen==FrontEnd::Briefing?"COTE // MISSION BRIEFING":
      screen==FrontEnd::Paused?"COTE // PAUSED":screen==FrontEnd::Victory?"COTE // MISSION COMPLETE":
      screen==FrontEnd::Defeat?"COTE // MISSION FAILED":screen==FrontEnd::Credits?"COTE // CREDITS":"COTE // CAMPAIGN";
    SDL_SetWindowTitle(window,title);SDL_RenderPresent(renderer);++frame;
  }
  if(controller)SDL_GameControllerClose(controller);
  if(audioDevice!=0) SDL_CloseAudioDevice(audioDevice);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
}