#include "pc.h"

/* give a new player a ship: a dead one's or a new one */
void newship()
{
     int i;
     int slot;
     char reuse;
     struct vda *vda;
     char buf[80];

     vda=vdaptr;
     reuse=0;
     for (i=0;i < nships+1;i++) {
          if (ships[i]->playerid == 0L) {
               reuse=1;
               break;
          }
     }
     if (!reuse) {
          nships++;
          ships[nships]=alcmem(sizeof(struct ship));
          slot=nships;
     }
     else {
          slot=i;
          sprintf(buf,"Recycled shipId %d",i);
          shocst("PC: SHIP RECYCLED",buf);
     }
     ships[slot]->recno=0;
     ships[slot]->reserved=0L;
     strcpy(ships[slot]->userid,vda->userid);
     time(&ships[slot]->lastmove);
     ships[slot]->playerid=0L;
     ships[slot]->daysheld=0;
     ships[slot]->target=-1;
     ships[slot]->docked=0;
     ships[slot]->visible=1;
     ships[slot]->fuel=15000;
     ships[slot]->men=500L;
     ships[slot]->credits=0L;
     ships[slot]->shields=250L;
     ships[slot]->weapon=0;
     ships[slot]->power=0;
     ships[slot]->deaths=0;
     ships[slot]->defended=0;
     ships[slot]->destroyed=0;
     ships[slot]->deathtime=10L;
     ships[slot]->holds[0].type=3;
     ships[slot]->holds[0].qty=1500;
     for (i=1;i < 17;i++) {
          ships[slot]->holds[i].type=-1;
          ships[slot]->holds[i].qty=0;
     }
     ships[slot]->shipno=slot;
     vda->shipno=slot;
     if (!reuse) {
          setbtv(shpbtv);
          insbtv(ships[slot]);
          rstbtv();
     }
}

/* the place of the player's solar system on the galaxy map */
void findship(PCINT *x,PCINT *y)
{
     int i;
     int j;
     char found;
     struct vda *vda;

     found=0;
     vda=vdaptr;
     for (j=0;j < 16;j++) {
          for (i=0;i < 48;i++) {
               if (galmap[i][j]/16 == ships[vda->shipno]->sector) {
                    *x=i;
                    *y=j;
                    found=1;
               }
               if (found != 0) {
                    break;
               }
          }
     }
}

/* the place of a solar system on the galaxy map */
void findsector(int *x,int *y,int sectno)
{
     int i;
     int j;
     char found;

     found=0;
     for (j=0;j < 16;j++) {
          for (i=0;i < 48;i++) {
               if (galmap[i][j]/16 == sectno) {
                    *x=i;
                    *y=j;
                    found=1;
               }
               if (found != 0) {
                    break;
               }
          }
     }
}

/* move the ship on the galaxy map */
void drawship()
{
     int x;
     struct vda *vda;
     char color[10];
     int y;
     char buf[80];

     vda=vdaptr;
     x=ships[vda->shipno]->oldx;
     y=ships[vda->shipno]->oldy;
     ships[vda->shipno]->redraw=0;
     prf("\33[%d;%dH",y+2,x+2);
     drawsun(x,y);
     if (!ships[vda->shipno]->visible || (ships[vda->shipno]->visible != 0 && ships[vda->shipno]->moved != 0)) {
          if (ships[vda->shipno]->fuel < 3000) {
               strcpy(color,"\33[1;5;31m");
          }
          else {
               strcpy(color,"\33[1;32m");
          }
          sprintf(buf,"\33[%d;%dH%s\004\33[0m",ships[vda->shipno]->galy+2,ships[vda->shipno]->galx+2,color);
          prf(buf);
          if (ships[vda->shipno]->docked != 0 || ships[vda->shipno]->visible != 0) {
               prf("\a");
          }
     }
}

/* draw one cell of the galaxy map */
void drawsun(int x,int y)
{
     struct vda *vda;

     vda=vdaptr;
     if ((galmap[x][y]&15) == 1) {
          if (galmap[x][y]/16 == ships[vda->shipno]->sector) {
               prf("\33[1;37m*\33[0m");
          }
          else {
               prf("\33[1;34m\371");
          }
     }
     else if ((galmap[x][y]&15) == 2) {
          if (galmap[x][y]/16 == ships[vda->shipno]->sector) {
               prf("\33[1;37m*\33[0m");
          }
          else {
               prf("\33[1;36m\371");
          }
     }
     else if ((galmap[x][y]&15) == 15) {
          prf("\33[1;35m^\33[0m");
     }
     else {
          prf(" ");
     }
}

/* warn that there is little fuel */
void lowfuel()
{
     setmbk(pcmsg);
     prfmsg(LOWFUEL);
     rstmbk();
     outprf(usrnum);
}

/* the fuel ship arrives */
void refuel()
{
     int last;
     char done;
     struct vda *vda;
     char buf[120];

     vda=vdaptr;
     ships[vda->shipno]->fuel=ships[vda->shipno]->fuel+(int)(ports[0].holdprice/5L);
     time(&vda->fueled);
     done=0;
     last=15;
     do {
          if (ships[vda->shipno]->holds[last].type != -1) {
               ships[vda->shipno]->holds[last].type=-1;
               ships[vda->shipno]->holds[last].qty=0;
               sprintf(buf,"\33[1;32mA cargo hold was taken from your ship in exchange for fuel");
               addnews(vda->playerid,buf);
               done=1;
          }
          else {
               last--;
          }
          if (last < 1) {
               done=1;
          }
     } while (!done);
     sprintf(buf,"\33[22;1H\33[K\33[22;1H\33[1;32mFuel ship is refueling you... FOR A COST!");
     prf(buf);
     outprf(usrnum);
}

/* delete a ship's record */
void delship(int *shipno)
{
     setbtv(shpbtv);
     if (acqbtv(NULL,&shipno,1)) {
          delbtv();
     }
     rstbtv();
}
