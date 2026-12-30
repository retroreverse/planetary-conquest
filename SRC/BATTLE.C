#include "pc.h"

/* draw the solar system or starport as a battle map */
void battlescreen()
{
     clearscreen();
     setmbk(pcmsg);
     prfmsg(BATTLE);
     rstmbk();
     outprf(usrnum);
}

/* send the map cells of the solar system that changed since the last time */
void drawsystem()
{
     int y;
     int x;
     char changed;
     int sectno;
     struct vda *vda;
     char buf[120];

     vda=vdaptr;
     changed=0;
     sectno=ships[vda->shipno]->sector;
     for (y=0;y < 16;y++) {
          for (x=0;x < 48;x++) {
               if (sysmap[sectno]->cell[x][y] != vda->screen[x][y]) {
                    if (sysmap[sectno]->cell[x][y] == 0) {
                         sprintf(buf,"\33[%d;%dH\33[1m \33[0m",y+2,x+2);
                    }
                    else if (ships[vda->shipno]->x == x && ships[vda->shipno]->y == y) {
                         sprintf(buf,"\33[%d;%dH\33[0m\33[1;36m\366\33[0m",y+2,x+2);
                    }
                    else {
                         sprintf(buf,"\33[%d;%dH\33[0m\33[1m%c\33[0m",y+2,x+2,sysmap[sectno]->cell[x][y]);
                    }
                    prf(buf);
                    vda->screen[x][y]=sysmap[sectno]->cell[x][y];
                    changed=1;
               }
          }
     }
     if (vda->nofuel == 0L && ships[vda->shipno]->fuel < 1) {
          time(&vda->nofuel);
          sprintf(buf,"\33[19;1H\33[K\33[19;1H\a\33[1;31mOUT OF FUEL: \33[1;33mDispatching fuel ship... ETA 15 minutes");
          prf(buf);
          sprintf(buf,"\33[20;1H\33[K\33[20;1H\33[0;36mSee \33[1;36mODAC \33[0;36m'Ship Info' for fuel ship ETA");
          prf(buf);
          outprf(usrnum);
     }
     else if (vda->nofuel != 0L) {
          time(&vda->curtime);
          if (vda->nofuel+900L < vda->curtime) {
               vda->nofuel=0L;
               refuel();
          }
     }
     if (changed != 0) {
          outprf(usrnum);
     }
}

/* the ship right next to the player's, or -1 */
int shipinrange()
{
     int x;
     int y;
     int i;
     struct vda *vda;
     int sectno;
     int left;
     int right;
     int up;
     int down;

     vda=vdaptr;
     sectno=ships[vda->shipno]->sector;
     for (i=0;i <= nships;i++) {
          if ((ships[i]->sector == sectno && ships[i]->visible != 0) || (ships[vda->shipno]->docked != 0 && ships[i]->docked != 0)) {
               x=ships[vda->shipno]->x;
               left=x-1;
               right=x+1;
               y=ships[vda->shipno]->y;
               up=y-1;
               down=y+1;
               if (ships[i]->x == left && ships[i]->y == y && !ships[i]->destroyed) {
                    return(i);
               }
               if (ships[i]->x == x && ships[i]->y == up && !ships[i]->destroyed) {
                    return(i);
               }
               if (ships[i]->x == right && ships[i]->y == y && !ships[i]->destroyed) {
                    return(i);
               }
               if (ships[i]->x == x && ships[i]->y == down && !ships[i]->destroyed) {
                    return(i);
               }
          }
     }
     return(-1);
}

/* how many cargo holds a ship has */
int numholds(int shipno)
{
     int count;

     count=0;
     do {
     } while (ships[shipno]->holds[count++].type != -1);
     return(count-1);
}

/* fire at a ship in range */
void attackship(int shipno)
{
     int damage;
     int fuel;
     int saveusn;
     struct vda *vda;
     long salvaged;
     char buf[240];
     char lead[40];

     vda=vdaptr;
     if (ships[shipno]->defended != 0 && ships[shipno]->weapon == 0) {
          switch (vda->count) {
          case 0:
               setmbk(pcmsg);
               prfmsg(SPWARN1);
               rstmbk();
               break;
          case 1:
               ships[vda->shipno]->shields=ships[vda->shipno]->shields/10L;
               setmbk(pcmsg);
               sprintf(buf,"%ld",ships[vda->shipno]->shields);
               prfmsg(SPWARN2,buf);
               rstmbk();
               break;
          case 2:
               ships[vda->shipno]->shields-=0L;
               destroyship(vda->shipno);
               sprintf(buf,"\33[1;31mYOUR SHIP WAS DESTROYED by Starport %d\33[0m.",ships[shipno]->port);
               addnews(ships[vda->shipno]->playerid,buf);
               sprintf(buf,"\33[1;31m%s's ship was destroyed by Starport %d\33[0m.",ships[vda->shipno]->alias,ships[shipno]->port);
               addnews(-1L,buf);
               setbtv(shpbtv);
               if (acqbtv(NULL,&shipno,1)) {
                    updbtv(ships[shipno]);
               }
               rstbtv();
               break;
          }
          vda->count++;
     }
     else {
          damage=random(ships[vda->shipno]->power)+5;
          ships[shipno]->shields-=(long)(damage*ships[vda->shipno]->weapon);
          ships[vda->shipno]->power--;
          if (ships[shipno]->shields <= 0L) {
               prf("\33[20;1H\33[K\33[20;1H\33[1;31mYou destroyed the ship\33[0m");
               if (ships[shipno]->men+ships[vda->shipno]->men <= 25000L) {
                    ships[vda->shipno]->men+=ships[shipno]->men;
                    salvaged=ships[shipno]->men;
               }
               else {
                    salvaged=25000L-ships[vda->shipno]->men;
                    ships[vda->shipno]->men=25000L;
               }
               ships[vda->shipno]->credits+=ships[shipno]->credits;
               if ((long)ships[shipno]->fuel+(long)ships[vda->shipno]->fuel <= 30000L) {
                    ships[vda->shipno]->fuel+=ships[shipno]->fuel;
                    fuel=ships[shipno]->fuel;
               }
               else {
                    fuel=30000-ships[vda->shipno]->fuel;
                    ships[vda->shipno]->fuel=30000;
               }
               sprintf(buf,"\33[19;1H\33[K\33[19;1H\33[0;36mYou salvaged \33[1;36m%d \33[0;36munits of fuel, \33[1;36m%ld \33[0;36mcredits, and \33[1;36m%ld \33[0;36mworkers.\33[0m",fuel,ships[shipno]->credits,salvaged);
               prf(buf);
               destroyship(shipno);
               sprintf(buf,"\33[1;31mYOUR SHIP WAS DESTROYED by \33[1;36m%s\33[0m.",vda->alias);
               addnews(ships[shipno]->playerid,buf);
               sprintf(buf,"\33[1;31m%s's \33[0;31mship was destroyed by \33[1;36m%s\33[0m.",ships[shipno]->alias,vda->alias);
               addnews(-1L,buf);
          }
          else {
               sprintf(buf,"\33[1;31mATTACK ALERT: \33[1;36m%s \33[0mattacked your ship.",vda->alias);
               addnews(ships[shipno]->playerid,buf);
               if (instat(ships[shipno]->userid,pcstate)) {
                    saveusn=othusn;
                    if (instat(ships[shipno]->userid,pcstate)) {
                         strcpy(lead,"\33[22;1H\33[K\33[22;1H");
                    }
                    else {
                         strcpy(lead,"\n");
                    }
                    sprintf(buf,"%s\33[1;31m\aATTACK ALERT: \33[1;36m%s \33[0mattacked your ship.  Shields at \33[1;36m%d.\n",lead,vda->alias,ships[shipno]->shields);
                    prf(buf);
                    othusn=saveusn;
                    injoth();
               }
               else if (ships[shipno]->weapon != 0 && ships[shipno]->power > 0) {
                    damage=random(ships[shipno]->power)+5;
                    ships[vda->shipno]->shields-=(long)(damage*ships[shipno]->weapon);
                    ships[shipno]->power--;
                    prf("\33[21;1H\33[K\33[21;1H\33[0;31mYour ship was hit.\33[0m");
                    sprintf(buf,"\33[22;1H\33[K\33[22;1H\33[0;31mYour shields are now at \33[1;31m%ld.\33[0m",ships[vda->shipno]->shields);
                    prf(buf);
                    if (ships[vda->shipno]->shields <= 0L) {
                         sprintf(buf,"\33[1;31mYOUR SHIP WAS DESTROYED by \33[1;36m%s\33[0m.",ships[shipno]->alias);
                         addnews(vda->playerid,buf);
                         sprintf(buf,"\33[1;31mYou destroyed \33[1;36m%s\33[0m.",ships[vda->shipno]->alias);
                         addnews(ships[shipno]->playerid,buf);
                         destroyship(vda->shipno);
                    }
               }
               sprintf(buf,"\33[20;1H\33[K\33[20;1H\33[0;36mEnemy shields holding at \33[1;36m%ld.\33[0m",ships[shipno]->shields);
               prf(buf);
          }
          setbtv(shpbtv);
          if (acqbtv(NULL,&shipno,1)) {
               updbtv(ships[shipno]);
          }
          rstbtv();
     }
}

/* a ship's shields are gone: it is destroyed */
void destroyship(int shipno)
{
     int i;
     int x;
     int y;
     int sectno;

     ships[shipno]->deaths++;
     ships[shipno]->shields=250L;
     ships[shipno]->power=0;
     ships[shipno]->weapon=0;
     ships[shipno]->credits=0L;
     ships[shipno]->men=500L;
     ships[shipno]->holds[0].type=3;
     ships[shipno]->holds[0].qty=1500;
     for (i=1;i < 16;i++) {
          ships[shipno]->holds[i].type=-1;
          ships[shipno]->holds[i].qty=0;
     }
     sectno=ships[shipno]->sector;
     x=ships[shipno]->x;
     y=ships[shipno]->y;
     if (ships[shipno]->docked != 0) {
          portmap[ships[shipno]->port]->cell[x][y]=0;
     }
     else {
          sysmap[sectno]->cell[x][y]=0;
     }
     if (!ships[shipno]->docked) {
          if (ships[shipno]->galx < 24 && ships[shipno]->galy < 8) {
               ships[shipno]->port=0;
               ships[shipno]->galx=12;
               ships[shipno]->galy=4;
          }
          else if (ships[shipno]->galx < 24 && ships[shipno]->galy >= 8) {
               ships[shipno]->port=1;
               ships[shipno]->galx=12;
               ships[shipno]->galy=10;
          }
          else if (ships[shipno]->galx >= 24 && ships[shipno]->galy < 8) {
               ships[shipno]->port=2;
               ships[shipno]->galx=36;
               ships[shipno]->galy=4;
          }
          else if (ships[shipno]->galx >= 24 && ships[shipno]->galy >= 8) {
               ships[shipno]->port=3;
               ships[shipno]->galx=36;
               ships[shipno]->galy=10;
          }
     }
     ships[shipno]->visible=0;
     ships[shipno]->docked=1;
     ships[shipno]->destroyed=1;
     time(&ships[shipno]->deathtime);
     shocst("PC: Debugging info","Saving users data... Destroyed ship");
     if (!instat(ships[shipno]->userid,pcstate)) {
          setbtv(shpbtv);
          if (acqbtv(NULL,&ships[shipno],1)) {
               updbtv(ships[shipno]);
          }
          rstbtv();
     }
}

/* show what a ship in range carries */
void scanship()
{
     int other;
     struct vda *vda;
     char credits[120];
     char men[26];
     char shields[26];
     char weapon[26];

     vda=vdaptr;
     other=shipinrange();
     if (other == -1) {
          sprintf(credits,"\33[19;1H\33[K\33[19;1HNo ships within scanning range");
          prf(credits);
     }
     else {
          setmbk(pcmsg);
          sprintf(credits,"%ld",ships[other]->credits);
          sprintf(men,"%ld",ships[other]->men);
          sprintf(shields,"%ld",ships[other]->shields);
          switch (ships[other]->weapon) {
          case 0:
               sprintf(weapon,"None");
               break;
          case 1:
               sprintf(weapon,"+%d Laser Cannon",ships[other]->power);
               break;
          case 2:
               sprintf(weapon,"+%d Plasma Beam",ships[other]->power);
               break;
          }
          prfmsg(SCANSHIP,ships[other]->alias,men,numholds(other),ships[other]->fuel,shields,weapon,credits);
          rstmbk();
          sprintf(credits,"\33[1;33mYour ship in solar system \33[1;36m%d \33[1;33mwas scanned by \33[1;36m%s",ships[other]->sector,vda->alias);
          addnews(ships[other]->playerid,credits);
     }
}

/* a key on the battle map */
void battlekeys(int key)
{
     int other;
     struct vda *vda;
     char buf[80];

     vda=vdaptr;
     vda->index=0;
     switch (key) {
     case 'A':
     case 'a':
          other=shipinrange();
          if (other == -1) {
               sprintf(buf,"\33[19;1H\33[K\33[19;1H\33[1;36mNo ships within scanning range");
               prf(buf);
          }
          else if (ships[vda->shipno]->weapon == 0) {
               prf("\33[19;1H\33[K\33[19;1H\33[1;36mYou don't have any weapons!");
          }
          else if (ships[vda->shipno]->power != 0) {
               attackship(other);
          }
          else {
               prf("\33[19;1H\33[K\33[19;1H\33[1;37mYour weapon has no power charge");
          }
          outprf(usrnum);
          break;
     case 'S':
     case 's':
          scanship();
          outprf(usrnum);
          break;
     case '4':
     case CRSRLF:
          if (ships[vda->shipno]->x > 0) {
               moveship(0);
          }
          break;
     case '7':
     case HOME:
          if (ships[vda->shipno]->y > 0 && ships[vda->shipno]->x > 0) {
               moveship(1);
          }
          break;
     case '8':
     case CRSRUP:
          if (ships[vda->shipno]->y > 0) {
               moveship(2);
          }
          break;
     case '9':
     case PGUP:
          if (ships[vda->shipno]->y > 0 && ships[vda->shipno]->x < 47) {
               moveship(3);
          }
          break;
     case '6':
     case CRSRRT:
          if (ships[vda->shipno]->x < 47) {
               moveship(4);
          }
          break;
     case '3':
     case PGDN:
          if (ships[vda->shipno]->y < 15 && ships[vda->shipno]->x < 47) {
               moveship(5);
          }
          break;
     case '2':
     case CRSRDN:
          if (ships[vda->shipno]->y < 15) {
               moveship(6);
          }
          break;
     case '1':
     case END:
          if (ships[vda->shipno]->y < 15 && ships[vda->shipno]->x > 0) {
               moveship(7);
          }
          break;
     case 'X':
     case 'x':
          if (vda->prevstate == ST_PORT) {
               clearscreen();
               setmbk(pcmsg);
               prfmsg(SBMENU);
               rstmbk();
               outprf(usrnum);
          }
          usrptr->substt=vda->prevstate;
          break;
     }
}
