#include <SDL.h>
#include "mpc_rec.h"
int main(int argc,char**argv){
    if(argc!=2)return 10;
    if(SDL_Init(SDL_INIT_TIMER)<0)return 11;
    if(!rec_start(48000,2,argv[1]))return 12;
    int16_t block[9600];for(int i=0;i<9600;i++)block[i]=(int16_t)((i*203)%24000-12000);
    for(int k=0;k<8;k++){rec_feed((const unsigned char*)block,sizeof block);SDL_Delay(3);}
    rec_stop();
    for(int i=0;i<1000&&rec_pending();i++){if(rec_poll())break;SDL_Delay(5);}
    if(rec_pending()||mpc_rec.result!=1||mpc_rec.bytes!=sizeof(block)*8)return 13;
    fprintf(stderr,"First %s\n",mpc_rec.notice);
    if(!rec_start(44100,1,argv[1]))return 14;
    rec_feed((const unsigned char*)block,sizeof block);rec_stop();rec_finish();
    if(mpc_rec.result!=1||mpc_rec.bytes!=sizeof block)return 15;
    fprintf(stderr,"Second %s\n",mpc_rec.notice);SDL_Quit();return 0;
}
