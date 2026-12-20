#ifndef MPC_REC_H
#define MPC_REC_H
/* Original MPC PLAY Cinema recorder, LGPL-2.1-or-later.
 * Single-producer (SDL PCM callback), single-consumer (writer thread).
 * No disk operations or waiting in the audio callback.
 */
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <limits.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#ifndef O_CLOEXEC
#define O_CLOEXEC 0
#endif
#define REC_CAP (4u*1024u*1024u)
#define REC_LIMIT (UINT32_MAX-65536u)
typedef struct {
    unsigned char ring[REC_CAP];
    atomic_uint_fast64_t wr,rd;
    atomic_int recording,producer,done,overflow;
    SDL_Thread *thread;
    int fd, rate, channels, align;
    int result; uint64_t bytes;
    char path[PATH_MAX], name[128], notice[256];
} MpcRecorder;
static MpcRecorder mpc_rec;
static void rec_le16(unsigned char *p,unsigned v){p[0]=v;p[1]=v>>8;}
static void rec_le32(unsigned char *p,uint32_t v){p[0]=v;p[1]=v>>8;p[2]=v>>16;p[3]=v>>24;}
static void rec_header(unsigned char *p,int rate,int channels,uint32_t size){
    memset(p,0,44);memcpy(p,"RIFF",4);rec_le32(p+4,size+36);memcpy(p+8,"WAVEfmt ",8);
    rec_le32(p+16,16);rec_le16(p+20,1);rec_le16(p+22,channels);rec_le32(p+24,rate);
    rec_le32(p+28,(uint32_t)(rate*channels*2));rec_le16(p+32,channels*2);rec_le16(p+34,16);
    memcpy(p+36,"data",4);rec_le32(p+40,size);
}
static size_t rec_write(int fd,const void *buf,size_t n){
    size_t off=0;while(off<n){ssize_t a=write(fd,(const char*)buf+off,n-off);if(a<0&&errno==EINTR)continue;if(a<=0)break;off+=(size_t)a;}return off;
}
static void rec_feed(const unsigned char *p,int n){
    if(n<=0||!p)return;
    /* Mark producer before checking recording, so stopping cannot miss an in-flight copy. */
    atomic_fetch_add(&mpc_rec.producer,1);
    if(atomic_load(&mpc_rec.recording)){
        uint64_t w=atomic_load(&mpc_rec.wr), r=atomic_load(&mpc_rec.rd);
        if((uint64_t)n>REC_CAP-(w-r)){atomic_store(&mpc_rec.overflow,1);atomic_store(&mpc_rec.recording,0);}
        else {size_t at=w%REC_CAP,first=(size_t)n;if(first>REC_CAP-at)first=REC_CAP-at;memcpy(mpc_rec.ring+at,p,first);
            if((size_t)n>first)memcpy(mpc_rec.ring,p+first,n-first);
            atomic_store(&mpc_rec.wr,w+n);}
    }
    atomic_fetch_sub(&mpc_rec.producer,1);
}
static int rec_writer(void *opaque){
    MpcRecorder *s=opaque;int err=0;unsigned char hdr[44];uint64_t total=0;
    for(;;){
        uint64_t r=atomic_load(&s->rd),w=atomic_load(&s->wr);size_t n=w-r;
        if(!n){if(!atomic_load(&s->recording)&&!atomic_load(&s->producer)&&atomic_load(&s->wr)==r)break;SDL_Delay(8);continue;}
        size_t at=r%REC_CAP;if(n>REC_CAP-at)n=REC_CAP-at;if(n>65536)n=65536;
        if(total+n>REC_LIMIT){n=(size_t)(REC_LIMIT-total);err=1;}
        size_t wrote=rec_write(s->fd,s->ring+at,n);total+=wrote;atomic_store(&s->rd,r+wrote);
        if(wrote<n||err){err=1;atomic_store(&s->recording,0);break;}
    }
    if(atomic_load(&s->overflow))err=1;
    atomic_store(&s->recording,0);while(atomic_load(&s->producer))SDL_Delay(1);
    total-=total%s->align;
    rec_header(hdr,s->rate,s->channels,(uint32_t)total);
    if(ftruncate(s->fd,(off_t)(44+total))<0||lseek(s->fd,0,SEEK_SET)<0||rec_write(s->fd,hdr,44)!=44||fsync(s->fd)<0)err=1;
    if(close(s->fd)<0)err=1;s->fd=-1;s->bytes=total;
    if(total==0){unlink(s->path);s->result=err?-1:0;snprintf(s->notice,sizeof s->notice,err?"Error al guardar el WAV":"Sin audio capturado");}
    else if(err){s->result=-1;snprintf(s->notice,sizeof s->notice,"WAV parcial: revisa %s",s->name);}
    else {s->result=1;snprintf(s->notice,sizeof s->notice,"Guardado: %s",s->name);}
    fprintf(stderr,"Cinema WAV %s: %llu bytes %s\n",s->result==1?"guardado":"finalizado",(unsigned long long)total,s->path);
    atomic_store(&s->done,1);return 0;
}
static int rec_start(int rate,int channels,const char*folder){
    MpcRecorder *s=&mpc_rec;
    if(s->thread)return 0;
    if(rate<8000||rate>192000||channels<1||channels>8){snprintf(s->notice,sizeof s->notice,"No hay audio compatible");return 0;}
    struct stat st;if(!folder||!*folder||folder[0]!='/'||stat(folder,&st)||!S_ISDIR(st.st_mode)){snprintf(s->notice,sizeof s->notice,"Elige Destino WAV en Peliculas");return 0;}
    time_t t=time(NULL);struct tm tm;localtime_r(&t,&tm);char stamp[32];strftime(stamp,sizeof stamp,"%Y%m%d_%H%M%S",&tm);
    s->fd=-1;
    for(int i=1;i<=999;i++){
        snprintf(s->name,sizeof s->name,"Cinema_%s_%03d.wav",stamp,i);
        int n=snprintf(s->path,sizeof s->path,"%s/%s",folder,s->name);
        if(n<0||(size_t)n>=sizeof s->path)break;
        s->fd=open(s->path,O_WRONLY|O_CREAT|O_EXCL|O_CLOEXEC,0664);
        if(s->fd>=0||errno!=EEXIST)break;
    }
    if(s->fd<0){snprintf(s->notice,sizeof s->notice,"No se pudo crear WAV en el destino");fprintf(stderr,"Cinema WAV: %s\n",strerror(errno));return 0;}
    (void)fcntl(s->fd,F_SETFD,FD_CLOEXEC);
    s->rate=rate;s->channels=channels;s->align=channels*2;s->bytes=0;s->result=0;
    unsigned char hdr[44];rec_header(hdr,rate,channels,0);
    if(rec_write(s->fd,hdr,44)!=44){close(s->fd);unlink(s->path);s->fd=-1;snprintf(s->notice,sizeof s->notice,"No se pudo escribir WAV");return 0;}
    atomic_store(&s->wr,0);atomic_store(&s->rd,0);atomic_store(&s->done,0);atomic_store(&s->overflow,0);atomic_store(&s->recording,1);
    s->thread=SDL_CreateThread(rec_writer,"CinemaWAV",s);
    if(!s->thread){atomic_store(&s->recording,0);close(s->fd);unlink(s->path);s->fd=-1;snprintf(s->notice,sizeof s->notice,"No se pudo iniciar captura");return 0;}
    fprintf(stderr,"Cinema REC %s %d Hz %d canales\n",s->path,rate,channels);
    return 1;
}
static int rec_active(void){return atomic_load(&mpc_rec.recording);}
static int rec_pending(void){return mpc_rec.thread!=NULL;}
static void rec_stop(void){atomic_store(&mpc_rec.recording,0);}
static int rec_poll(void){if(mpc_rec.thread&&atomic_load(&mpc_rec.done)){SDL_WaitThread(mpc_rec.thread,NULL);mpc_rec.thread=NULL;return 1;}return 0;}
static void rec_finish(void){rec_stop();if(mpc_rec.thread){SDL_WaitThread(mpc_rec.thread,NULL);mpc_rec.thread=NULL;}}
#endif
