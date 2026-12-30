#include "pc.h"

/* read or create the player's record and go to the right screen */
void entergame()
{
     int i;
     char found;
     long now;
     long minutes;
     long seconds;
     struct vda *vda;
     char buf[80];

     vda=vdaptr;
     setbtv(plrbtv);
     if (!acqbtv(vda,usaptr->userid,0)) {
          rstbtv();
          if (nships+1 >= MAXPLAYERS) {
               found=0;
               for (i=0;i < nships+1;i++) {
                    if (ships[i]->playerid == 0L) {
                         found=1;
                    }
               }
               if (!found) {
                    setmbk(pcmsg);
                    prfmsg(MAXSHIPS);
                    rstmbk();
                    outprf(usrnum);
                    return;
               }
               shocst("PC: (MAXPLAYERS) Found a vacant 'deleted' ship","");
          }
          strcpy(vda->userid,usaptr->userid);
          sprintf(buf,"  [%s]",vda->userid);
          shocst("PC: NEW PLAYER ENTERED!",buf);
          newship();
          ships[vda->shipno]->port=-1;
          ships[vda->shipno]->active=1;
          ships[vda->shipno]->credits=1000L;
          vda->fueled=0L;
          vda->nofuel=0L;
          vda->won=0;
          time(&vda->arrive);
          time(&vda->fueltime);
          vda->rank=0;
          vda->lost=0;
          vda->taken=0;
          vda->given=0;
          vda->total=0L;
          setbtv(plrbtv);
          insbtv(vda);
          vda->amount=0L;
          for (i=0;i < 4;i++) {
               vda->owed[i]=0L;
          }
          outprf(usrnum);
          usrptr->substt=ST_ASKRACE;
          vda->refused=0;
     }
     else {
          if (ships[vda->shipno]->playerid != 0L) {
               listowned();
               vda->sector=(ships[vda->shipno]->planets[0]&0xff00)>>8;
               vda->planet=ships[vda->shipno]->planets[0]&0xff;
               vda->curx=ships[vda->shipno]->galx;
               vda->cury=ships[vda->shipno]->galy;
               if (ships[vda->shipno]->destroyed != 0) {
                    time(&now);
                    if (ships[vda->shipno]->deathtime > now) {
                         minutes=(long)(buildhours*60)-(86400L-ships[vda->shipno]->deathtime+now);
                    }
                    else {
                         minutes=(long)(buildhours*60)-(now-ships[vda->shipno]->deathtime)/60L;
                    }
                    if (minutes <= 0L) {
                         minutes=0L;
                         ships[vda->shipno]->destroyed=0;
                         ships[vda->shipno]->deathtime=10L;
                    }
                    setmbk(pcmsg);
                    if (minutes == 1L) {
                         sprintf(buf,"1 minute.");
                    }
                    else {
                         sprintf(buf,"%ld minutes.",minutes);
                    }
                    prfmsg(SHIPDEST,buf);
                    prfmsg(CONTINUE);
                    rstmbk();
                    outprf(usrnum);
                    usrptr->substt=ST_INTRO;
               }
               else {
                    if ((seconds=vda->arrive-vda->curtime) > 0L) {
                         setmbk(pcmsg);
                         i=random(99)+1;
                         prfmsg(JAIL,(int)(seconds/60L),ships[vda->shipno]->port,i);
                         outprf(usrnum);
                         rstmbk();
                         usrptr->substt=ST_JAIL;
                    }
                    else {
                         if ((seconds=vda->fueltime-vda->curtime) > 0L) {
                              setmbk(pcmsg);
                              prfmsg(HOSPITAL,(int)(seconds/60L));
                              outprf(usrnum);
                              rstmbk();
                              usrptr->substt=ST_HOSPITAL;
                         }
                         else {
                              usrptr->substt=ST_TOGALAXY;
                         }
                    }
               }
          }
          else {
               newship();
               usrptr->substt=ST_ASKRACE;
               vda->refused=0;
          }
     }
     vda->loggedon=1;
     vda->splitscn=1;
     vda->line=0;
     vda->page=1;
     vda->index=0;
     vda->landing=0L;
     vda->invasion=NULL;
     vda->alcohol=0;
     if (ships[vda->shipno]->defended != 0) {
          makenames();
     }
     time(&vda->sobered);
     ships[vda->shipno]->redraw=1;
     ships[vda->shipno]->moved=0;
     time(&vda->lastlogin);
     if (acqbtv(NULL,vda->userid,0)) {
          updbtv(vda);
     }
     rstbtv();
}

/* try to give a new player a planet in a random solar system */
void homeplanet()
{
     int i;
     struct vda *vda;
     int sectno;
     char found;

     vda=vdaptr;
     found=0;
     sectno=random(99)+1;
     vda->line++;
     vda->joined=10L;
     for (i=0;i < sectors[sectno].nplanets;i++) {
          if (sectors[sectno].planets[i]->ownerid == -1L) {
               sectors[sectno].planets[i]->shipno=vda->shipno;
               sectors[sectno].planets[i]->kind=2;
               sectors[sectno].planets[i]->yield[2]=85;
               sectors[sectno].planets[i]->yield[3]=0;
               sectors[sectno].planets[i]->yield[0]=55;
               sectors[sectno].planets[i]->yield[1]=0;
               sectors[sectno].planets[i]->yield[4]=35;
               sectors[sectno].planets[i]->men=0L;
               sectors[sectno].planets[i]->soldiers=50L;
               sectors[sectno].planets[i]->stock[0]=0L;
               sectors[sectno].planets[i]->stock[1]=0L;
               sectors[sectno].planets[i]->stock[2]=0L;
               sectors[sectno].planets[i]->stock[3]=0L;
               sectors[sectno].planets[i]->stock[4]=0L;
               sectors[sectno].planets[i]->food[0]=0L;
               sectors[sectno].planets[i]->food[1]=0L;
               sectors[sectno].planets[i]->food[2]=0L;
               sectors[sectno].planets[i]->food[3]=0L;
               sectors[sectno].planets[i]->food[4]=0L;
               sectors[sectno].planets[i]->workers[0]=0L;
               sectors[sectno].planets[i]->workers[1]=0L;
               sectors[sectno].planets[i]->workers[2]=100L;
               sectors[sectno].planets[i]->morale=100L;
               sectors[sectno].planets[i]->workers[3]=0L;
               sectors[sectno].planets[i]->workers[4]=0L;
               time(&sectors[sectno].planets[i]->taken);
               strcpy(sectors[sectno].planets[i]->owner,vda->alias);
               strcpy(ships[vda->shipno]->alias,vda->alias);
               ships[vda->shipno]->x=(sectors[sectno].planets[i]->x < 46 ? sectors[sectno].planets[i]->x+1 : sectors[sectno].planets[i]->x-1);
               ships[vda->shipno]->y=sectors[sectno].planets[i]->y;
               time(&vda->playerid);
               ships[vda->shipno]->playerid=vda->playerid;
               ships[vda->shipno]->active=1;
               sectors[sectno].planets[i]->ownerid=vda->playerid;
               strcpy(sectors[sectno].planets[i]->userid,vda->userid);
               strcpy(sectors[sectno].planets[i]->name,"Home Planet");
               ships[vda->shipno]->planets[0]=sectno*256+i;
               ships[vda->shipno]->sector=vda->sector=sectno;
               vda->planet=i;
               found=1;
               break;
          }
     }
     if (found != 0) {
          usrptr->substt=ST_ALIASOK;
     }
}
