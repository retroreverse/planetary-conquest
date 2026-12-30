#include "pc.h"

/* a key on the planet management screen */
void planetkeys(int key)
{
     struct vda *vda;

     vda=vdaptr;
     switch (key) {
     case 'L':
     case 'l':
          prf("\33[3;57H\33[1;37m   <P>rev    <N>ext   ");
          vda->line=0;
          vda->index=0;
          vda->listpos=(vda->page-1)*11;
          showlist();
          usrptr->substt=ST_PLANLIST;
          break;
     case '8':
     case CRSRUP:
          if (vda->count > 0) {
               movetask(-1);
               outprf(usrnum);
          }
          break;
     case '2':
     case CRSRDN:
          if (vda->count < 5) {
               movetask(1);
               outprf(usrnum);
          }
          break;
     case 'A':
     case 'a':
          prf("\33[1;36m\33[16;3HEnter Amount of Workers to Add:                      ");
          outprf(usrnum);
          usrptr->substt=ST_WORKERS;
          vda->buying=1;
          break;
     case 'R':
     case 'r':
          prf("\33[1;36m\33[16;3HEnter Amount of Workers to Remove:                   ");
          outprf(usrnum);
          usrptr->substt=ST_WORKERS;
          vda->buying=0;
          break;
     case 'N':
     case 'n':
          vda->amount=0L;
          prf("\33[19;1H\33[K\33[0;36mEnter new name of planet: ");
          outprf(usrnum);
          usrptr->substt=ST_PLANNAME;
          break;
     case 'X':
     case 'x':
          showgalaxy();
          outprf(usrnum);
          usrptr->substt=ST_GALAXY;
          break;
     }
}

/* a key in the list of owned planets */
void planetlistkeys(int key)
{
     struct vda *vda;

     vda=vdaptr;
     clearscreen();
     switch (key) {
     case '8':
     case CRSRUP:
          if (vda->index > 0) {
               movelist(-1);
          }
          break;
     case '2':
     case CRSRDN:
          if (vda->index < 10) {
               movelist(1);
          }
          break;
     case 16:
     case 'P':
     case 'p':
          if (vda->page > 1) {
               vda->page--;
               vda->index=0;
               vda->listpos=(vda->page-1)*11;
               showlist();
          }
          break;
     case 14:
     case 'N':
     case 'n':
          if (ships[vda->shipno]->active/11 > vda->page-1) {
               vda->page++;
               vda->index=0;
               vda->listpos=(vda->page-1)*11;
               showlist();
          }
          break;
     case '\r':
          vda->sector=(ships[vda->shipno]->planets[vda->listpos]&0xff00)>>8;
          vda->planet=ships[vda->shipno]->planets[vda->listpos]&0xff;
          setmbk(pcmsg);
          prfmsg(PLANMAN);
          rstmbk();
          showplanet();
          prf("\33[3;57H\33[1;37m   Planet Management  ");
          outprf(usrnum);
          break;
     case 'X':
     case 'x':
          setmbk(pcmsg);
          prfmsg(PLANMAN);
          rstmbk();
          showplanet();
          outprf(usrnum);
     }
}

/* draw the planet management screen */
void showplanet()
{
     int plnum;
     struct vda *vda;
     int sectno;
     long men;
     long people;
     char buf[160];
     char name[30];

     listowned();
     vda=vdaptr;
     clearscreen();
     vda->index=0;
     plnum=vda->planet;
     sectno=vda->sector;
     if (sectno >= 0 && sectno < 100) {
          strcpy(name,sectors[sectno].planets[plnum]->name);
          men=sectors[sectno].planets[plnum]->men;
          people=sectors[sectno].planets[plnum]->men+sectors[sectno].planets[plnum]->workers[0]+sectors[sectno].planets[plnum]->workers[1]+sectors[sectno].planets[plnum]->workers[2]+sectors[sectno].planets[plnum]->workers[3]+sectors[sectno].planets[plnum]->workers[4]+sectors[sectno].planets[plnum]->soldiers;
          sprintf(buf,"\33[1;32m\33[2;10H%-16s\33[3;10H%2d\33[14;18H%-13ld\33[15;22H%-13ld",name,sectno,people,men);
          prf(buf);
          sprintf(buf,"\33[7;17H\33[1;35m%3d\33[7;21H%13ld\33[7;35H%13ld\33[7;49H%7d",sectors[sectno].planets[plnum]->yield[0],sectors[sectno].planets[plnum]->workers[0],sectors[sectno].planets[plnum]->stock[0],sectors[sectno].planets[plnum]->food[0]);
          prf(buf);
          sprintf(buf,"\33[8;17H\33[1;35m%3d\33[8;21H%13ld\33[8;35H%13ld\33[8;49H%7d",sectors[sectno].planets[plnum]->yield[1],sectors[sectno].planets[plnum]->workers[1],sectors[sectno].planets[plnum]->stock[1],sectors[sectno].planets[plnum]->food[1]);
          prf(buf);
          sprintf(buf,"\33[9;17H\33[1;35m%3d\33[9;21H%13ld\33[9;35H%13ld\33[9;49H%7d",sectors[sectno].planets[plnum]->yield[2],sectors[sectno].planets[plnum]->workers[2],sectors[sectno].planets[plnum]->stock[2],sectors[sectno].planets[plnum]->food[2]);
          prf(buf);
          sprintf(buf,"\33[10;17H\33[1;35m%3d\33[10;21H%13ld\33[10;35H%13ld\33[10;49H%7d",sectors[sectno].planets[plnum]->yield[3],sectors[sectno].planets[plnum]->workers[3],sectors[sectno].planets[plnum]->stock[3],sectors[sectno].planets[plnum]->food[3]);
          prf(buf);
          sprintf(buf,"\33[11;17H\33[1;35m%3d\33[11;21H%13ld\33[11;35H%13ld\33[11;49H%7d",sectors[sectno].planets[plnum]->yield[4],sectors[sectno].planets[plnum]->workers[4],sectors[sectno].planets[plnum]->stock[4],sectors[sectno].planets[plnum]->food[4]);
          prf(buf);
          sprintf(buf,"\33[1;35m\33[12;21H%13ld",sectors[sectno].planets[plnum]->soldiers);
          prf(buf);
          usrptr->substt=ST_PLANET;
     }
     else {
          prf("\33[18;25H\33[1;5;33mYOU HAVE NO PLANETS TO MANAGE");
          setmbk(pcmsg);
          prfmsg(CONTINUE);
          rstmbk();
          vda->prevstate=ST_GALAXY;
          usrptr->substt=ST_GALAXYKEY;
     }
}

/* collect the planets the player owns */
void listowned()
{
     int nowned;
     int sectno;
     int i;
     struct vda *vda;

     vda=vdaptr;
     nowned=0;
     ships[vda->shipno]->active=0;
     memset(ships[vda->shipno]->planets,-1,1800);
     for (sectno=0;sectno < 100;sectno++) {
          for (i=0;i < sectors[sectno].nplanets;i++) {
               if (sectors[sectno].planets[i]->ownerid == vda->playerid) {
                    ships[vda->shipno]->planets[nowned]=sectno*256+i;
                    nowned++;
                    ships[vda->shipno]->active++;
               }
          }
     }
     if (nowned == 0) {
          ships[vda->shipno]->planets[nowned]=0;
          vda->sector=-1;
     }
     else {
          vda->sector=(ships[vda->shipno]->planets[vda->listpos]&0xff00)>>8;
     }
     vda->planet=ships[vda->shipno]->planets[vda->listpos]&0xff;
     ships[vda->shipno]->newplan=0;
}

/* show a page of the owned planets */
void showlist()
{
     int i;
     int sectno;
     struct vda *vda;
     int plnum;
     int savepos;
     char buf[80];
     char color[16];

     vda=vdaptr;
     clearscreen();
     savepos=vda->listpos;
     for (i=0;i < 11;i++) {
          if (ships[vda->shipno]->planets[(vda->page-1)*11+i] != -1) {
               sectno=(ships[vda->shipno]->planets[vda->listpos]&0xff00)>>8;
               plnum=ships[vda->shipno]->planets[vda->listpos]&0xff;
               if (i == 0) {
                    sprintf(color,"\33[1;33;42m");
               }
               else {
                    switch (sectors[sectno].planets[plnum]->kind) {
                    case 0:
                         sprintf(color,"\33[0;37;40m");
                         break;
                    case 1:
                         sprintf(color,"\33[0;33;40m");
                         break;
                    case 2:
                         sprintf(color,"\33[0;32;40m");
                         break;
                    case 3:
                         sprintf(color,"\33[1;31;40m");
                         break;
                    }
               }
               sprintf(buf,"\33[%d;57H%s %-17s %3d",vda->index+i+5,color,sectors[sectno].planets[plnum]->name,sectno);
               prf(buf);
               vda->listpos++;
          }
          else {
               prf("\33[0m\33[%d;57H %-17s    ",vda->index+i+5," ");
          }
     }
     vda->listpos=savepos;
     prf("\33[0;40m");
     outprf(usrnum);
}

/* move the bar in the list of owned planets */
void movelist(int dir)
{
     int plnum;
     int sectno;
     struct vda *vda;
     int line;
     char buf[80];
     char color[16];

     vda=vdaptr;
     clearscreen();
     line=vda->index;
     if (ships[vda->shipno]->planets[dir+(vda->page-1)*11+line] != -1) {
          sectno=(ships[vda->shipno]->planets[vda->listpos]&0xff00)>>8;
          plnum=ships[vda->shipno]->planets[vda->listpos]&0xff;
          switch (sectors[sectno].planets[plnum]->kind) {
          case 0:
               sprintf(color,"\33[0;37;40m");
               break;
          case 1:
               sprintf(color,"\33[0;33;40m");
               break;
          case 2:
               sprintf(color,"\33[0;32;40m");
               break;
          case 3:
               sprintf(color,"\33[1;31;40m");
               break;
          }
          sprintf(buf,"\33[%d;57H%s %-17s %3d",vda->index+5,color,sectors[sectno].planets[plnum]->name,sectno);
          prf(buf);
          vda->index+=dir;
          vda->listpos+=dir;
          sectno=(ships[vda->shipno]->planets[vda->listpos]&0xff00)>>8;
          plnum=ships[vda->shipno]->planets[vda->listpos]&0xff;
          sprintf(color,"\33[1;33;42m");
          sprintf(buf,"\33[%d;57H%s %-17s %3d",vda->index+5,color,sectors[sectno].planets[plnum]->name,sectno);
          prf(buf);
     }
     prf("\33[0;40m");
     outprf(usrnum);
}

/* move the bar in the list of tasks for workers */
void movetask(int dir)
{
     int task;
     struct vda *vda;
     char *list[6]={"Plasmanite","Stargorian","Farble Fruit","Cel. Cabbage","Hydro. Gas","Soldiers"};
     char buf[80];
     char color[16];

     vda=vdaptr;
     clearscreen();
     task=vda->count;
     strcpy(color,"\33[1;35;40m");
     sprintf(buf,"\33[%d;3H%s%-13s\33[0m",task+7,color,list[task]);
     prf(buf);
     task=vda->count+=dir;
     strcpy(color,"\33[1;37;45m");
     sprintf(buf,"\33[%d;3H%s%-13s\33[0m",task+7,color,list[task]);
     prf(buf);
     prf("\33[0;40m");
}

/* a key while giving workers another task */
void workerkeys(int key)
{
     struct vda *vda;

     vda=vdaptr;
     if (key == '\r') {
          vda->input[vda->line++]='/';
          vda->line=0;
          moveworkers();
     }
     else if (vda->line < 10 || key == '\b') {
          if (key == '\b') {
               if (vda->line > 0) {
                    vda->line--;
                    prf("\33[1D \33[1D");
               }
          }
          else if (key >= '0' && key <= '9') {
               vda->input[vda->line++]=(char)key;
               if (vda->buying != 0) {
                    prf("\33[16;%dH\33[1;33m%c",vda->line+34,key);
               }
               else {
                    prf("\33[16;%dH\33[1;33m%c",vda->line+37,key);
               }
          }
     }
     outprf(usrnum);
}

/* give a number of workers another task */
void moveworkers()
{
     struct vda *vda;
     long amount;
     long men;
     int plnum;
     int sectno;

     vda=vdaptr;
     amount=atol(vda->input);
     clearscreen();
     plnum=vda->planet;
     sectno=vda->sector;
     men=sectors[sectno].planets[plnum]->men;
     if (vda->buying != 0) {
          if (amount > men) {
               prf("\33[1;31m\33[16;3HYou Don't Have That Many Available Workers!          ");
          }
          else {
               switch (vda->count) {
               case 0:
                    sectors[sectno].planets[plnum]->workers[0]+=amount;
                    break;
               case 1:
                    sectors[sectno].planets[plnum]->workers[1]+=amount;
                    break;
               case 2:
                    sectors[sectno].planets[plnum]->workers[2]+=amount;
                    break;
               case 3:
                    sectors[sectno].planets[plnum]->workers[3]+=amount;
                    break;
               case 4:
                    sectors[sectno].planets[plnum]->workers[4]+=amount;
                    break;
               case 5:
                    if (sectors[sectno].planets[plnum]->soldiers+amount > 1000000000L) {
                         amount=1000000000L-sectors[sectno].planets[plnum]->soldiers;
                         sectors[sectno].planets[plnum]->soldiers=1000000000L;
                    }
                    else {
                         sectors[sectno].planets[plnum]->soldiers+=amount;
                    }
                    break;
               }
               sectors[sectno].planets[plnum]->men-=amount;
          }
     }
     else {
          switch (vda->count) {
          case 0:
               if (sectors[sectno].planets[plnum]->workers[0] < amount) {
                    prf("\33[1;31m\33[16;3HYou Don't Have That Many Mining Plasmanite Ore!      ");
               }
               else {
                    sectors[sectno].planets[plnum]->workers[0]-=amount;
                    sectors[sectno].planets[plnum]->men+=amount;
               }
               break;
          case 1:
               if (sectors[sectno].planets[plnum]->workers[1] < amount) {
                    prf("\33[1;31m\33[16;3HYou Don't Have That Many Mining Stargorian Ore!      ");
               }
               else {
                    sectors[sectno].planets[plnum]->workers[1]-=amount;
                    sectors[sectno].planets[plnum]->men+=amount;
               }
               break;
          case 2:
               if (sectors[sectno].planets[plnum]->workers[2] < amount) {
                    prf("\33[1;31m\33[16;3HYou Don't Have That Many Farming Farble Fruit!       ");
               }
               else {
                    sectors[sectno].planets[plnum]->workers[2]-=amount;
                    sectors[sectno].planets[plnum]->men+=amount;
               }
               break;
          case 3:
               if (sectors[sectno].planets[plnum]->workers[3] < amount) {
                    prf("\33[1;31m\33[16;3HYou Don't Have That Many Farming Celerian Cabbage!   ");
               }
               else {
                    sectors[sectno].planets[plnum]->workers[3]-=amount;
                    sectors[sectno].planets[plnum]->men+=amount;
               }
               break;
          case 4:
               if (sectors[sectno].planets[plnum]->workers[4] < amount) {
                    prf("\33[1;31m\33[16;3HYou Don't Have That Many Refining Hydrodylimic Gas   ");
               }
               else {
                    sectors[sectno].planets[plnum]->workers[4]-=amount;
                    sectors[sectno].planets[plnum]->men+=amount;
               }
               break;
          case 5:
               if (sectors[sectno].planets[plnum]->soldiers < amount) {
                    prf("\33[1;31m\33[16;3HYou Don't Have That Many Soldiers!                  ");
               }
               else {
                    sectors[sectno].planets[plnum]->soldiers-=amount;
                    sectors[sectno].planets[plnum]->men+=amount;
               }
               break;
          }
     }
     usrptr->substt=ST_PLANET;
     showplanet();
     outprf(usrnum);
}
