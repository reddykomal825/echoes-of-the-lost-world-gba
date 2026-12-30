#include <stdint.h>

static volatile uint16_t* const DISPCNT = reinterpret_cast<volatile uint16_t*>(0x04000000);
static volatile uint16_t* const VCOUNT = reinterpret_cast<volatile uint16_t*>(0x04000006);
static volatile uint16_t* const KEYINPUT = reinterpret_cast<volatile uint16_t*>(0x04000130);
static volatile uint16_t* const VRAM = reinterpret_cast<volatile uint16_t*>(0x06000000);
static constexpr int W=240, H=160;
static constexpr uint16_t MODE3=0x0403;
static constexpr uint16_t A=1, B=2, SELECT=4, START=8, RIGHT=16, LEFT=32, UP=64, DOWN=128, R=256, L=512;
static constexpr uint16_t C(uint8_t r,uint8_t g,uint8_t b){return (r&31)|((g&31)<<5)|((b&31)<<10);}
static inline uint16_t keys(){return static_cast<uint16_t>(~(*KEYINPUT))&0x03ff;}
static void wait_vblank(){while(*VCOUNT>=160){} while(*VCOUNT<160){}}
static void clear(uint16_t c){for(int i=0;i<W*H;i++) VRAM[i]=c;}
static void pixel(int x,int y,uint16_t c){if(x>=0&&x<W&&y>=0&&y<H) VRAM[y*W+x]=c;}
static void rect(int x,int y,int w,int h,uint16_t c){
 if(x<0){w+=x;x=0;} if(y<0){h+=y;y=0;} if(x+w>W)w=W-x; if(y+h>H)h=H-y;
 if(w<=0||h<=0)return; for(int j=0;j<h;j++){volatile uint16_t* p=VRAM+(y+j)*W+x;for(int i=0;i<w;i++)p[i]=c;}
}
static const uint8_t font[38][5]={
 {0x7e,0x11,0x11,0x11,0x7e},{0x7f,0x49,0x49,0x49,0x36},{0x3e,0x41,0x41,0x41,0x22},{0x7f,0x41,0x41,0x22,0x1c},{0x7f,0x49,0x49,0x49,0x41},{0x7f,0x09,0x09,0x09,0x01},{0x3e,0x41,0x49,0x49,0x7a},{0x7f,0x08,0x08,0x08,0x7f},{0x00,0x41,0x7f,0x41,0x00},{0x20,0x40,0x41,0x3f,0x01},{0x7f,0x08,0x14,0x22,0x41},{0x7f,0x40,0x40,0x40,0x40},{0x7f,0x02,0x0c,0x02,0x7f},{0x7f,0x04,0x08,0x10,0x7f},{0x3e,0x41,0x41,0x41,0x3e},{0x7f,0x09,0x09,0x09,0x06},{0x3e,0x41,0x51,0x21,0x5e},{0x7f,0x09,0x19,0x29,0x46},{0x46,0x49,0x49,0x49,0x31},{0x01,0x01,0x7f,0x01,0x01},{0x3f,0x40,0x40,0x40,0x3f},{0x1f,0x20,0x40,0x20,0x1f},{0x3f,0x40,0x38,0x40,0x3f},{0x63,0x14,0x08,0x14,0x63},{0x07,0x08,0x70,0x08,0x07},{0x61,0x51,0x49,0x45,0x43},
 {0x3e,0x51,0x49,0x45,0x3e},{0x00,0x42,0x7f,0x40,0x00},{0x62,0x51,0x49,0x49,0x46},{0x22,0x49,0x49,0x49,0x36},{0x18,0x14,0x12,0x7f,0x10},{0x2f,0x49,0x49,0x49,0x31},{0x3e,0x49,0x49,0x49,0x32},{0x01,0x71,0x09,0x05,0x03},{0x36,0x49,0x49,0x49,0x36},{0x26,0x49,0x49,0x49,0x3e},{0x00,0x00,0x00,0x00,0x00},{0x00,0x06,0x09,0x09,0x06}
};
static int glyph(char c){if(c>='A'&&c<='Z')return c-'A';if(c>='0'&&c<='9')return 26+c-'0';if(c=='.')return 36;if(c==':')return 37;return 36;}
static void text(int x,int y,const char* s,uint16_t color,int scale=1){while(*s){if(*s==' '){x+=4*scale;s++;continue;}int g=glyph(*s++);for(int col=0;col<5;col++)for(int row=0;row<7;row++)if(font[g][col]&(1<<row))rect(x+col*scale,y+row*scale,scale,scale,color);x+=6*scale;}}
static int dist2(int x1,int y1,int x2,int y2){int dx=x1-x2,dy=y1-y2;return dx*dx+dy*dy;}
static int clampi(int v,int lo,int hi){return v<lo?lo:(v>hi?hi:v);}

enum Scene{TITLE,FOREST};
static int px=110,py=105,hp=5,xp=0,shards=0,slimeHp=3,slimeX=183,slimeY=91;
static bool echo=false,dialogue=false,stoneFound=false,guideTalked=false,slimeAlive=true;
static int dialogPage=0,attackFlash=0,echoTicks=0;
static Scene scene=TITLE;

static void hud(){
 rect(0,0,240,17,C(2,5,7)); text(5,5,"AREN",C(27,27,22));
 for(int i=0;i<5;i++)rect(42+i*7,5,5,6,i<hp?C(29,5,6):C(9,8,8));
 text(91,5,"ECHO",echo?C(27,24,8):C(12,14,15));
 rect(124,5,35,6,C(4,10,10));rect(125,6,xp>0?clampi(xp,0,33):1,4,C(8,22,19));
 text(171,5,"CRYSTAL",C(18,23,29));text(222,5,shards? "1":"0",C(30,25,8));
}
static void tree(int x,int y){rect(x,y+8,5,12,C(12,8,5));rect(x-5,y,15,13,C(3,12,7));rect(x-2,y-4,9,9,C(5,19,10));}
static void player(){
 rect(px+2,py,8,4,C(18,12,7));rect(px,py+4,12,9,C(8,15,27));rect(px+2,py+5,8,5,C(25,19,12));rect(px+1,py+13,4,3,C(12,8,6));rect(px+7,py+13,4,3,C(12,8,6));
}
static void drawForest(){
 clear(C(5,15,9));rect(0,17,240,143,C(7,20,11));
 // distant canopy and layered ground
 for(int i=0;i<11;i++){tree(8+i*23,24);tree(8+i*23,126);}
 rect(0,77,240,23,C(16,18,16));rect(34,50,24,48,C(16,18,16));rect(151,91,34,39,C(16,18,16));
 for(int i=0;i<12;i++)rect(8+i*19,84+(i%3)*3,7,2,C(22,22,18));
 // ancient memory shrine
 rect(68,45,22,22,C(12,12,15));rect(73,40,12,5,C(18,18,19));rect(75,49,8,12,echo?C(29,26,10):C(17,17,18));
 if(echo){rect(62,38,34,2,C(24,22,8));rect(62,70,34,2,C(24,22,8));rect(62,40,2,30,C(24,22,8));rect(94,40,2,30,C(24,22,8));}
 // guide NPC
 rect(168,76,11,14,C(17,10,7));rect(170,72,7,6,C(25,18,12));rect(170,83,7,5,C(8,18,25));
 // slime enemy
 if(slimeAlive){rect(slimeX,slimeY+5,14,9,C(4,20,14));rect(slimeX+2,slimeY+2,10,7,C(7,28,18));pixel(slimeX+4,slimeY+5,C(31,31,28));pixel(slimeX+10,slimeY+5,C(31,31,28));}
 // echo bridge marker / memory motes
 if(echo){rect(112,68,17,3,C(21,22,11));rect(119,63,3,13,C(25,24,12));pixel(112,62,C(30,29,15));pixel(132,74,C(30,29,15));}
 player();hud();
 if(dialogue){
  rect(7,111,226,44,C(2,5,11));rect(9,113,222,40,C(12,15,19));
  if(dialogPage==0){text(15,119,"ELDER ROWAN",C(29,25,13));text(15,132,"THE FOREST REMEMBERS",C(25,26,24));text(15,143,"PRESS A",C(18,24,28));}
  else if(dialogPage==1){text(15,119,"FIND THE OLD SHRINE",C(29,25,13));text(15,132,"AND AWAKEN ITS ECHO",C(25,26,24));text(15,143,"PRESS A",C(18,24,28));}
  else {text(15,119,"THE KINGDOM IS FADING",C(29,25,13));text(15,132,"TRUST WHAT YOU REMEMBER",C(25,26,24));text(15,143,"PRESS A",C(18,24,28));}
 }else{
  if(dist2(px,py,173,82)<34*34||dist2(px,py,79,55)<30*30){rect(72,143,96,12,C(2,5,10));text(81,146,"A INTERACT",C(25,25,21));}
  else {rect(4,145,94,10,C(2,7,8));text(8,147,"R ATTACK",C(18,21,19));}
 }
}
static void drawTitle(){
 clear(C(2,6,14));rect(18,23,204,2,C(9,20,24));text(24,39,"ECHOES OF THE",C(25,26,22),2);text(24,57,"LOST WORLD",C(26,23,12),2);
 text(46,82,"THE LAST MEMORY",C(17,23,27));for(int i=0;i<7;i++){int x=39+i*24;rect(x,103,9,15,C(8+i*2,17,8+i*2));rect(x+2,99,5,4,C(22,22,16));}
 text(54,132,"PRESS START",C(28,27,19));text(68,145,"A NEW MEMORY",C(13,18,20));
}
int main(){
 *DISPCNT=MODE3;drawTitle();uint16_t prev=0;int frame=0;
 while(true){
  wait_vblank();uint16_t k=keys(),p=k&static_cast<uint16_t>(~prev);prev=k;frame++;
  if(scene==TITLE){if(p&(START|A)){scene=FOREST;drawForest();}continue;}
  if(dialogue){if(p&A){dialogPage++;if(dialogPage>2){dialogue=false;guideTalked=true;}}drawForest();continue;}
  int nx=px,ny=py;if(k&LEFT)nx-=2;if(k&RIGHT)nx+=2;if(k&UP)ny-=2;if(k&DOWN)ny+=2;
  nx=clampi(nx,3,225);ny=clampi(ny,19,126);
  bool blocked=(nx<23&&ny<62)||(nx>198&&ny<55)||(nx<18&&ny>108);
  if(!blocked){px=nx;py=ny;}
  if(p&B){echo=!echo;echoTicks=90;}
  if(echoTicks>0)echoTicks--;else if(echo)echo=false;
  if(p&A){
   if(dist2(px,py,173,82)<34*34){dialogue=true;dialogPage=0;}
   else if(dist2(px,py,79,55)<30*30){if(!stoneFound){stoneFound=true;shards=1;xp+=10;}echo=true;echoTicks=120;}
  }
  if((k&R)&&slimeAlive&&dist2(px,py,slimeX,slimeY)<38*38&&frame%12==0){slimeHp--;attackFlash=4;if(slimeHp<=0){slimeAlive=false;xp+=25;}}
  if(slimeAlive&&frame%45==0){if(slimeX>px)slimeX--;else slimeX++;if(slimeY>py)slimeY--;else slimeY++;}
  if(slimeAlive&&dist2(px,py,slimeX,slimeY)<17*17&&frame%50==0){if(hp>0)hp--;}
  if(hp==0){hp=5;px=110;py=105;slimeHp=3;slimeAlive=true;}
  if(p&START){scene=TITLE;drawTitle();continue;}
  drawForest();
 }
}
