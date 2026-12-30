#include "pc.h"

/* draw the sysop's menu */
void sysopmenu()
{
     clearscreen();
     setmbk(pcmsg);
     prfmsg(SYSOPMNU);
     rstmbk();
}

/* sysop: show a ship to edit */
void editship()
{
     struct vda *vda;
     char men[40];
     char credits[40];
     char shields[40];
     char playerid[40];
     char buf[80];

     vda=vdaptr;
     clearscreen();
     setmbk(pcmsg);
     sprintf(men,"%ld",ships[vda->index]->men);
     sprintf(credits,"%ld",ships[vda->index]->credits);
     sprintf(shields,"%ld",ships[vda->index]->shields);
     sprintf(playerid,"%ld",ships[vda->index]->playerid);
     prfmsg(SYSOPSHP,vda->index,ships[vda->index]->userid,ships[vda->index]->active,ships[vda->index]->sector,ships[vda->index]->alias,playerid,ships[vda->index]->fuel,men,credits,shields,ships[vda->index]->weapon,ships[vda->index]->power);
     rstmbk();
     sprintf(buf,"\33[4;60HNumDays: %d",ships[vda->index]->daysheld);
     prf(buf);
     outprf(usrnum);
}

/* sysop: edit a planet; never written */
void editplanet()
{

}

/* sysop: show a starport to edit */
void editport()
{
     struct vda *vda;
     char holdprice[40];
     char shieldprice[40];
     char weaponprice[40];
     char laserprice[40];
     char plasmaprice[40];
     char ore1[40];
     char ore2[40];
     char ag1[40];
     char ag2[40];
     char gas[40];
     char workers[40];
     char holds[40];
     char fuel[40];

     vda=vdaptr;
     clearscreen();
     sprintf(holdprice,"%ld",ports[vda->index].holdprice);
     sprintf(shieldprice,"%ld",ports[vda->index].gear[0]);
     sprintf(weaponprice,"%ld",ports[vda->index].gear[1]);
     sprintf(laserprice,"%ld",ports[vda->index].gear[2]);
     sprintf(plasmaprice,"%ld",ports[vda->index].gear[3]);
     sprintf(ore1,"%ld",ports[vda->index].qty[0]);
     sprintf(ore2,"%ld",ports[vda->index].qty[1]);
     sprintf(ag1,"%ld",ports[vda->index].qty[2]);
     sprintf(ag2,"%ld",ports[vda->index].qty[3]);
     sprintf(gas,"%ld",ports[vda->index].qty[4]);
     sprintf(workers,"%ld",ports[vda->index].qty[5]);
     sprintf(holds,"%ld",ports[vda->index].qty[6]);
     sprintf(fuel,"%ld",ports[vda->index].qty[7]);
     setmbk(pcmsg);
     prfmsg(SYSOPSTP,vda->index,ports[vda->index].price[0],ore1,ports[vda->index].price[1],ore2,ports[vda->index].price[2],ag1,ports[vda->index].price[3],ag2,ports[vda->index].price[4],gas,ports[vda->index].price[5],workers,holdprice,holds,ports[vda->index].fuelprice,fuel,shieldprice,weaponprice,laserprice,plasmaprice);
     rstmbk();
     outprf(usrnum);
}

/* reset a ship */
void clearship(int shipno)
{
     int sectno;
     int x;
     int y;
     int i;

     sectno=ships[shipno]->sector;
     x=ships[shipno]->x;
     y=ships[shipno]->y;
     if (sectno >= 0 && sectno < 100 && x >= 0 && y >= 0) {
          sysmap[sectno]->cell[x][y]=0;
     }
     strcpy(ships[shipno]->alias,"x");
     ships[shipno]->playerid=0L;
     ships[shipno]->active=0;
     ships[shipno]->fuel=15000;
     ships[shipno]->men=500L;
     ships[shipno]->credits=0L;
     ships[shipno]->shields=250L;
     ships[shipno]->weapon=0;
     ships[shipno]->power=0;
     ships[shipno]->deaths=0;
     ships[shipno]->destroyed=0;
     ships[shipno]->port=-1;
     ships[shipno]->docked=0;
     ships[shipno]->holds[0].type=3;
     ships[shipno]->holds[0].qty=1500;
     for (i=1;i < 17;i++) {
          ships[shipno]->holds[i].type=-1;
          ships[shipno]->holds[i].qty=0;
     }
     saveship(shipno);
}
