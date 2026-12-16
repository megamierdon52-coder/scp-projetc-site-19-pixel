#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspctrl.h>
#include <pspgu.h>
#include <pspgum.h>
#include <string.h>

PSP_MODULE_INFO("SCP Pixel Breach", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define W 480
#define H 272
#define BW 512
#define BH 272
#define C(r,g,b) (0xFF000000u | ((b)<<16) | ((g)<<8) | (r))

static unsigned int list[262144] __attribute__((aligned(64)));
static int px=75, py=140, ex=390, ey=140, hp=3, key=0, win=0;
static unsigned int old=0;

static void box(int x,int y,int w,int h,unsigned int color){
  typedef struct { short x,y,z; } V;
  V *v=(V*)sceGuGetMemory(2*sizeof(V)); if(!v)return;
  v[0].x=x;v[0].y=y;v[0].z=0;v[1].x=x+w;v[1].y=y+h;v[1].z=0;
  sceGuColor(color); sceGuDrawArray(GU_SPRITES,GU_VERTEX_16BIT|GU_TRANSFORM_2D,2,0,v);
}
static void frame(void){
  sceGuStart(GU_DIRECT,list); sceGuClearColor(C(8,13,18)); sceGuClear(GU_COLOR_BUFFER_BIT);
}
static void finish(void){sceGuFinish();sceGuSync(0,0);sceDisplayWaitVblankStart();sceGuSwapBuffers();}
static int pressed(unsigned int b,unsigned int m){return (b&m)&&!(old&m);}
static void init(void){
  sceGuInit(); sceGuStart(GU_DIRECT,list);
  sceGuDrawBuffer(GU_PSM_8888,guGetStaticVramBuffer(BW,BH,GU_PSM_8888),BW);
  sceGuDispBuffer(W,H,guGetStaticVramBuffer(BW,BH,GU_PSM_8888),BW);
  sceGuOffset(2048-W/2,2048-H/2); sceGuViewport(2048,2048,W,H);
  sceGuScissor(0,0,W,H); sceGuEnable(GU_SCISSOR_TEST);
  sceGuDisable(GU_DEPTH_TEST); sceGuFinish(); sceGuDisplay(GU_TRUE);
}
int main(void){
  SceCtrlData pad; int menu=1, tick=0;
  sceCtrlSetSamplingCycle(0); sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
  init();
  while(1){
    sceCtrlReadBufferPositive(&pad,1);
    if(pressed(pad.Buttons,PSP_CTRL_START)) menu=!menu;
    if(menu){
      frame(); box(24,22,432,228,C(20,27,34)); box(24,22,432,4,C(198,145,68));
      box(48,62,384,2,C(90,100,108)); box(48,92,384,26,C(50,61,69));
      box(58,101,9,9,C(210,170,98)); box(80,99,230,12,C(235,195,120));
      box(48,145,384,54,C(31,43,50)); box(60,158,140,6,C(175,185,190));
      box(60,177,260,5,C(115,130,140)); box(48,216,384,2,C(70,80,88));
      box(48,231,250,4,C(125,135,145)); finish();
      if(pressed(pad.Buttons,PSP_CTRL_CROSS)){menu=0;px=75;py=140;ex=390;ey=140;hp=3;key=0;win=0;}
    } else {
      if(!win && hp>0){
        if(pad.Buttons&PSP_CTRL_LEFT)px-=2; if(pad.Buttons&PSP_CTRL_RIGHT)px+=2;
        if(pad.Buttons&PSP_CTRL_UP)py-=2; if(pad.Buttons&PSP_CTRL_DOWN)py+=2;
        if(px<35)px=35;if(px>445)px=445;if(py<45)py=45;if(py>235)py=235;
        if(!key && px>245 && px<275 && py>105 && py<155)key=1;
        if(key && px>410 && py>195)win=1;
        if(++tick>8){tick=0;if(ex>px)ex--;else if(ex<px)ex++;if(ey>py)ey--;else if(ey<py)ey++;}
        if(ex>px-9&&ex<px+9&&ey>py-9&&ey<py+9){hp--;px=75;py=140;}
      }
      frame();
      box(24,35,432,210,C(29,38,43));
      box(36,47,408,186,C(15,25,30));
      box(36,47,408,8,C(65,76,81)); box(36,225,408,8,C(65,76,81));
      box(36,47,8,186,C(65,76,81)); box(436,47,8,186,C(65,76,81));
      box(180,47,8,65,C(65,76,81)); box(180,155,8,78,C(65,76,81));
      box(285,100,8,133,C(65,76,81)); box(285,100,70,8,C(65,76,81));
      box(245,120,18,18,C(210,170,75)); box(px-5,py-5,10,10,C(90,190,130));
      box(ex-7,ey-7,14,14,C(185,65,60));
      box(36,12,90,5,C(190,65,60)); box(36,20,hp*25,5,C(70,190,110));
      if(key)box(145,12,25,8,C(220,185,85));
      if(win){box(110,115,260,45,C(45,110,75));box(140,135,200,5,C(220,235,220));}
      if(hp<=0){box(110,115,260,45,C(130,40,35));box(140,135,200,5,C(240,210,200));}
      finish();
      if((win||hp<=0)&&pressed(pad.Buttons,PSP_CTRL_CROSS))menu=1;
    }
    old=pad.Buttons;
  }
  sceGuTerm(); sceKernelExitGame(); return 0;
}
