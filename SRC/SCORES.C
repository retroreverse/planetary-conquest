#include "pc.h"

/* add up the scores of ten ships at a time */
void scanplayers()
{
     int j;
     int k;
     struct vda *vda;
     int i;
     int kind;
     long people;

     vda=vdaptr;
     if (vda->index < 100) {
          for (i=vda->index;i < vda->index+10;i++) {
               if (i == 0) {
                    clearscreen();
                    prf("\33[2JScanning Galaxy...");
                    outprf(usrnum);
                    for (k=0;k <= nships;k++) {
                         vda->score[k].points=ships[k]->men;
                         vda->score[k].nplanets=0;
                         strcpy(vda->score[k].alias,ships[k]->alias);
                         strcpy(vda->score[k].userid,ships[k]->userid);
                    }
               }
               for (j=0;j < sectors[i].nplanets;j++) {
                    if (sectors[i].planets[j]->ownerid != -1L) {
                         kind=sectors[i].planets[j]->kind;
                         k=sectors[i].planets[j]->shipno;
                         people=sectors[i].planets[j]->men+sectors[i].planets[j]->workers[0]+sectors[i].planets[j]->workers[1]+sectors[i].planets[j]->workers[2]+sectors[i].planets[j]->workers[3]+sectors[i].planets[j]->workers[4]+sectors[i].planets[j]->soldiers;
                         vda->score[k].points+=people;
                         vda->score[k].nplanets++;
                         switch (kind) {
                         case 0:
                              vda->score[k].points+=100L;
                              break;
                         case 2:
                              vda->score[k].points+=250L;
                              break;
                         case 1:
                              vda->score[k].points+=500L;
                              break;
                         case 3:
                              vda->score[k].points+=1000L;
                              break;
                         }
                    }
               }
          }
     }
     else {
          showplayers();
          outprf(usrnum);
          vda->index=0;
          vda->count=0;
          usrptr->substt=ST_SCOREKEY;
     }
}

/* collect the score of one ship at a time; at the end, show them */
void scanships()
{
     struct vda *vda;

     vda=vdaptr;
     if (vda->index <= nships) {
          strcpy(vda->score[vda->index].alias,ships[vda->index]->alias);
          strcpy(vda->score[vda->index].userid,ships[vda->index]->userid);
          vda->score[vda->index].points=ships[vda->index]->shields;
          vda->score[vda->index].points+=25L*(long)ships[vda->index]->power;
          vda->score[vda->index].points+=1000L*(long)ships[vda->index]->weapon;
          vda->score[vda->index].points+=25L*(long)numholds(vda->index);
          vda->index++;
     }
     else {
          showships();
          vda->index=0;
          usrptr->substt=ST_SCOREKEY;
     }
}

/* show the best players */
void showplayers()
{
     int i;
     int nshown;
     struct vda *vda;
     int player;
     char buf[150];
     char total[20];
     char color[20];
     char nplanets[40];
     long points[MAXPLAYERS+1];
     int who[MAXPLAYERS+1];

     vda=vdaptr;
     clearscreen();
     for (i=0;i < nships+1;i++) {
          points[i+1]=vda->score[i].points;
          who[i+1]=i;
     }
     if (nships > 0) {
          sortscores(nships+1,points,who);
     }
     prf("\33[2J");
     sprintf(buf,"\33[1;13H\33[1;35mWinning requires holding \33[1;33m%d \33[1;35mplanets for \33[1;33m%d \33[1;35mdays",winplanets,windays);
     prf(buf);
     setmbk(pcmsg);
     prfmsg(TOPHDR);
     rstmbk();
     if (nships < 0) {
          prf("\33[1;37m\33[7;21HThere are no players in the game yet");
     }
     else {
          nshown=0;
          for (i=nships+1;i > 0;i--) {
               player=who[i];
               if (points[i] > 0L && ships[player]->playerid != 0L) {
                    sprintf(total,"%ld",points[i]);
                    if (vda->score[player].nplanets >= winplanets) {
                         sprintf(nplanets,"\33[0m(\33[1;5;31m%d\33[0m)  (\33[0;31m%d\33[0m)",vda->score[player].nplanets,ships[player]->daysheld);
                    }
                    else {
                         sprintf(nplanets,"\33[0m(\33[1;32m%d\33[0m)",vda->score[player].nplanets);
                    }
                    sprintf(color,"\33[0m\33[32m");
                    if (onsys(vda->score[player].userid)) {
                         if (instat(vda->score[player].userid,pcstate)) {
                              sprintf(buf,"\33[%d;1H\33[0;36m(\33[1mIn Game\33[0;36m)",nshown+5);
                         }
                         else {
                              sprintf(buf,"\33[%d;1H\33[0;37m(\33[1mOnline\33[0;37m)",nshown+5);
                         }
                         prf(buf);
                    }
                    sprintf(buf,"%s\33[%d;10H%2d. %-27s %14s  %5s\n",color,nshown+4,++nshown,vda->score[player].alias,total,nplanets);
                    prf(buf);
                    if (nshown >= 15) {
                         break;
                    }
               }
          }
     }
     setmbk(pcmsg);
     prfmsg(CONTINUE);
     rstmbk();
}

/* show the best ships */
void showships()
{
     int i;
     int nshown;
     struct vda *vda;
     int player;
     char buf[150];
     char total[20];
     char color[20];
     long points[MAXPLAYERS+1];
     int who[MAXPLAYERS+1];

     vda=vdaptr;
     clearscreen();
     for (i=0;i < nships+1;i++) {
          points[i+1]=vda->score[i].points;
          who[i+1]=i;
     }
     if (nships > 0) {
          sortscores(nships+1,points,who);
     }
     setmbk(pcmsg);
     prfmsg(BESTHDR);
     rstmbk();
     if (nships < 0) {
          prf("\33[1;37m\33[7;21HThere are no players in the game yet");
     }
     else {
          nshown=0;
          for (i=nships+1;i > 0;i--) {
               player=who[i];
               if (points[i] > 0L && ships[player]->playerid != 0L) {
                    sprintf(total,"%ld",points[i]);
                    if (i == 0) {
                         sprintf(color,"\33[1m\33[32m");
                    }
                    else {
                         sprintf(color,"\33[0m\33[32m");
                    }
                    sprintf(buf,"%s\33[%d;10H%2d. %-27s %14s\n",color,nshown+4,++nshown,vda->score[player].alias,total);
                    prf(buf);
                    if (ships[player]->destroyed != 0) {
                         sprintf(buf,"\33[%d;60H\33[0;37m(\33[1;31mDestroyed\33[0;37m)",nshown+4);
                         prf(buf);
                    }
                    if (nshown >= 15) {
                         break;
                    }
               }
          }
     }
     setmbk(pcmsg);
     prfmsg(CONTINUE);
     rstmbk();
     outprf(usrnum);
}

/* heap sort */
void sortscores(int n,long *score,int *who)
{
     int left;
     int j;
     int last;
     int i;
     long points;
     int player;

     left=(n>>1)+1;
     last=n;
     for (;;) {
          if (left > 1) {
               points=score[--left];
               player=who[left];
          }
          else {
               points=score[last];
               player=who[last];
               score[last]=score[1];
               who[last]=who[1];
               if (--last == 1) {
                    score[1]=points;
                    who[1]=player;
                    return;
               }
          }
          i=left;
          j=left<<1;
          while (j <= last) {
               if (j < last && score[j] < score[j+1]) {
                    j++;
               }
               if (points < score[j]) {
                    score[i]=score[j];
                    who[i]=who[j];
                    j+=(i=j);
               }
               else {
                    j=last+1;
               }
          }
          score[i]=points;
          who[i]=player;
     }
}

/* show the hall of honor */
void showhonor()
{
     int fd;
     int nshown;
     char buf[120];
     char date[26];
     struct winner rec;

     setmbk(pcmsg);
     prfmsg(HALLFAME);
     rstmbk();
     if (!access("W&WPCHF.REF",0)) {
          if ((fd=open("W&WPCHF.REF",O_RDONLY|O_BINARY)) == -1) {
               shocst("PC: FILE I/O ERROR","Can't open W&WPCHF.REF for reading");
          }
          else {
               nshown=0;
               do {
                    if (!read(fd,&rec,22)) {
                         break;
                    }
                    strcpy(date,ncdate(rec.date));
                    sprintf(buf,"\33[%d;12H\33[1;37;44m%s %s\33[0m",nshown+4,date,rec.name);
                    prf(buf);
                    nshown++;
               } while (nshown < 10);
               close(fd);
          }
     }
     else {
          prf("\33[8;19H\33[1;37;44mNobody has made it to the Hall of Honor yet.\33[0m");
     }
     outprf(usrnum);
}
