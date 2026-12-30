#include "pc.h"

/* move one ship that is on its way to another place in the galaxy */
void shiptimer()
{
     char found;
     int destx;
     int saveoth;
     int x;
     int y;
     int desty;
     int i;
     int sectno;
     long now;
     char lead[20];
     int sx;
     int sy;
     int tries;

     time(&now);
     found=0;
     if (nships > -1) {
          for (i=0;i < 50;i++) {
               if (!ships[turnship]->visible && !ships[turnship]->docked) {
                    found=1;
               }
               else if (turnship < nships) {
                    turnship++;
               }
               else {
                    turnship=0;
               }
               if (found != 0) {
                    break;
               }
          }
          if (!ships[turnship]->visible && !ships[turnship]->docked) {
               if (now-ships[turnship]->lastmove >= 30L && ships[turnship]->fuel >= 250) {
                    ships[turnship]->redraw=1;
                    ships[turnship]->fuel-=250;
                    x=ships[turnship]->oldx=ships[turnship]->galx;
                    y=ships[turnship]->oldy=ships[turnship]->galy;
                    destx=ships[turnship]->destx;
                    desty=ships[turnship]->desty;
                    time(&ships[turnship]->lastmove);
                    if (abs(x-destx) > abs(y-desty)) {
                         if (x > destx) {
                              ships[turnship]->galx--;
                         }
                         else {
                              ships[turnship]->galx++;
                         }
                    }
                    else if (abs(y-desty) > abs(x-destx)) {
                         if (y > desty) {
                              ships[turnship]->galy--;
                         }
                         else {
                              ships[turnship]->galy++;
                         }
                    }
                    else {
                         if (x > destx && y > desty) {
                              ships[turnship]->galx--;
                              ships[turnship]->galy--;
                         }
                         if (x < destx && y < desty) {
                              ships[turnship]->galx++;
                              ships[turnship]->galy++;
                         }
                         if (x < destx && y > desty) {
                              ships[turnship]->galx++;
                              ships[turnship]->galy--;
                         }
                         if (x > destx && y < desty) {
                              ships[turnship]->galx--;
                              ships[turnship]->galy++;
                         }
                    }
               }
               if (ships[turnship]->galx == destx && ships[turnship]->galy == desty) {
                    if ((galmap[destx][desty]&15) == 15) {
                         ships[turnship]->docked=1;
                         ships[turnship]->port=(galmap[destx][desty]&240)/16;
                         if (!ships[turnship]->defended) {
                              tries=0;
                              do {
                                   i=random(25);
                                   if (portmap[ships[turnship]->port]->cell[i][0] == 0) {
                                        break;
                                   }
                                   tries++;
                              } while (tries < 10);
                              ships[turnship]->x=i;
                              ships[turnship]->y=0;
                         }
                         sx=ships[turnship]->x;
                         sy=ships[turnship]->y;
                         portmap[ships[turnship]->port]->cell[sx][sy]=SHIPCHR;
                    }
                    else {
                         ships[turnship]->visible=1;
                         ships[turnship]->sector=galmap[destx][desty]/16;
                         ships[turnship]->moved=1;
                         sectno=ships[turnship]->sector;
                         tries=0;
                         do {
                              i=random(40);
                              if (sysmap[sectno]->cell[i][0] == 0) {
                                   break;
                              }
                              tries++;
                         } while (tries < 10);
                         ships[turnship]->x=i;
                         ships[turnship]->y=0;
                         sx=ships[turnship]->x;
                         sy=ships[turnship]->y;
                         sysmap[sectno]->cell[sx][sy]=SHIPCHR;
                    }
                    if (onsys(ships[turnship]->userid)) {
                         saveoth=othusn;
                         if (instat(ships[turnship]->userid,pcstate)) {
                              strcpy(lead,"\33[22;1H\33[K\33[22;1H");
                         }
                         else {
                              strcpy(lead,"\n");
                         }
                         if (ships[turnship]->docked != 0) {
                              setmbk(pcmsg);
                              prfmsg(ATPORT,lead,ships[turnship]->port);
                         }
                         else {
                              setmbk(pcmsg);
                              prfmsg(ATSS,lead,ships[turnship]->sector);
                         }
                         rstmbk();
                         othusn=saveoth;
                         injoth();
                    }
               }
          }
     }
     if (turnship < nships) {
          turnship++;
     }
     else {
          turnship=0;
     }
     rtkick(3,shiptimer);
}

/* let one planet produce */
void growtimer()
{
     sectors[growsector].planets[growplanet]->stock[0]+=sectors[growsector].planets[growplanet]->workers[0]*(unsigned)sectors[growsector].planets[growplanet]->yield[0]/500L;
     if (sectors[growsector].planets[growplanet]->stock[0] > 1000000000L) {
          sectors[growsector].planets[growplanet]->stock[0]=1000000000L;
     }
     sectors[growsector].planets[growplanet]->stock[1]+=sectors[growsector].planets[growplanet]->workers[1]*(unsigned)sectors[growsector].planets[growplanet]->yield[1]/500L;
     if (sectors[growsector].planets[growplanet]->stock[1] > 1000000000L) {
          sectors[growsector].planets[growplanet]->stock[1]=1000000000L;
     }
     sectors[growsector].planets[growplanet]->stock[2]+=sectors[growsector].planets[growplanet]->workers[2]*(unsigned)sectors[growsector].planets[growplanet]->yield[2]/250L;
     if (sectors[growsector].planets[growplanet]->stock[2] > 1000000000L) {
          sectors[growsector].planets[growplanet]->stock[2]=1000000000L;
     }
     sectors[growsector].planets[growplanet]->stock[3]+=sectors[growsector].planets[growplanet]->workers[3]*(unsigned)sectors[growsector].planets[growplanet]->yield[3]/250L;
     if (sectors[growsector].planets[growplanet]->stock[3] > 1000000000L) {
          sectors[growsector].planets[growplanet]->stock[3]=1000000000L;
     }
     sectors[growsector].planets[growplanet]->stock[4]+=sectors[growsector].planets[growplanet]->workers[4]*(unsigned)sectors[growsector].planets[growplanet]->yield[4]/1000L;
     if (sectors[growsector].planets[growplanet]->stock[4] > 1000000000L) {
          sectors[growsector].planets[growplanet]->stock[4]=1000000000L;
     }
     if (sectors[growsector].nplanets-1 > growplanet) {
          growplanet++;
     }
     else {
          growplanet=0;
          if (growsector < 99) {
               growsector++;
          }
          else {
               growsector=0;
          }
     }
     rtkick(6,growtimer);
}

/* show the planet's stock when it changed */
void updatestock()
{
     struct vda *vda;
     long stock;
     char buf[80];

     vda=vdaptr;
     prf("\33[1;35m");
     stock=sectors[vda->sector].planets[vda->planet]->stock[0];
     if (vda->shown[0] != stock) {
          sprintf(buf,"\33[7;35H%13ld",stock);
          prf(buf);
          vda->shown[0]=stock;
          outprf(usrnum);
     }
     stock=sectors[vda->sector].planets[vda->planet]->stock[1];
     if (vda->shown[1] != stock) {
          sprintf(buf,"\33[8;35H%13ld",stock);
          prf(buf);
          vda->shown[1]=stock;
          outprf(usrnum);
     }
     stock=sectors[vda->sector].planets[vda->planet]->stock[2];
     if (vda->shown[2] != stock) {
          sprintf(buf,"\33[9;35H%13ld",stock);
          prf(buf);
          vda->shown[2]=stock;
          outprf(usrnum);
     }
     stock=sectors[vda->sector].planets[vda->planet]->stock[3];
     if (vda->shown[3] != stock) {
          sprintf(buf,"\33[10;35H%13ld",stock);
          prf(buf);
          vda->shown[3]=stock;
          outprf(usrnum);
     }
     stock=sectors[vda->sector].planets[vda->planet]->stock[4];
     if (vda->shown[4] != stock) {
          sprintf(buf,"\33[11;35H%13ld",stock);
          prf(buf);
          vda->shown[4]=stock;
          outprf(usrnum);
     }
}

/* fight one round of one invasion */
void invasiontimer()
{
     int plnum;
     int step;
     char conquered;
     int sectno;
     int shipno;
     int saveoth;
     long invaders;
     long defenders;
     long losses;
     long invodds;
     long defodds;
     long i;
     long loser;
     char buf[120];
     char lead[26];

     if (invading != 0) {
          shocst("gDeleteInvasionFlag is TRUE","");
          if (ninv == 0) {
               delinvasion(invlist);
               invading=0;
          }
     }
     else if (invtail != NULL) {
          conquered=0;
          sectno=invlist->sector;
          plnum=invlist->planet;
          invasionreport(sectors[sectno].planets[plnum]->userid,sectno,plnum,1);
          invasionreport(invlist->userid,sectno,plnum,0);
          if (sectors[sectno].planets[plnum]->soldiers > 0L) {
               losses=(sectors[sectno].planets[plnum]->soldiers > invlist->troops ? invlist->troops : sectors[sectno].planets[plnum]->soldiers);
               step=1;
               if (losses > 100000L) {
                    losses=losses/10L;
                    step=(int)(losses/200L);
               }
               else if (losses > 5000L) {
                    losses=losses/10L;
                    step=(int)(losses/100L);
               }
               else if (losses > 100L) {
                    losses=100L;
               }
               invodds=defodds=1L;
               if (sectors[sectno].planets[plnum]->soldiers < invlist->troops) {
                    invodds=invlist->troops/sectors[sectno].planets[plnum]->soldiers;
               }
               else {
                    defodds=sectors[sectno].planets[plnum]->soldiers/invlist->troops;
               }
               invaders=losses<<2;
               defenders=6L*losses;
               invlist->troops-=losses;
               sectors[sectno].planets[plnum]->soldiers-=losses;
               for (i=0L;i < losses;i+=(long)step) {
                    if (!(random(2))) {
                         defenders-=invodds*(long)step;
                    }
               }
               for (i=0L;i < losses;i+=(long)step) {
                    if (!(random(2))) {
                         invaders-=defodds*(long)step;
                    }
               }
               invlist->troops+=invaders/4L;
               sectors[sectno].planets[plnum]->soldiers+=defenders/6L;
          }
          loser=sectors[sectno].planets[plnum]->ownerid;
          shipno=sectors[sectno].planets[plnum]->shipno;
          if (sectors[sectno].planets[plnum]->soldiers <= 0L) {
               conquered=1;
               if (shipno >= 0) {
                    ships[shipno]->active--;
                    setbtv(shpbtv);
                    if (acqbtv(NULL,&shipno,1)) {
                         updbtv(ships[shipno]);
                    }
                    rstbtv();
               }
               sectors[sectno].planets[plnum]->soldiers=0L;
               sectors[sectno].planets[plnum]->ownerid=invlist->playerid;
               time(&sectors[sectno].planets[plnum]->taken);
               strcpy(sectors[sectno].planets[plnum]->owner,invlist->alias);
               strcpy(sectors[sectno].planets[plnum]->userid,invlist->userid);
               ships[invlist->shipno]->planets[ships[invlist->shipno]->active]=sectno*256+plnum;
               ships[invlist->shipno]->active++;
               sectors[sectno].planets[plnum]->shipno=invlist->shipno;
          }
          else if (sectors[sectno].planets[plnum]->soldiers/2L > invlist->troops) {
               if (onsys(invlist->userid)) {
                    saveoth=othusn;
                    if (instat(invlist->userid,pcstate)) {
                         strcpy(lead,"\33[20;1H\33[K\33[20;1H");
                    }
                    else {
                         strcpy(lead,"\n");
                    }
                    sprintf(buf,"%s\33[1;31m\aDISTRESS CALL: \33[0;36mFrom planet %s in Solar System %d\n",lead,sectors[sectno].planets[plnum]->name,sectno);
                    prf(buf);
                    othusn=saveoth;
                    injoth();
               }
          }
          if (invlist->troops <= 0L) {
               invasionlost(invlist->userid,sectno,plnum);
               invlist->troops=0L;
               if (ninv == 0) {
                    delinvasion(invlist);
               }
               else {
                    invading=1;
               }
          }
          else if (conquered != 0) {
               invasionwon(invlist->userid,sectno,plnum,loser,shipno);
               sectors[sectno].planets[plnum]->soldiers+=invlist->troops;
               if (ninv == 0) {
                    delinvasion(invlist);
               }
               else {
                    invading=1;
               }
          }
          else {
               if (invlist->next != NULL) {
                    invlist=invlist->next;
               }
               else {
                    invlist=invtail;
               }
          }
     }
     if (invading != 0) {
          rtkick(2,invasiontimer);
     }
     else if (ninvobj != 0) {
          rtkick(60/ninvobj+1,invasiontimer);
     }
     else {
          rtkick(60,invasiontimer);
     }
}

/* tell a player that the planet is conquered */
void invasionwon(char *userid,int sectno,int plnum,long loser,int loserno)
{
     int saveoth;
     char buf[200];
     char lead[20];

     if (onsys(userid)) {
          saveoth=othusn;
          if (instat(userid,pcstate)) {
               strcpy(lead,"\33[22;1H\33[K\33[22;1H");
          }
          else {
               strcpy(lead,"\n");
          }
          sprintf(buf,"%s\33[0;36m\aYou just conquered planet \33[1;36m%s \33[0;36min solar system \33[0;36m%d\33[0m\n",lead,sectors[sectno].planets[plnum]->name,sectno);
          prf(buf);
          othusn=saveoth;
          injoth();
     }
     if (loserno != -1) {
          sprintf(buf,"\33[1;36mYou \33[0;36mhave taken over \33[1;36m%s's \33[0;36mplanet in solar system \33[1;36m%d\33[0m",ships[loserno]->alias,sectno);
          addnews(sectors[sectno].planets[plnum]->ownerid,buf);
          sprintf(buf,"\33[1;36m%s \33[0;36mhas taken planet \33[1;36m%s \33[0;36min solar system \33[0;36m%d",sectors[sectno].planets[plnum]->owner,sectors[sectno].planets[plnum]->name,sectno);
          addnews(loser,buf);
     }
}

/* tell a player that the invasion failed */
void invasionlost(char *userid,int sectno,int plnum)
{
     int saveoth;
     char buf[200];
     char lead[20];
     char lead2[20];

     if (onsys(userid)) {
          saveoth=othusn;
          if (instat(userid,pcstate)) {
               strcpy(lead,"\33[22;1H\33[K\33[22;1H");
               strcpy(lead2,"\33[23;1H\33[K\33[23;1H");
          }
          else {
               strcpy(lead,"\n");
               strcpy(lead2,"\n");
          }
          sprintf(buf,"%s\33[0;36m\aYour invasion at planet \33[1;36m%s \33[0;36min solar system \33[1;36m%d \33[0;36mwas unsucessful.\33[0m\n",lead,sectors[sectno].planets[plnum]->name,sectno);
          prf(buf);
          othusn=saveoth;
          injoth();
     }
     sprintf(buf,"\33[0;36mYour invasion at planet \33[1;36m%s \33[0;36min solar system \33[1;36m%d \33[0;36mwas unsucessful.\33[0m",sectors[sectno].planets[plnum]->name,sectno);
     addnews(invlist->playerid,buf);
     if (sectors[sectno].planets[plnum]->ownerid != -1L) {
          sprintf(buf,"\33[1;36m%s \33[0;36mtried to take over \33[1;36m%s \33[0;36min solar system \33[1;36m%d\33[0m",invlist->userid,sectors[sectno].planets[plnum]->name,sectno);
          addnews(sectors[sectno].planets[plnum]->ownerid,buf);
     }
}

/* tell a player how an attack goes */
void invasionreport(char *userid,int sectno,int plnum,char defender)
{
     int saveoth;
     char troops[26];
     char soldiers[26];
     char lead[20];
     char lead2[20];
     char lead3[20];

     if (onsys(userid)) {
          saveoth=othusn;
          if (instat(userid,pcstate)) {
               strcpy(lead,"\33[20;1H\33[K\33[20;1H");
               strcpy(lead2,"\33[21;1H\33[K\33[21;1H");
               strcpy(lead3,"\33[22;1H\33[K\33[22;1H");
          }
          else {
               strcpy(lead,"\n");
               strcpy(lead2,"\n");
               strcpy(lead3,"\n");
          }
          if (defender != 0) {
               setmbk(pcmsg);
               prfmsg(ATTMSG1,lead,invlist->alias);
               prfmsg(ATTMSG2,lead2,sectors[sectno].planets[plnum]->name,sectno);
               sprintf(troops,"%ld",invlist->troops);
               sprintf(soldiers,"%ld",sectors[sectno].planets[plnum]->soldiers);
               prfmsg(ATTMSG3,lead3,troops,soldiers);
               rstmbk();
               othusn=saveoth;
               injoth();
          }
          else if (invlist->over != 0) {
               setmbk(pcmsg);
               sprintf(troops,"%ld",invlist->troops);
               sprintf(soldiers,"%ld",sectors[sectno].planets[plnum]->soldiers);
               prfmsg(ATTMSG4,lead,troops,soldiers,sectors[sectno].planets[plnum]->owner);
               rstmbk();
               othusn=saveoth;
               injoth();
          }
     }
}

/* save the galaxy a part at a time */
void savetimer()
{
     if (savesector == 0) {
          saveports();
          savesystems();
     }
     saveplanets();
}
