// SPDX-License-Identifier: GPL-3.0-only
// Copyright 2026 Norulab. Offline 200 x 200 monochrome renderer.
#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <math.h>

namespace norulab {
inline uint8_t move(uint8_t current, bool next) {
  return ((current < 15 ? current : 0) + (next ? 1 : 14)) % 15;
}

template<class Surface> class Collection {
  Surface &surface;
  int edition;
  enum {bg=0,ink=1,accent=1,sub=0,frame=12,shift=0};
  static int xy(int v){return 100 + v*200/144;}
  static int dx(int n,int radius){return lround(sin(n*0.001745329252)*radius);}
  static int dy(int n,int radius){return -lround(cos(n*0.001745329252)*radius);}
  void rect(int x,int y,int a,int b,bool c){
    surface.fillRect(xy(x),xy(y),xy(x+a)-xy(x),xy(y+b)-xy(y),c?0:0xffff);
  }
  void dot(int x,int y,int r,bool c){
    surface.fillCircle(xy(x),xy(y),r*200/144,c?0:0xffff);
  }
  void line(int x,int y,int a,int b,int thick,bool c){
    int n=(thick-1)*100/144;
    for(int i=-n;i<=n;++i){
      int u=abs(a-x)<abs(b-y)?i:0,v=u?0:i;
      surface.drawLine(xy(x)+u,xy(y)+v,xy(a)+u,xy(b)+v,c?0:0xffff);
    }
  }
void spoke(int n,int r,int end,int weight,bool c){
  line(dx(n,r),dy(n,r),dx(n,end),dy(n,end),weight,c);
}
void dial(int hh,int mm){
  for(int j=0;j<12;j++)spoke(j*300,57,65,3,ink);
  spoke((hh%12)*300+mm*5,-7,34,7,bg);
  spoke((hh%12)*300+mm*5,-7,34,5,ink);
  spoke(mm*60,-9,50,5,bg);spoke(mm*60,-9,50,3,accent);
  dot(0,0,5,ink);dot(0,0,2,bg);
}
void pair(int n,int x,int y,int size,bool col){
  static const uint16_t glyph[]={0x7b6f,0x2c97,0x73e7,0x73cf,0x5bc9,0x79cf,0x79ef,0x7249,0x7bef,0x7bcf};
  for(int i=0;i<2;i++){
    uint16_t bits=glyph[i?n%10:n/10];
    for(int j=0;j<15;j++){
      int a=x+(j%3+i*4-3)*size,b=y+(j/3-2)*size;
      if(edition==10||edition==15)a-=(j/3-2);
      if(edition==6){
        int r=size/2-1;
        if(frame<12 && (j%3+i*4+j/3)==frame)r=1;
        dot(a,b,r,(bits&(1<<(14-j)))?col:sub);
      }else if(bits&(1<<(14-j))){
        rect(a-size/2,b-size/2,size,size,col);
      }
    }
  }
}
void clock_row(int hh,int mm,int y,int z,bool c){
  pair(hh,-4*z,y,z,c);pair(mm,4*z,y,z,c);
  dot(0,y-z,2,c);dot(0,y+z,2,c);
}

public:
  Collection(Surface &s):surface(s),edition(1){}
  void render(int selected,int hh,int mm,int weekday,int dd,int battery){
    edition=(selected%15)+1;
    surface.fillScreen(0xffff);
  switch(edition){
  case 1:
    for(int i=-1;i<=1;i+=2){
      rect(i*32-30,-26,60,52,ink);
      pair(i<0?hh:mm,i*32,shift/2,8,bg);
      line(i*32-29,0,i*32+29,0,1,bg);
    }
    pair(dd,0,-45,4,ink);rect(-20,42,40,4,accent);break;
  case 2:
    clock_row(hh,mm,-19,8,ink);
    for(int i=0;i<7;i++){
      int day=(weekday+6)%7;
      int height=i<day?31:i==day?3+28*hh/24:2;
      height=1+height*frame/12;
      rect(-47+14*i,42-height,10,height,i==day?ink:accent);
      if(i==day)rect(-47+14*i,45,10,2,ink);
    }break;
  case 3:
    rect(-26,-55,3,110,accent);pair(dd,-42,0,4,accent);
    pair(hh,14+shift,-26,9,ink);pair(mm,14-shift,26,9,ink);break;
  case 4:
    for(int i=0;i<60;i++)spoke(i*60,i%5?63:58,66,1,i%5?ink:accent);
    for(int i=0;i<12;i++)spoke(mm*60-shift*90-i*15,51-i,57,1,accent);
    clock_row(hh,mm,0,7,ink);rect(-17,28,34,13,ink);rect(-15,30,30,9,bg);rect(17,31,3,7,ink);rect(-14,31,28*battery/100,7,accent);
    break;
  case 5:{
    int a=(hh*60+mm)*5/2-1800-shift*15;
    dot(0,0,63,ink);dot(0,0,61,bg);
    for(int j=0;j<180;j++)spoke(a+j*10,52,60,2,accent);
    dot(dx(a,56),dy(a,56),6,ink);dot(dx(a,56),dy(a,56),3,bg);
    pair(hh,0,-22,7,ink);pair(mm,0,22,7,accent);break;}
  case 6:
    pair(hh,0,-30,10,ink);pair(mm,0,30,10,accent);break;
  case 7:
    dot(0,22+mm/4,24,accent);
    for(int i=0;i<6;i++)line(-72,6+i*10,-15,54+i*5,2,ink);
    for(int i=0;i<6;i++)line(72,3+i*10,9,60+i*5,2,ink);
    rect(-72,49,144,36,bg);
    for(int i=0;i<3;i++){int x=i*12-shift-10;dot(x,42,3,bg);rect(x+2,37,2,7,bg);rect(x-2,44,2,6,bg);}
    clock_row(hh,mm,-24,7,ink);break;
  case 8:
    for(int i=-15;i<=15;i+=2)line(0,74,dx(i*60+shift*5,170),74+dy(i*60+shift*5,170),1,ink);
    dot(0,0,42,bg);dial(hh,mm);break;
  case 9:
    for(int i=-1;i<=1;i+=2){line(-51,33*i+12,51,33*i-12,2,accent);
      int x=i*29,y=i*49;line(x-6,y,x+6,y,1,ink);line(x,y-6,x,y+6,1,ink);}
    pair(hh,-31,7,7,ink);pair(mm,31,-7,7,accent);dot(-29+frame*5,-33+7-frame,2,ink);
    dot(0,-6,2,ink);dot(0,6,2,ink);break;
  case 10:
    for(int j=-7;j<=7;j++){int x=j*10;line(x-shift,-65,x-7-shift,-51,3,accent);line(x+shift,65,x+7+shift,51,3,ink);}
    line(-70,16,70,-16,2,accent);pair(hh,-15,-24,8,ink);pair(mm,15,24,8,accent);break;
  case 11:
    for(int i=-1;i<=1;i+=2){line(-54,54*i,54,-54*i,11,ink);line(-54,54*i,54,-54*i,7,bg);dot(-43,43*i,4,accent);dot(43,43*i,4,accent);}
    dot(0,36,16,accent);dot(0,36,14,bg);
    for(int i=0;i<3;i++){int a=i*1200+dx(frame*900,shift*55);line(0,36,dx(a,14),36+dy(a,14),2,accent);}
    dial(hh,mm);break;
  case 12:
    for(int i=-64;i<=64;i++){int a=i-mm*2+59;int y=dy(a*110,240/(12+abs(a)));dot(i,y,1,accent);}
    dot(mm*2-59-shift, -20,3,ink);
    pair(hh,0,-41,6,ink);pair(mm,0,41,6,accent);break;
  case 13:

    rect(-72,0,144,90,bg);

    dot(38,-35,13,accent);line(-72,0,72,0,2,ink);
    for(int i=-50;i<0;i++)line(i,0,i,abs(i+23)-24,1,ink);
    pair(hh,-10,-42,6,ink);pair(mm,22,32,7,ink);
    {int y=13+mm/2-shift/2;line(-49,y-5,-24,y,9,ink);dot(-35,y,3,bg);line(-46,y,-34,y+3,1,bg);line(-41,y,-43,y-14,3,ink);dot(-25,y-10,2,ink);}
    break;
  case 14:{
    for(int i=0;i<12;i++)spoke(i*300,63,67,2,ink);
    int a=mm*60-shift*60;spoke(a,0,51,3,accent);
    dot(0,0,30,bg);pair(hh,0,0,7,ink);
    int x=dx(a,48),y=dy(a,48);dot(x,y,16,accent);pair(mm,x,y,3,bg);break;}
  case 15:
    dot(0,15,21,accent);for(int i=0;i<4;i++)rect(-22,15+i*4,44,2,bg);
    for(int i=-3;i<=3;i++)line(i*5,34,i*22,87,1,ink);
    rect(-28,33,56,14,ink);rect(-25,35,50,10,bg);
    for(int i=-1;i<=1;i+=2){line(9*i,23,23*i,33,3,ink);dot(16*i,39,frame%4+1,accent);}
    line(-11,23,11,23,2,ink);clock_row(hh,mm,-23,7,ink);break;
  }
}

};
}
