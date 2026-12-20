#ifndef MPC_UI_H
#define MPC_UI_H
/* Original MPC PLAY UI helpers, LGPL-2.1-or-later. */
#include <SDL.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "bitmap_font.h"
#define MPC_W 1280
#define MPC_H 800
#define MPC_RGB(r,g,b) (0xff000000u|((uint32_t)(r)<<16)|((uint32_t)(g)<<8)|(uint32_t)(b))
typedef struct { SDL_Surface *s; SDL_Texture *tex; } MpcCanvas;
static int mpc_canvas_new(MpcCanvas *c, SDL_Renderer *ren){
 memset(c,0,sizeof(*c));c->s=SDL_CreateRGBSurfaceWithFormat(0,MPC_W,MPC_H,32,SDL_PIXELFORMAT_ARGB8888);
 if(!c->s)return 0;c->tex=SDL_CreateTexture(ren,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,MPC_W,MPC_H);
 if(!c->tex){SDL_FreeSurface(c->s);c->s=NULL;return 0;} SDL_SetTextureBlendMode(c->tex,SDL_BLENDMODE_BLEND);return 1;
}
static void mpc_canvas_free(MpcCanvas *c){if(c->tex)SDL_DestroyTexture(c->tex);if(c->s)SDL_FreeSurface(c->s);memset(c,0,sizeof(*c));}
static void mpc_rect(MpcCanvas*c,int x,int y,int w,int h,uint32_t color){SDL_Rect a={x,y,w,h};if(w>0&&h>0)SDL_FillRect(c->s,&a,color);}
static void mpc_clear(MpcCanvas*c,uint32_t color){SDL_FillRect(c->s,NULL,color);}
static unsigned mpc_utf8(const char **pp){const unsigned char*p=(const unsigned char*)*pp;unsigned c=*p++;if(c>=0xc2&&c<=0xdf&&(*p&0xc0)==0x80){c=((c&31)<<6)|(*p++&63);}else if(c>=0x80){while((*p&0xc0)==0x80)p++;c='?';}*pp=(const char*)p;return c<256&&(c>=32)&&(c<127||c>=160)?c:'?';}
static void mpc_text(MpcCanvas*c,int x,int y,const char*txt,int fs,uint32_t color,int maxright){
 if(!txt)return; if(fs<10)fs=10; const int H=(MPC_GH*fs+31)/32; const int W=(MPC_GW*fs+31)/32;
 while(*txt&&x<maxright){unsigned g=mpc_utf8(&txt);int adv=(mpc_font_width[g]*fs+31)/32;if(x+adv>maxright)break;
  for(int dy=0;dy<H;dy++){int yy=y+dy;if(yy<0||yy>=MPC_H)continue;int sy=dy*32/fs;if(sy>=MPC_GH)continue;uint32_t*row=(uint32_t*)((char*)c->s->pixels+yy*c->s->pitch);
   for(int dx=0;dx<W;dx++){int xx=x+dx;if(xx<0||xx>=MPC_W||xx>=maxright)continue;int sx=dx*32/fs;if(sx>=MPC_GW)continue;unsigned a=mpc_font_glyph[g][sy*MPC_GW+sx];if(!a)continue;uint32_t old=row[xx];if(a==255){row[xx]=color;continue;}unsigned r=(((color>>16)&255)*a+((old>>16)&255)*(255-a))/255;unsigned gr=(((color>>8)&255)*a+((old>>8)&255)*(255-a))/255;unsigned b=((color&255)*a+(old&255)*(255-a))/255;row[xx]=MPC_RGB(r,gr,b);}
  }x+=adv;
 }
}
static void mpc_button(MpcCanvas*c,int x,int y,int w,int h,const char*label,int active){mpc_rect(c,x,y,w,h,active?MPC_RGB(27,128,168):MPC_RGB(36,48,66));mpc_text(c,x+18,y+(h-40)/2,label,28,MPC_RGB(245,248,255),x+w-8);}
static int mpc_inside(int x,int y,int bx,int by,int w,int h){return x>=bx&&x<bx+w&&y>=by&&y<by+h;}
static int mpc_rotation(void){const char*p=getenv("MPC_PLAY_ROTATE");if(p&&!strcmp(p,"none"))return 0;if(p&&!strcmp(p,"clock"))return 90;return -90;}
static double mpc_scale(SDL_Renderer*r,int *ow,int *oh){SDL_GetRendererOutputSize(r,ow,oh);int rot=mpc_rotation();double a=(double)*ow/(rot?MPC_H:MPC_W),b=(double)*oh/(rot?MPC_W:MPC_H);return a<b?a:b;}
static void mpc_upload(MpcCanvas*c){SDL_UpdateTexture(c->tex,NULL,c->s->pixels,c->s->pitch);}
static void mpc_blit(MpcCanvas*c,SDL_Renderer*r){int ow,oh;double s=mpc_scale(r,&ow,&oh);int w=(int)round(MPC_W*s),h=(int)round(MPC_H*s);SDL_Rect dst={(ow-w)/2,(oh-h)/2,w,h};SDL_RenderCopyEx(r,c->tex,NULL,&dst,(double)mpc_rotation(),NULL,SDL_FLIP_NONE);}
/* Input arrives in screen-normalized coordinates. Touch may already be landscape, a config option. */
static void mpc_input_xy(SDL_Renderer*r,double nx,double ny,int touch,int*x,int*y){
 const char *m=getenv("MPC_PLAY_TOUCH_RAW");if(touch&&m&&!strcmp(m,"landscape")){*x=(int)(nx*MPC_W);*y=(int)(ny*MPC_H);return;}
 int ow,oh;double s=mpc_scale(r,&ow,&oh);int rot=mpc_rotation();if(s<=0){*x=*y=-1;return;}
 double px=(nx*ow-ow/2.0)/s,py=(ny*oh-oh/2.0)/s;if(rot<0){*x=(int)(MPC_W/2.0-py);*y=(int)(MPC_H/2.0+px);}else if(rot>0){*x=(int)(MPC_W/2.0+py);*y=(int)(MPC_H/2.0-px);}else{*x=(int)(MPC_W/2.0+px);*y=(int)(MPC_H/2.0+py);}
}
static void mpc_mouse_xy(SDL_Window*w,SDL_Renderer*r,int px,int py,int*x,int*y){int ww,hh;SDL_GetWindowSize(w,&ww,&hh);if(ww<1||hh<1){*x=*y=-1;return;}mpc_input_xy(r,(double)px/ww,(double)py/hh,0,x,y);}
#endif
