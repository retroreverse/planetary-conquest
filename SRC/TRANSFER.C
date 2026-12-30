#include "pc.h"

/* draw the screen to move cargo between ship and planet */
void transferscreen()
{
     int sectno;
     int plnum;
     struct vda *vda;
     int shipno;
     char buf[80];

     vda=vdaptr;
     shipno=vda->shipno;
     sectno=ships[shipno]->sector;
     plnum=nearplanet();
     setmbk(pcmsg);
     if (plnum == -1) {
          prfmsg(NOTCLOSE);
     }
     else if (sectors[sectno].planets[plnum]->ownerid != vda->playerid) {
          prfmsg(NOTYOURS);
     }
     else {
          prfmsg(CTRANS);
          prfmsg(CTMENU);
          sprintf(buf,"\33[3;11H\33[1;32m%s",sectors[sectno].planets[plnum]->name);
          prf(buf);
          vda->count=0;
          moveitem(0);
          countcargo();
          showcargo();
     }
     outprf(usrnum);
     rstmbk();
}

/* a key on the transfer screen */
void transferkeys(int key)
{
     struct vda *vda;

     vda=vdaptr;
     switch (key) {
     case '8':
     case CRSRUP:
          if (vda->count > 0) {
               moveitem(-1);
          }
          break;
     case '2':
     case CRSRDN:
          if (vda->count < 5) {
               moveitem(1);
          }
          break;
     case 'U':
     case 'u':
          if (ships[vda->shipno]->newplan != 0) {
               listowned();
          }
          prf("\33[16;2H\33[0m                                              \33[0m");
          prf("\33[17;2H\33[0m                                              \33[0m");
          vda->buying=1;
          askamount(vda->count);
          break;
     case 'D':
     case 'd':
          if (ships[vda->shipno]->newplan != 0) {
               listowned();
          }
          prf("\33[16;2H\33[0m                                              \33[0m");
          prf("\33[17;2H\33[0m                                              \33[0m");
          vda->buying=0;
          askamount(vda->count);
          break;
     case 'X':
     case 'x':
          showsystem();
          outprf(usrnum);
          usrptr->substt=ST_SYSTEM;
          break;
     }
}

/* move the bar in the list of cargo */
void moveitem(int dir)
{
     int item;
     struct vda *vda;
     char *list[7]={"Plasmanite Ore","Stargorian Ore","Farble Fruit","Celerian Cabbage","Hydrodylimic Gas","Avail. Workers","Satellites"};
     char buf[80];
     char color[16];

     vda=vdaptr;
     clearscreen();
     item=vda->count;
     strcpy(color,"\33[1;35;40m");
     sprintf(buf,"\33[%d;2H%s%-16s\33[0m",item+8,color,list[item]);
     prf(buf);
     item=(vda->count+=dir);
     strcpy(color,"\33[1;37;45m");
     sprintf(buf,"\33[%d;2H%s%-16s\33[0m",item+8,color,list[item]);
     prf(buf);
     prf("\33[0;40m");
     outprf(usrnum);
}

/* ask how much to move */
void askamount(int item)
{
     int sectno;
     int plnum;
     struct vda *vda;
     int shipno;
     long onship;
     long onplanet;
     long space;
     char name[18];
     char buf[120];

     vda=vdaptr;
     shipno=vda->shipno;
     sectno=ships[shipno]->sector;
     plnum=nearplanet();
     item++;
     if (!vda->buying) {
          switch (item) {
          case 1:
               onship=vda->cargo[0];
               break;
          case 2:
               onship=vda->cargo[1];
               break;
          case 3:
               onship=vda->cargo[2];
               break;
          case 4:
               onship=vda->cargo[3];
               break;
          case 5:
               onship=vda->cargo[4];
               break;
          case 6:
               onship=ships[shipno]->men;
               break;
          }
          itemname(name,item);
          if (onship == 0L) {
               sprintf(buf,"\33[16;2H\33[1;31mYou Don't Have Any %-16s \33[17;2HOn Your Ship!                                   ",name);
               prf(buf);
          }
          else {
               prf("\33[16;2H\33[1;32mEnter the amount of %-16s\33[17;2Hto transfer to your planet:                    ",name);
               usrptr->substt=ST_TRANSQTY;
          }
     }
     else {
          switch (item) {
          case 1:
               onplanet=sectors[sectno].planets[plnum]->stock[0];
               break;
          case 2:
               onplanet=sectors[sectno].planets[plnum]->stock[1];
               break;
          case 3:
               onplanet=sectors[sectno].planets[plnum]->stock[2];
               break;
          case 4:
               onplanet=sectors[sectno].planets[plnum]->stock[3];
               break;
          case 5:
               onplanet=sectors[sectno].planets[plnum]->stock[4];
               break;
          case 6:
               onplanet=sectors[sectno].planets[plnum]->men;
               break;
          }
          itemname(name,item);
          if (onplanet == 0L) {
               sprintf(buf,"\33[16;2H\33[1;31mYou Don't Have Any %-16s \33[17;2HOn Your Planet!                                 ",name);
               prf(buf);
          }
          else {
               switch (item) {
               case 1:
               case 2:
                    space=cargospace(item-1);
                    break;
               case 3:
               case 4:
                    space=cargospace(item-1);
                    break;
               case 5:
                    space=cargospace(item-1);
                    break;
               case 6:
                    space=25000L-ships[shipno]->men;
                    break;
               default:
                    space=0L;
                    break;
               }
               sprintf(buf,"\33[16;2H\33[1;32mEnter the amount of %-16s  \33[1;31m(%ld)\33[17;2H\33[1;32mto transfer to your ship:                      ",name,space);
               prf(buf);
               strcpy(vda->input,"");
               usrptr->substt=ST_TRANSQTY;
          }
     }
     outprf(usrnum);
}

/* type how much to move */
void amountkeys(int key)
{
     struct vda *vda;

     vda=vdaptr;
     if (key == '\r') {
          vda->input[vda->line++]=0;
          transfer(vda->count);
          outprf(usrnum);
     }
     else if (vda->line < 5 || key == '\b') {
          if (key == '\b') {
               if (vda->line > 0) {
                    vda->line--;
                    prf("\33[1D \33[1D");
                    outprf(usrnum);
               }
          }
          else if (key >= '0' && key <= '9') {
               vda->input[vda->line++]=(char)key;
               prf("\33[17;%dH\33[1;33m%c",vda->line+28,key);
               outprf(usrnum);
          }
     }
}

/* move cargo between ship and planet */
void transfer(int item)
{
     int i;
     int shipno;
     int sectno;
     int plnum;
     int limit;
     struct vda *vda;
     long onplanet;
     long amount;
     long onship;
     long aboard;
     long left;
     long moved;
     long space;
     char name[18];
     char buf[120];

     onplanet=0L;
     amount=0L;
     onship=0L;
     aboard=0L;
     left=0L;
     moved=0L;
     vda=vdaptr;
     shipno=vda->shipno;
     sectno=ships[shipno]->sector;
     plnum=nearplanet();
     moved=left=amount=atol(vda->input);
     item++;
     itemname(name,item);
     if (!vda->buying) {
          switch (item) {
          case 1:
               onship=vda->cargo[0];
               break;
          case 2:
               onship=vda->cargo[1];
               break;
          case 3:
               onship=vda->cargo[2];
               break;
          case 4:
               onship=vda->cargo[3];
               break;
          case 5:
               onship=vda->cargo[4];
               break;
          case 6:
               onship=ships[shipno]->men;
               break;
          }
          if (amount > onship) {
               sprintf(buf,"\33[16;2H\33[1;31mYou Don't Have That Much %-16s \33[17;2HOn Your Ship!                                   ",name);
               prf(buf);
               outprf(usrnum);
          }
          else {
               for (i=0;ships[shipno]->holds[i].type != -1 && left > 0L;i++) {
                    if (ships[shipno]->holds[i].type == item) {
                         if ((long)ships[shipno]->holds[i].qty >= left) {
                              ships[shipno]->holds[i].qty-=((int)left);
                              left=0L;
                         }
                         else {
                              left-=(long)ships[shipno]->holds[i].qty;
                              ships[shipno]->holds[i].qty=0;
                         }
                    }
                    if (ships[shipno]->holds[i].qty == 0) {
                         ships[shipno]->holds[i].type=0;
                    }
               }
               switch (item) {
               case 1:
                    sectors[sectno].planets[plnum]->stock[0]+=amount;
                    vda->cargo[0]-=amount;
                    break;
               case 2:
                    sectors[sectno].planets[plnum]->stock[1]+=amount;
                    vda->cargo[1]-=amount;
                    break;
               case 3:
                    sectors[sectno].planets[plnum]->stock[2]+=amount;
                    vda->cargo[2]-=amount;
                    break;
               case 4:
                    sectors[sectno].planets[plnum]->stock[3]+=amount;
                    vda->cargo[3]-=amount;
                    break;
               case 5:
                    sectors[sectno].planets[plnum]->stock[4]+=amount;
                    vda->cargo[4]-=amount;
                    break;
               case 6:
                    sectors[sectno].planets[plnum]->men+=amount;
                    ships[shipno]->men-=amount;
                    break;
               }
          }
     }
     else {
          switch (item) {
          case 1:
               onplanet=sectors[sectno].planets[plnum]->stock[0];
               limit=4500;
               break;
          case 2:
               onplanet=sectors[sectno].planets[plnum]->stock[1];
               limit=4500;
               break;
          case 3:
               onplanet=sectors[sectno].planets[plnum]->stock[2];
               limit=6000;
               break;
          case 4:
               onplanet=sectors[sectno].planets[plnum]->stock[3];
               limit=6000;
               break;
          case 5:
               onplanet=sectors[sectno].planets[plnum]->stock[4];
               limit=3500;
               break;
          case 6:
               onplanet=sectors[sectno].planets[plnum]->men;
               limit=1000;
               break;
          }
          space=cargospace(item-1);
          if (item != 6 && item != 9) {
               if (onplanet < amount) {
                    sprintf(buf,"\33[16;2H\33[1;31mYou Don't Have That Much %-16s \33[17;2HOn Your Planet!                                 ",name);
                    prf(buf);
                    outprf(usrnum);
               }
               else if (space < amount) {
                    sprintf(buf,"\33[16;2H\33[1;31mYou Don't Have Enough Cargo Space!             \33[17;2H                                               ");
                    prf(buf);
                    outprf(usrnum);
               }
               else {
                    for (i=0;ships[shipno]->holds[i].type != -1;i++) {
                         if (ships[shipno]->holds[i].type == item) {
                              if ((long)(limit-ships[shipno]->holds[i].qty) >= amount) {
                                   ships[shipno]->holds[i].qty+=((int)amount);
                                   break;
                              }
                              amount-=(long)(limit-ships[shipno]->holds[i].qty);
                              ships[shipno]->holds[i].qty=limit;
                         }
                         if (ships[shipno]->holds[i].type == 0) {
                              if ((long)limit < amount) {
                                   ships[shipno]->holds[i].qty=limit;
                                   amount-=(long)limit;
                                   ships[shipno]->holds[i].type=item;
                              }
                              else if (amount > 0L) {
                                   ships[shipno]->holds[i].qty+=((int)amount);
                                   ships[shipno]->holds[i].type=item;
                                   break;
                              }
                         }
                    }
                    switch (item) {
                    case 1:
                         sectors[sectno].planets[plnum]->stock[0]-=moved;
                         vda->cargo[0]+=moved;
                         break;
                    case 2:
                         sectors[sectno].planets[plnum]->stock[1]-=moved;
                         vda->cargo[1]+=moved;
                         break;
                    case 3:
                         sectors[sectno].planets[plnum]->stock[2]-=moved;
                         vda->cargo[2]+=moved;
                         break;
                    case 4:
                         sectors[sectno].planets[plnum]->stock[3]-=moved;
                         vda->cargo[3]+=moved;
                         break;
                    case 5:
                         sectors[sectno].planets[plnum]->stock[4]-=moved;
                         vda->cargo[4]+=moved;
                         break;
                    }
               }
          }
          else {
               switch (item) {
               case 6:
                    onplanet=sectors[sectno].planets[plnum]->men;
                    aboard=ships[shipno]->men;
                    break;
               }
               if (amount > onplanet) {
                    sprintf(buf,"\33[16;2H\33[1;31mYou Don't Have That Many %-16s \33[17;2HOn Your Planet!                                 ",name);
                    prf(buf);
                    outprf(usrnum);
               }
               else if (amount+aboard > 1000000000L) {
                    sprintf(buf,"\33[16;2H\33[1;31mYou Don't Have Room Your Ship For That Many %-16s                                 ",name);
                    prf(buf);
                    outprf(usrnum);
               }
               else {
                    switch (item) {
                    case 6:
                         if (ships[shipno]->men+sectors[sectno].planets[plnum]->men <= 25000L) {
                              sectors[sectno].planets[plnum]->men-=amount;
                              ships[shipno]->men+=amount;
                         }
                         else {
                              vda->amount2=25000L-ships[shipno]->men;
                              sectors[sectno].planets[plnum]->men-=vda->amount2;
                              ships[shipno]->men=25000L;
                              vda->amount2=0L;
                         }
                         break;
                    }
               }
          }
     }
     showcargo();
     usrptr->substt=ST_TRANSFER;
}

/* add up what the holds contain */
void countcargo()
{
     int i;
     int shipno;
     struct vda *vda;

     vda=vdaptr;
     shipno=vda->shipno;
     vda->cargo[0]=0L;
     vda->cargo[1]=0L;
     vda->cargo[2]=0L;
     vda->cargo[3]=0L;
     vda->cargo[4]=0L;
     for (i=0;ships[shipno]->holds[i].type != -1;i++) {
          switch (ships[shipno]->holds[i].type) {
          case 1:
               vda->cargo[0]+=(long)ships[shipno]->holds[i].qty;
               break;
          case 2:
               vda->cargo[1]+=(long)ships[shipno]->holds[i].qty;
               break;
          case 3:
               vda->cargo[2]+=(long)ships[shipno]->holds[i].qty;
               break;
          case 4:
               vda->cargo[3]+=(long)ships[shipno]->holds[i].qty;
               break;
          case 5:
               vda->cargo[4]+=(long)ships[shipno]->holds[i].qty;
               break;
          }
     }
}

/* show the ship's cargo */
void showcargo()
{
     int count;
     int plnum;
     struct vda *vda;
     int shipno;
     int sectno;
     char buf[200];

     count=0;
     vda=vdaptr;
     shipno=vda->shipno;
     sectno=ships[shipno]->sector;
     plnum=nearplanet();
     do {
     } while (ships[shipno]->holds[count++].type != -1);
     sprintf(buf,"\33[4;16H\33[1;32m%d",count-1);
     prf(buf);
     sprintf(buf,"\33[8;19H\33[1;35m%13ld\33[9;19H%13ld\33[10;19H%13ld\33[11;19H%13ld\33[12;19H%13ld\33[13;19H%13ld\33[14;19H",vda->cargo[0],vda->cargo[1],vda->cargo[2],vda->cargo[3],vda->cargo[4],ships[shipno]->men);
     prf(buf);
     sprintf(buf,"\33[8;35H%13ld\33[9;35H%13ld\33[10;35H%13ld\33[11;35H%13ld\33[12;35H%13ld\33[13;35H%13ld",sectors[sectno].planets[plnum]->stock[0],sectors[sectno].planets[plnum]->stock[1],sectors[sectno].planets[plnum]->stock[2],sectors[sectno].planets[plnum]->stock[3],sectors[sectno].planets[plnum]->stock[4],sectors[sectno].planets[plnum]->men);
     prf(buf);
     usrptr->substt=ST_TRANSFER;
}

/* the name of a kind of cargo */
void itemname(char *name,int item)
{
     switch (item) {
     case 1:
          strcpy(name,"Plasmanite Ore");
          break;
     case 2:
          strcpy(name,"Stargorian Ore");
          break;
     case 3:
          strcpy(name,"Farble Fruit");
          break;
     case 4:
          strcpy(name,"Celerian Cabbage");
          break;
     case 5:
          strcpy(name,"Hydrodylimic Gas");
          break;
     case 6:
          strcpy(name,"Workers");
          break;
     case 9:
          strcpy(name,"Satellites");
          break;
     }
}
