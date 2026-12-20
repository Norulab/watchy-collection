#include "../src/collection.h"
#include <cstdio>
#include <cassert>
struct LCD{
  unsigned char px[200][200];
  void fillScreen(int c){for(auto &row:px)for(auto &el:row)el=c?255:0;}
  void put(int x,int y,int c){if(x>=0&&y>=0&&x<200&&y<200)px[y][x]=c?255:0;}
  void fillRect(int x,int y,int w,int h,int c){
    for(int i=0;i<w;i++)for(int j=0;j<h;j++)put(x+i,y+j,c);
  }
  void fillCircle(int x,int y,int r,int c){
    for(int i=-r;i<=r;i++)for(int j=-r;j<=r;j++)if(i*i+j*j<=r*r)put(x+i,y+j,c);
  }
  void drawLine(int x,int y,int a,int b,int c){
    int n=abs(a-x)+abs(b-y)+1;
    for(int i=0;i<=n;++i)put(x+(a-x)*i/n,y+(b-y)*i/n,c);
  }
};
int main(){
 LCD lcd;
 norulab::Collection<LCD> face(lcd);
 for(int i=0;i<15;i++){
   assert(norulab::move(i,true)==(i+1)%15);
   assert(norulab::move(i,false)==(i+14)%15);
   for(int t=0;t<1440;t++){
     face.render(i,t/60,t%60,t%7,t%31+1,t%101);
     int black=0;for(auto &row:lcd.px)for(auto el:row)black+=el==0;
     assert(black>500 && black<36000);
   }
   face.render(i,10,8,2,20,76);
   fwrite(lcd.px,1,40000,stdout);
 }
}
