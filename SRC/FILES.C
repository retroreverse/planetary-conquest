#include "pc.h"

/* save the starports */
void saveports()
{
     int fd;

     if ((fd=open("W&WPCSP.REF",O_RDWR|O_BINARY)) == -1) {
          shocst("ERROR - Can't save W&WPCSP.REF file","");
     }
     else {
          write(fd,ports,sizeof(ports));
          close(fd);
     }
}

/* save the solar systems and planets */
void savegalaxy()
{
     int i;
     int j;
     int fd;

     if ((j=open("W&WPCSS.REF",O_RDWR|O_BINARY)) == -1) {
          shocst("ERROR - Can't open the W&WPCSS.REF for saving","");
     }
     else {
          write(j,sectors,100*sizeof(struct sector));
          close(j);
     }
     if ((fd=open("W&WPCPL.REF",O_RDWR|O_BINARY)) == -1) {
          shocst("ERROR - Can't open the W&WPCPL.REF for saving","");
     }
     for (j=0;j < 100;j++) {
          for (i=0;i < sectors[j].nplanets;i++) {
               write(fd,sectors[j].planets[i],sizeof(struct planet));
          }
     }
     close(fd);
}

/* load the solar systems and planets */
void loadgalaxy()
{
     int j;
     int sunfd;
     int planfd;
     int i;

     if ((sunfd=open("W&WPCSS.REF",O_RDWR|O_BINARY)) == -1) {
          shocst("ERROR - Can't open the W&WPCSS.REF","");
     }
     else {
          sectors=alcmem(100*sizeof(struct sector));
          memset(galmap,0,sizeof(struct map));
          read(sunfd,sectors,100*sizeof(struct sector));
          close(sunfd);
     }
     if ((planfd=open("W&WPCPL.REF",O_RDWR|O_BINARY)) == -1) {
          shocst("ERROR - Can't open the W&WPCPL.REF","");
     }
     for (j=0;j < 100;j++) {
          for (i=0;i < sectors[j].nplanets;i++) {
               sectors[j].planets[i]=alcmem(sizeof(struct planet));
               read(planfd,sectors[j].planets[i],sizeof(struct planet));
          }
     }
     close(planfd);
}

/* save the invasions under way */
void saveinvasions()
{
     int fd;
     int i;
     struct invasion *inv;
     char buf[80];

     inv=invtail;
     unlink("W&WPCINV.REF");
     if ((fd=open("W&WPCINV.REF",O_CREAT|O_TRUNC|O_BINARY,S_IREAD|S_IWRITE)) == -1) {
          shocst("ERROR - Can't save W&WPCINV.REF file","");
     }
     else {
          for (i=0;i < ninvobj;i++) {
               if (inv == NULL) {
                    shocst("PC: Ack!! Can't write all Inv Objects","");
               }
               else {
                    write(fd,inv,81);
                    inv=inv->next;
               }
          }
          sprintf(buf,"Saved %d Invasion Objects",ninvobj);
          shocst("PC: INVASIONS SAVED",buf);
          close(fd);
     }
}

/* load the invasions that were under way */
void loadinvasions()
{
     int fd;
     struct invasion *inv;
     char first;
     char done;
     int nread;
     char buf[80];
     struct invasion rec;

     done=0;
     if (!access("W&WPCINV.REF",0)) {
          if ((fd=open("W&WPCINV.REF",O_RDWR|O_BINARY)) == -1) {
               shocst("ERROR - Can't open for loading W&WPCINV.REF file","");
          }
          else {
               while (!done) {
                    inv=invtail;
                    nread=read(fd,&rec,sizeof(struct invasion));
                    if (nread < sizeof(struct invasion)) {
                         done=1;
                    }
                    else {
                         if (invtail == NULL) {
                              first=1;
                         }
                         invtail=(struct invasion *)alcmem(sizeof(struct invasion));
                         if (first) {
                              invtail->next=NULL;
                              invtail->prev=NULL;
                              invlist=invtail;
                              first=0;
                         }
                         else {
                              invtail->next=inv;
                              invtail->next->prev=invtail;
                         }
                         invtail->prev=NULL;
                         strcpy(invtail->alias,rec.alias);
                         strcpy(invtail->userid,rec.userid);
                         invtail->troops=rec.troops;
                         invtail->playerid=rec.playerid;
                         invtail->shipno=rec.shipno;
                         invtail->sector=rec.sector;
                         invtail->planet=rec.planet;
                         ninvobj++;
                    }
               }
               close(fd);
          }
          sprintf(buf,"Loaded %d invasions",ninvobj);
          shocst("PC: INVASIONS LOADED",buf);
     }
     else {
          shocst("PC: NO INVASIONS TO LOAD","");
     }
}

/* add a news item for a player, or for all (-1) */
void addnews(long playerid,char *text)
{
     struct news rec;

     setbtv(newsbtv);
     time(&rec.time);
     rec.playerid=playerid;
     rec.ntime=now();
     rec.date=today();
     strcpy(rec.text,text);
     insbtv(&rec);
     rstbtv();
}

/* show a page of news, newer or older */
char shownews(long playerid,int dir)
{
     int nshown;
     int i;
     char more;
     char done;
     struct vda *vda;
     struct news rec;
     char buf[140];
     char when[12];

     vda=vdaptr;
     setbtv(newsbtv);
     done=0;
     nshown=0;
     for (i=0;i <= 16;i++) {
          prf("\33[%d;1H\33[K",i);
     }
     if (dir == 0 && vda->atstart != 0) {
          more=qgtbtv(&vda->newspos,0);
     }
     else if (dir == 1 && vda->atend != 0) {
          more=qltbtv(&vda->newspos,0);
     }
     else {
          return(1);
     }
     while (more != 0 && !done) {
          gcrbtv(&rec,0);
          vda->newspos=rec.time;
          if (rec.playerid == playerid) {
               strcpy(when,nctime(rec.ntime));
               when[5]=0;
               if (dir == 0) {
                    sprintf(buf,"\33[%d;1H\33[0;36m%d:%s: %-69s",nshown+1,rec.date&31,when,rec.text);
               }
               else {
                    sprintf(buf,"\33[%d;1H\33[0;36m%d:%s: %-69s",16-nshown,rec.date&31,when,rec.text);
               }
               prf(buf);
               nshown++;
          }
          if (dir == 0) {
               more=qnxbtv();
          }
          else {
               more=qprbtv();
          }
          if (nshown > 15) {
               setmbk(pcmsg);
               if (dir == 0) {
                    vda->atend=1;
                    if (vda->atstart != 0 && more != 0) {
                         prfmsg(NXPRCOM);
                    }
                    else {
                         prfmsg(PREVCOM);
                    }
               }
               else {
                    vda->atstart=1;
                    if (vda->atend != 0 && more != 0) {
                         prfmsg(NXPRCOM);
                    }
                    else {
                         prfmsg(PREVCOM);
                    }
               }
               rstmbk();
               done=1;
          }
     }
     rstbtv();
     if (nshown <= 15) {
          setmbk(pcmsg);
          if (dir == 0) {
               vda->atstart=0;
               if (vda->atend != 0) {
                    prfmsg(PREVCOM);
               }
               else {
                    prfmsg(EXITCOM);
               }
          }
          else if (dir == 1) {
               vda->atend=0;
               if (vda->atstart != 0) {
                    prfmsg(NEXTCOM);
               }
               else {
                    prfmsg(EXITCOM);
               }
          }
          rstmbk();
     }
     outprf(usrnum);
     return(!more);
}

/* the time in ticks of btuhrt() */
long ticks()
{
#ifdef GCWINNT
     return(hrtval());
#else
     long now;

     dsairp();
     now=btuhrt;
     enairp();
     return(now);
#endif
}

/* copy a file */
void copyfile(char *from,char *to)
{
     int fdin;
     int fdout;
     char *buf;
     int nbytes;

     buf=alcmem(20000);
     fdin=open(from,O_RDWR|O_BINARY);
     fdout=open(to,O_CREAT|O_BINARY,S_IREAD|S_IWRITE);
     nbytes=read(fdin,buf,20000);
     write(fdout,buf,nbytes);
     close(fdin);
     close(fdout);
     free(buf);
}

/* save the solar systems only */
void savesystems()
{
     int fd;

     if ((fd=open("W&WPCSS.REF",O_RDWR|O_BINARY)) == -1) {
          shocst("ERROR - Can't open the W&WPCSS.REF for saving","");
     }
     else {
          write(fd,sectors,100*sizeof(struct sector));
          close(fd);
     }
}

/* save the planets of one solar system, the next one at each call */
void saveplanets()
{
     int fd;
     int i;

     if ((fd=open("W&WPCPL.REF",O_RDWR|O_BINARY)) == -1) {
          shocst("ERROR - Can't open the W&WPCPL.REF for saving","");
     }
     for (i=0;i < sectors[savesector].nplanets;i++) {
          write(fd,sectors[savesector].planets[i],sizeof(struct planet));
          dbgprintf("Saving ss:%d, pl:%d",savesector,i);
     }
     close(fd);
     savesector++;
     if (savesector >= 100) {
          savesector=0;
          rtkick(savehours*3600,savetimer);
     }
     else {
          rtkick(6,savetimer);
     }
}

/* save the player's record and ship */
void saveuser()
{
     struct vda *vda;

     vda=vdaptr;
     setbtv(plrbtv);
     if (acqbtv(NULL,vda->userid,0)) {
          updbtv(vda);
     }
     rstbtv();
     setbtv(shpbtv);
     if (acqbtv(NULL,&vda->shipno,1)) {
          updbtv(ships[vda->shipno]);
     }
     else {
          shocst("PC: BTV ERROR","acqbtv error in SaveUserAndShip");
     }
     rstbtv();
}

/* add a winner to the hall of honor */
void addwinner(struct winner *winner)
{
     int fd;

     if (!access("W&WPCHF.REF",0)) {
          if ((fd=open("W&WPCHF.REF",O_RDWR|O_APPEND|O_BINARY)) == -1) {
               shocst("PC: FILE I/O ERROR","Can't open W&WPCHF.REF for saving");
          }
          write(fd,winner,22);
          close(fd);
     }
     else {
          if ((fd=open("W&WPCHF.REF",O_RDWR|O_CREAT|O_BINARY,S_IREAD|S_IWRITE)) == -1) {
               shocst("PC: FILE I/O ERROR","Can't create W&WPCHF.REF");
          }
          write(fd,winner,22);
          close(fd);
     }
}
