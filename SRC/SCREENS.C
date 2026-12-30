#include "pc.h"

/* draw the main menu */
void mainmenu()
{
     clearscreen();
     setmbk(pcmsg);
     prfmsg(MAINMENU);
     if (haskey("SYSOP")) {
          prfmsg(SYSOPED);
     }
     rstmbk();
}

/* draw the galaxy */
void showgalaxy()
{
     int i;
     int j;
     struct vda *vda;

     clearscreen();
     vda=vdaptr;
     setmbk(pcmsg);
     prfmsg(FRAME);
     prfmsg(NAVMENU);
     if (ships[vda->shipno]->visible != 0) {
          prfmsg(SSOPT);
     }
     else if (ships[vda->shipno]->docked != 0) {
          prfmsg(DOCKOPT);
     }
     for (j=0;j < 16;j++) {
          prf("\33[%d;%dH",j+2,2);
          for (i=0;i < 48;i++) {
               drawsun(i,j);
          }
     }
     rstmbk();
     prf("\33[%d;%dH\33[1;37m+\33[0m",vda->cury+2,vda->curx+2);
}

/* draw a solar system */
void showsystem()
{
     int x;
     int y;
     int i;
     struct vda *vda;
     int sectno;
     char buf[80];

     clearscreen();
     vda=vdaptr;
     sectno=ships[vda->shipno]->sector;
     setmbk(pcmsg);
     prfmsg(FRAME);
     prfmsg(SSMENU);
     sprintf(buf,"\33[%d;%dH\33[1;33m*\33[0m",9,26);
     prf(buf);
     x=ships[vda->shipno]->x;
     y=ships[vda->shipno]->y;
     sysmap[sectno]->cell[x][y]=SHIPCHR;
     for (i=0;i < sectors[sectno].nplanets;i++) {
          x=sectors[sectno].planets[i]->x;
          y=sectors[sectno].planets[i]->y;
          prf("\33[%d;%dH",y+2,x+2);
          switch (sectors[sectno].planets[i]->kind) {
          case 0:
               prf("\33[37mo");
               break;
          case 1:
               prf("\33[33mo");
               break;
          case 2:
               prf("\33[32mo");
               break;
          case 3:
               prf("\33[31mo");
               break;
          }
     }
     rstmbk();
     for (y=0;y < 16;y++) {
          for (x=0;x < 48;x++) {
               if (sysmap[sectno]->cell[x][y] != SHIPCHR) {
                    vda->screen[x][y]=sysmap[sectno]->cell[x][y];
               }
               else {
                    vda->screen[x][y]=0;
               }
          }
     }
}

/* move the ship on the map */
void moveship(int dir)
{
     int x;
     int y;
     struct vda *vda;
     int sectno;

     vda=vdaptr;
     if (ships[vda->shipno]->fuel > 0) {
          ships[vda->shipno]->fuel--;
          x=ships[vda->shipno]->x;
          y=ships[vda->shipno]->y;
          sectno=ships[vda->shipno]->sector;
          if (ships[vda->shipno]->docked != 0) {
               portmap[ships[vda->shipno]->port]->cell[x][y]=0;
          }
          else {
               sysmap[sectno]->cell[x][y]=0;
          }
          switch (dir) {
          case 0:
               if (ships[vda->shipno]->docked != 0) {
                    if (portmap[ships[vda->shipno]->port]->cell[x-1][y] == 0) {
                         ships[vda->shipno]->x--;
                    }
               }
               else if (sysmap[sectno]->cell[x-1][y] == 0) {
                    ships[vda->shipno]->x--;
               }
               break;
          case 1:
               if (ships[vda->shipno]->docked != 0) {
                    if (portmap[ships[vda->shipno]->port]->cell[x-1][y-1] == 0) {
                         ships[vda->shipno]->x--;
                         ships[vda->shipno]->y--;
                    }
               }
               else if (sysmap[sectno]->cell[x-1][y-1] == 0) {
                    ships[vda->shipno]->x--;
                    ships[vda->shipno]->y--;
               }
               break;
          case 2:
               if (ships[vda->shipno]->docked != 0) {
                    if (portmap[ships[vda->shipno]->port]->cell[x][y-1] == 0) {
                         ships[vda->shipno]->y--;
                    }
               }
               else if (sysmap[sectno]->cell[x][y-1] == 0) {
                    ships[vda->shipno]->y--;
               }
               break;
          case 3:
               if (ships[vda->shipno]->docked != 0) {
                    if (portmap[ships[vda->shipno]->port]->cell[x+1][y-1] == 0) {
                         ships[vda->shipno]->x++;
                         ships[vda->shipno]->y--;
                    }
               }
               else if (sysmap[sectno]->cell[x+1][y-1] == 0) {
                    ships[vda->shipno]->x++;
                    ships[vda->shipno]->y--;
               }
               break;
          case 4:
               if (ships[vda->shipno]->docked != 0) {
                    if (portmap[ships[vda->shipno]->port]->cell[x+1][y] == 0) {
                         ships[vda->shipno]->x++;
                    }
               }
               else if (sysmap[sectno]->cell[x+1][y] == 0) {
                    ships[vda->shipno]->x++;
               }
               break;
          case 5:
               if (ships[vda->shipno]->docked != 0) {
                    if (portmap[ships[vda->shipno]->port]->cell[x+1][y+1] == 0) {
                         ships[vda->shipno]->x++;
                         ships[vda->shipno]->y++;
                    }
               }
               else if (sysmap[sectno]->cell[x+1][y+1] == 0) {
                    ships[vda->shipno]->x++;
                    ships[vda->shipno]->y++;
               }
               break;
          case 6:
               if (ships[vda->shipno]->docked != 0) {
                    if (portmap[ships[vda->shipno]->port]->cell[x][y+1] == 0) {
                         ships[vda->shipno]->y++;
                    }
               }
               else if (sysmap[sectno]->cell[x][y+1] == 0) {
                    ships[vda->shipno]->y++;
               }
               break;
          case 7:
               if (ships[vda->shipno]->docked != 0) {
                    if (portmap[ships[vda->shipno]->port]->cell[x-1][y+1] == 0) {
                         ships[vda->shipno]->x--;
                         ships[vda->shipno]->y++;
                    }
               }
               else if (sysmap[sectno]->cell[x-1][y+1] == 0) {
                    ships[vda->shipno]->x--;
                    ships[vda->shipno]->y++;
               }
               break;
          }
          if (ships[vda->shipno]->docked != 0) {
               portmap[ships[vda->shipno]->port]->cell[ships[vda->shipno]->x][ships[vda->shipno]->y]=SHIPCHR;
          }
          else {
               sysmap[sectno]->cell[ships[vda->shipno]->x][ships[vda->shipno]->y]=SHIPCHR;
          }
     }
}

/* move the cursor on the galaxy map */
void movecursor(int dir)
{
     struct vda *vda;
     char color[10];

     vda=vdaptr;
     prf("\33[%d;%dH",vda->cury+2,vda->curx+2);
     if ((galmap[vda->curx][vda->cury]&15) == 1) {
          if (galmap[vda->curx][vda->cury]/16 == ships[vda->shipno]->sector) {
               prf("\33[1;37m*\33[0m");
          }
          else {
               prf("\33[1;34m\371");
          }
     }
     else if ((galmap[vda->curx][vda->cury]&15) == 2) {
          if (galmap[vda->curx][vda->cury]/16 == ships[vda->shipno]->sector) {
               prf("\33[1;37m*\33[0m");
          }
          else {
               prf("\33[1;36m\371");
          }
     }
     else if ((galmap[vda->curx][vda->cury]&15) == 15) {
          prf("\33[1;35m^\33[0m");
     }
     else if (ships[vda->shipno]->galx == vda->curx && ships[vda->shipno]->galy == vda->cury) {
          if (ships[vda->shipno]->fuel < 3000) {
               strcpy(color,"\33[1;5;31m");
          }
          else {
               strcpy(color,"\33[1;32m");
          }
          prf("%s\004",color);
     }
     else {
          prf(" ");
     }
     switch (dir) {
     case -1:
          findsystem(atol(vda->input));
          break;
     case 0:
          vda->curx--;
          break;
     case 1:
          vda->curx--;
          vda->cury--;
          break;
     case 2:
          vda->cury--;
          break;
     case 3:
          vda->curx++;
          vda->cury--;
          break;
     case 4:
          vda->curx++;
          break;
     case 5:
          vda->curx++;
          vda->cury++;
          break;
     case 6:
          vda->cury++;
          break;
     case 7:
          vda->curx--;
          vda->cury++;
          break;
     }
     prf("\33[%d;%dH\33[1;37m+\33[0m",vda->cury+2,vda->curx+2);
     outprf(usrnum);
}

/* set the ship's course to the cursor */
void setcourse()
{
     int dist;
     int minutes;
     int x;
     int y;
     int fromx;
     int fromy;
     struct vda *vda;
     int sectno;

     vda=vdaptr;
     if ((galmap[vda->curx][vda->cury]&15) == 0) {
          prf("\33[20;1H\33[1;37mThere is NO solar system at those coordinates     \33[0m");
     }
     else if ((galmap[vda->curx][vda->cury]&15) == 15) {
          x=vda->curx;
          y=vda->cury;
          fromx=ships[vda->shipno]->galx;
          fromy=ships[vda->shipno]->galy;
          dist=max(abs(fromx-x),abs(fromy-y));
          minutes=dist;
          prf("\33[21;1H\33[K");
          prf("\33[21;1H\33[1;34mIt will take %d minutes to arrive at this starport.",minutes);
          prf("\33[20;1H\33[K\33[20;1H\33[1;35mPress 'E' to engage the engines.                    ");
          ships[vda->shipno]->setx=vda->curx;
          ships[vda->shipno]->sety=vda->cury;
     }
     else {
          sectno=galmap[vda->curx][vda->cury]/16;
          x=vda->curx;
          y=vda->cury;
          fromx=ships[vda->shipno]->galx;
          fromy=ships[vda->shipno]->galy;
          dist=max(abs(fromx-x),abs(fromy-y));
          minutes=dist;
          prf("\33[21;1H\33[K");
          prf("\33[21;1H\33[1;34mIt will take %d minutes to arrive at solar system %d.",minutes,sectno);
          prf("\33[20;1H\33[K\33[20;1H\33[1;35mPress 'E' to engage the engines.                    ");
          ships[vda->shipno]->setx=vda->curx;
          ships[vda->shipno]->sety=vda->cury;
     }
     if (ships[vda->shipno]->fuel < dist*250) {
          prf("\33[22;1H\33[K");
          prf("\33[22;1H\33[1;31mYou don't have enough fuel to make it!");
     }
     outprf(usrnum);
}

/* show what is on the planet nearby */
int scanplanet()
{
     int plnum;
     struct vda *vda;
     int sectno;
     long people;
     char buf[500];
     char part[50];

     vda=vdaptr;
     clearscreen();
     sectno=ships[vda->shipno]->sector;
     plnum=nearplanet();
     setmbk(pcmsg);
     if (plnum == -1) {
          sprintf(buf,"\33[20;1H\33[K\33[20;1HYou are not within scanning range of a planet");
          prf(buf);
     }
     else {
          prfmsg(SCANMENU);
          prfmsg(SCANPLAN);
          sprintf(part,"\33[3;9H\33[1;32m%s",sectors[sectno].planets[plnum]->name);
          strcpy(buf,part);
          sprintf(part,"\33[4;10H\33[1;32m%s",sectors[sectno].planets[plnum]->owner);
          strcat(buf,part);
          sprintf(part,"\33[5;9H\33[1;32m%d",sectors[sectno].planets[plnum]->kind);
          strcat(buf,part);
          people=sectors[sectno].planets[plnum]->men+sectors[sectno].planets[plnum]->workers[0]+sectors[sectno].planets[plnum]->workers[1]+sectors[sectno].planets[plnum]->workers[2]+sectors[sectno].planets[plnum]->workers[3]+sectors[sectno].planets[plnum]->workers[4];
          sprintf(part,"\33[6;12H\33[1;32m%ld",people);
          strcat(buf,part);
          sprintf(part,"\33[7;13H\33[1;32m%ld",sectors[sectno].planets[plnum]->soldiers);
          strcat(buf,part);
          sprintf(part,"\33[12;21H\33[1;35m%3d",sectors[sectno].planets[plnum]->yield[0]);
          strcat(buf,part);
          sprintf(part,"\33[13;21H\33[1;35m%3d",sectors[sectno].planets[plnum]->yield[1]);
          strcat(buf,part);
          sprintf(part,"\33[14;21H\33[1;35m%3d",sectors[sectno].planets[plnum]->yield[2]);
          strcat(buf,part);
          sprintf(part,"\33[15;21H\33[1;35m%3d",sectors[sectno].planets[plnum]->yield[3]);
          strcat(buf,part);
          sprintf(part,"\33[16;21H\33[1;35m%3d",sectors[sectno].planets[plnum]->yield[4]);
          strcat(buf,part);
          sprintf(part,"\33[12;27H\33[1;35m%13ld",sectors[sectno].planets[plnum]->stock[0]);
          strcat(buf,part);
          sprintf(part,"\33[13;27H\33[1;35m%13ld",sectors[sectno].planets[plnum]->stock[1]);
          strcat(buf,part);
          sprintf(part,"\33[14;27H\33[1;35m%13ld",sectors[sectno].planets[plnum]->stock[2]);
          strcat(buf,part);
          sprintf(part,"\33[15;27H\33[1;35m%13ld",sectors[sectno].planets[plnum]->stock[3]);
          strcat(buf,part);
          sprintf(part,"\33[16;27H\33[1;35m%13ld\33[0m",sectors[sectno].planets[plnum]->stock[4]);
          strcat(buf,part);
          prf(buf);
     }
     rstmbk();
     outprf(usrnum);
     return(plnum);
}

/* the planet right next to the ship, or -1 */
int nearplanet()
{
     int x;
     int i;
     struct vda *vda;
     int y;
     int sectno;

     vda=vdaptr;
     sectno=ships[vda->shipno]->sector;
     for (i=0;i < sectors[sectno].nplanets;i++) {
          x=sectors[sectno].planets[i]->x;
          y=sectors[sectno].planets[i]->y;
          if ((ships[vda->shipno]->x == x && ships[vda->shipno]->y-1 == y) || (ships[vda->shipno]->x == x && ships[vda->shipno]->y+1 == y) || (ships[vda->shipno]->x-1 == x && ships[vda->shipno]->y == y) || (ships[vda->shipno]->x+1 == x && ships[vda->shipno]->y == y)) {
               return(i);
          }
     }
     return(-1);
}

/* make the ruler in the story talk and blink */
void animate()
{
     struct vda *vda;

     vda=vdaptr;
     vda->now=hrtval();
     if (vda->now-vda->moved > 200000L) {
          vda->moved=hrtval();
          setmbk(pcmsg);
          if (!vda->talking) {
               vda->talking=1;
               prfmsg(MOUTH2);
          }
          else {
               vda->talking=0;
               prfmsg(MOUTH1);
          }
          outprf(usrnum);
          rstmbk();
     }
     if (!vda->blinking) {
          if (vda->now-vda->stared > 200000L) {
               vda->blinked=hrtval();
               vda->blinking=1;
               setmbk(pcmsg);
               if (random(2)) {
                    prfmsg(EYES3);
               }
               else {
                    prfmsg(EYES1);
               }
               outprf(usrnum);
               rstmbk();
          }
     }
     else if (vda->now-vda->blinked > 200000L) {
          vda->stared=hrtval();
          vda->blinking=0;
          setmbk(pcmsg);
          if (random(2)) {
               prfmsg(EYES1);
          }
          else {
               prfmsg(EYES2);
          }
          outprf(usrnum);
          rstmbk();
     }
}

/* leave the game */
void leavegame()
{
     usrptr->substt=ST_LEFT;
     btutrg(usrnum,0);
     clearscreen();
     prf(closesplit,usaptr->scnfse);
     prf("\33[0m\33[2J");
     outprf(usrnum);
     injacr();
}

/* put the cursor on a solar system */
char findsystem(int sectno)
{
     int i;
     int j;
     struct vda *vda;

     vda=vdaptr;
     for (j=0;j < 16;j++) {
          for (i=0;i < 48;i++) {
               if (sectno == 0) {
                    if (galmap[i][j] == 1 || galmap[i][j] == 2) {
                         vda->curx=i;
                         vda->cury=j;
                         return(1);
                    }
               }
               else if (galmap[i][j]/16 == sectno && (galmap[i][j]&15) != 15) {
                    vda->curx=i;
                    vda->cury=j;
                    return(1);
               }
          }
     }
     return(0);
}
