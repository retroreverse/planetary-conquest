#include "pc.h"

/* draw the starport */
void portscreen()
{
     int x;
     int y;
     struct vda *vda;

     vda=vdaptr;
     clearscreen();
     clearport();
     setmbk(pcmsg);
     prfmsg(CLEAR1);
     prfmsg(SBASE);
     prfmsg(SBMENU);
     rstmbk();
     x=ships[vda->shipno]->x;
     y=ships[vda->shipno]->y;
     portmap[ships[vda->shipno]->port]->cell[x][y]=SHIPCHR;
     outprf(usrnum);
     usrptr->substt=ST_PORT;
}

/* make a face talk and blink */
void animateface(int eyes,int mouth,int talk,int ntalk)
{
     struct vda *vda;

     clearscreen();
     vda=vdaptr;
     setmbk(pcmsg);
     time(&vda->now);
     if (vda->now-vda->moved > 5L) {
          time(&vda->moved);
          if (!vda->talking) {
               vda->talking=1;
               prfmsg(mouth);
               if (talk != 0) {
                    prfmsg(talk+random(ntalk));
               }
          }
          else {
               vda->talking=0;
               prfmsg(mouth+1);
          }
          outprf(usrnum);
          rstmbk();
     }
     if (!vda->blinking) {
          if (vda->now-vda->stared > 3L) {
               time(&vda->blinked);
               vda->blinking=1;
               setmbk(pcmsg);
               prfmsg(eyes+random(3));
               outprf(usrnum);
               rstmbk();
          }
     }
     else if (vda->now-vda->blinked > 2L) {
          time(&vda->stared);
          vda->blinking=0;
          setmbk(pcmsg);
          prfmsg(eyes+3);
          outprf(usrnum);
          rstmbk();
     }
}

/* a key in the store */
void storekeys(int key)
{
     struct vda *vda;

     vda=vdaptr;
     switch (key) {
     case '8':
     case CRSRUP:
          if (vda->index > 0) {
               storelist(-1,TRDRLSTA);
          }
          break;
     case '2':
     case CRSRDN:
          if (vda->index < 7) {
               storelist(1,TRDRLSTA);
          }
          break;
     case 'B':
     case 'b':
          vda->buying=1;
          usrptr->substt=ST_STOREQTY;
          askbuy();
          break;
     case 'S':
     case 's':
          vda->buying=0;
          usrptr->substt=ST_STOREQTY;
          asksell();
          break;
     case 'C':
     case 'c':
          shipstatus();
          break;
     case 'X':
     case 'x':
          setmbk(pcmsg);
          prfmsg(FRAME);
          rstmbk();
          portscreen();
          break;
     }
}

/* move the bar in the list of goods */
void storelist(int dir,int firstmsg)
{
     int i;
     struct vda *vda;
     char buf[80];
     char color[16];

     clearscreen();
     vda=vdaptr;
     setmbk(pcmsg);
     if (dir == 0) {
          vda->index=0;
          for (i=0;i < 10;i++) {
               if (i == 0) {
                    strcpy(color,"\33[1;33;42m");
               }
               else {
                    strcpy(color,"\33[0;32;40m");
               }
               sprintf(buf,"\33[%d;3H%s %-23s",i+7,color,getmsg(firstmsg+i));
               prf(buf);
          }
     }
     else {
          i=vda->index;
          strcpy(color,"\33[0;32;40m");
          sprintf(buf,"\33[%d;3H%s %-23s\33[0m",i+7,color,getmsg(firstmsg+i));
          prf(buf);
          i=vda->index+=dir;
          strcpy(color,"\33[1;33;42m");
          sprintf(buf,"\33[%d;3H%s %-23s\33[0m",i+7,color,getmsg(firstmsg+i));
          prf(buf);
     }
     prf("\33[0;40m");
     outprf(usrnum);
     rstmbk();
}

/* can this quantity be bought or sold? */
char pricecheck()
{
     int nholds;
     int port;
     struct vda *vda;
     long instock;
     long held;
     long amount;
     long price;
     char ok;
     char buf[80];

     clearscreen();
     vda=vdaptr;
     port=ships[vda->shipno]->port;
     amount=atol(vda->input);
     setmbk(pcmsg);
     prfmsg(SPCLR);
     rstmbk();
     outprf(usrnum);
     switch (vda->index) {
     case 0:
          instock=ports[port].qty[0];
          price=(long)ports[port].price[0];
          break;
     case 1:
          instock=ports[port].qty[1];
          price=(long)ports[port].price[1];
          break;
     case 2:
          instock=ports[port].qty[2];
          price=(long)ports[port].price[2];
          break;
     case 3:
          instock=ports[port].qty[3];
          price=(long)ports[port].price[3];
          break;
     case 4:
          instock=ports[port].qty[4];
          price=(long)ports[port].price[4];
          break;
     case 5:
          instock=ports[port].qty[5];
          price=(long)ports[port].price[5];
          break;
     case 6:
          instock=ports[port].qty[6];
          price=ports[port].holdprice;
          break;
     case 7:
          instock=ports[port].qty[7];
          price=(long)ports[port].fuelprice;
          break;
     }
     if (vda->buying != 0) {
          if (instock <= 0L) {
               setmbk(pcmsg);
               prfmsg(OUTOSTK);
               rstmbk();
               outprf(usrnum);
               ok=0;
          }
          else if (instock < amount) {
               sprintf(buf,"%ld",instock);
               setmbk(pcmsg);
               prfmsg(LOWSTK,buf);
               rstmbk();
               outprf(usrnum);
               ok=0;
          }
          else {
               vda->price=amount*price;
               vda->qty=amount;
               if (ships[vda->shipno]->credits >= vda->price) {
                    sprintf(buf,"%ld",vda->price);
                    setmbk(pcmsg);
                    prfmsg(SPCOST,buf);
                    prfmsg(SPYESNO);
                    rstmbk();
                    outprf(usrnum);
                    ok=1;
               }
               else {
                    setmbk(pcmsg);
                    prfmsg(LOWCRED);
                    rstmbk();
                    outprf(usrnum);
                    ok=0;
               }
          }
     }
     else {
          if (vda->index < 5) {
               held=cargoheld(vda->index);
          }
          else if (vda->index == 5) {
               held=ships[vda->shipno]->men;
          }
          else if (vda->index == 6) {
               nholds=0;
               do {
               } while (ships[vda->shipno]->holds[nholds++].type != -1);
               nholds--;
               held=(long)nholds;
          }
          else if (vda->index == 7) {
               held=(long)ships[vda->shipno]->fuel;
          }
          if (held < amount) {
               setmbk(pcmsg);
               prfmsg(LOWSTUF);
               rstmbk();
               outprf(usrnum);
               ok=0;
          }
          else if (vda->index == 6 && held == amount) {
               setmbk(pcmsg);
               prfmsg(SPLAST1);
               rstmbk();
               outprf(usrnum);
               ok=0;
          }
          else {
               price=price/2L;
               vda->price=amount*price;
               vda->qty=amount;
               sprintf(buf,"%ld",vda->price);
               setmbk(pcmsg);
               prfmsg(SPPAY,buf);
               prfmsg(SPYESNO);
               rstmbk();
               outprf(usrnum);
               ok=1;
          }
     }
     outprf(usrnum);
     return(ok);
}

/* ask how much to buy */
void askbuy()
{
     int room;
     int port;
     struct vda *vda;
     char buf[100];
     char afford[100];

     vda=vdaptr;
     port=ships[vda->shipno]->port;
     prf("\33[19;1H\33[K");
     prf("\33[20;1H\33[K");
     prf("\33[21;1H\33[K");
     prf("\33[22;1H\33[K");
     switch (vda->index) {
     case 0:
          sprintf(buf,"\33[19;1H\33[1;32mPlasmanite currently costs %d credits per milidran",ports[port].price[0]);
          sprintf(afford,"\33[20;1H\33[1;32mYou can afford %ld",ships[vda->shipno]->credits/(long)ports[port].price[0]);
          break;
     case 1:
          sprintf(buf,"\33[19;1H\33[1;32mStargorian Ore currently costs %d credits per milidran",ports[port].price[1]);
          sprintf(afford,"\33[20;1H\33[1;32mYou can afford %ld",ships[vda->shipno]->credits/(long)ports[port].price[1]);
          break;
     case 2:
          sprintf(buf,"\33[19;1H\33[1;32mFarble Fruit currently costs %d credits per cubic mika",ports[port].price[2]);
          sprintf(afford,"\33[20;1H\33[1;32mYou can afford %ld",ships[vda->shipno]->credits/(long)ports[port].price[2]);
          break;
     case 3:
          sprintf(buf,"\33[19;1H\33[1;32mCelarian Cabbage currently costs %d credits per cubic mika",ports[port].price[3]);
          sprintf(afford,"\33[20;1H\33[1;32mYou can afford %ld",ships[vda->shipno]->credits/(long)ports[port].price[3]);
          break;
     case 4:
          sprintf(buf,"\33[19;1H\33[1;32mHydrodylimic Gas currently costs %d credits per baktare",ports[port].price[4]);
          sprintf(afford,"\33[20;1H\33[1;32mYou can afford %ld",ships[vda->shipno]->credits/(long)ports[port].price[4]);
          break;
     case 5:
          room=25000-((int)ships[vda->shipno]->men);
          sprintf(buf,"\33[19;1H\33[1;32mWorkers currently costs %d credits each",ports[port].price[5]);
          sprintf(afford,"\33[20;1H\33[1;32mYou can afford %ld and hold %d more.",ships[vda->shipno]->credits/(long)ports[port].price[5],room);
          break;
     case 6:
          room=0;
          do {
          } while (ships[vda->shipno]->holds[room++].type != -1);
          room--;
          room=16-room;
          sprintf(buf,"\33[19;1H\33[1;32mCargo Hold currently costs %ld credits each",ports[port].holdprice);
          sprintf(afford,"\33[20;1H\33[1;32mYou can afford %ld and hold %d more.",ships[vda->shipno]->credits/ports[port].holdprice,room);
          break;
     case 7:
          sprintf(buf,"\33[19;1H\33[1;32mFuel currently costs %d credits per unit",ports[port].fuelprice);
          sprintf(afford,"\33[20;1H\33[1;32mYou can afford %ld and hold %d more.",ships[vda->shipno]->credits/(long)ports[port].fuelprice,30000-ships[vda->shipno]->fuel);
          break;
     }
     prf(buf);
     prf(afford);
     setmbk(pcmsg);
     prfmsg(SPBUY);
     rstmbk();
     outprf(usrnum);
}

/* ask how much to sell */
void asksell()
{
     int port;
     long now;
     long held;
     struct vda *vda;
     char refused;
     char buf[100];
     char unit[12];

     vda=vdaptr;
     port=ships[vda->shipno]->port;
     prf("\33[19;1H\33[K");
     prf("\33[20;1H\33[K");
     prf("\33[21;1H\33[K");
     prf("\33[22;1H\33[K");
     refused=0;
     switch (vda->index) {
     case 0:
          sprintf(buf,"\33[19;1H\33[1;32mPlasmanite buy-back value is %d credits per milidran",ports[port].price[0]/2);
          strcpy(unit,"Milidrans");
          held=cargoheld(vda->index);
          break;
     case 1:
          sprintf(buf,"\33[19;1H\33[1;32mStargorian Ore buy-back value is %d credits per milidran",ports[port].price[1]/2);
          strcpy(unit,"Milidrans");
          held=cargoheld(vda->index);
          break;
     case 2:
          sprintf(buf,"\33[19;1H\33[1;32mFarble Fruit buy-back value is %d credits per cubic mika",ports[port].price[2]/2);
          strcpy(unit,"Cubic Mikas");
          held=cargoheld(vda->index);
          break;
     case 3:
          sprintf(buf,"\33[19;1H\33[1;32mCelarian Cabbage buy-back value is %d credits per cubic mika",ports[port].price[3]/2);
          strcpy(unit,"Cubic Mikas");
          held=cargoheld(vda->index);
          break;
     case 4:
          sprintf(buf,"\33[19;1H\33[1;32mHydrodylimic Gas buy back value is %d credits per baktare",ports[port].price[4]/2);
          strcpy(unit,"Baktares");
          held=cargoheld(vda->index);
          break;
     case 5:
          sprintf(buf,"\33[19;1H\33[1;32mWorkers buy back value is %d credits each!",ports[port].price[5]/2);
          strcpy(unit,"Each");
          break;
     case 6:
          sprintf(buf,"\33[19;1H\33[1;32mCargo Hold buy back value is %ld credits each!",ports[port].holdprice/2L);
          break;
     case 7:
          time(&now);
          if (vda->fueled+21600L > now) {
               sprintf(buf,"\33[20;1H\33[0;32m\a\aWe are not accepting fuel at the moment");
               prf(buf);
               refused=1;
               usrptr->substt=ST_STORE;
          }
          else {
               sprintf(buf,"\33[19;1H\33[1;32mFuel buy back value is %d credits each!",ports[port].fuelprice/2);
               strcpy(unit,"Unit");
               held=cargoheld(vda->index);
          }
          break;
     }
     prf(buf);
     if (vda->index < 5) {
          sprintf(buf,"\33[20;1H\33[1;32mYou Have %ld %s In Your Cargo Holds\33[K",held,unit);
          prf(buf);
     }
     else if (vda->index == 5) {
          held=ships[vda->shipno]->men;
     }
     if (vda->index == 6) {
          sprintf(buf,"\33[20;1H\33[1;32mDon't forget to sell the contents first.\33[K");
          prf(buf);
     }
     if (vda->index == 7 && !refused) {
          sprintf(buf,"\33[20;1H\33[1;32mYou Have %ld %s\33[K",held,unit);
          prf(buf);
     }
     if (!refused) {
          setmbk(pcmsg);
          prfmsg(SPSELL);
          rstmbk();
     }
     outprf(usrnum);
}

/* buy or sell after a yes */
char trade(int key)
{
     int i;
     int port;
     struct vda *vda;
     int nholds;
     char done;
     long space;
     char buf[80];

     vda=vdaptr;
     port=ships[vda->shipno]->port;
     if (key < 256) {
          switch (key) {
          case 'Y':
          case 'y':
               prf("\33[19;1H\33[K");
               prf("\33[20;1H\33[K");
               prf("\33[21;1H\33[K");
               prf("\33[22;1H\33[K");
               if (vda->buying != 0) {
                    if (vda->index < 5) {
                         space=cargospace(vda->index);
                         if (vda->qty > space) {
                              setmbk(pcmsg);
                              prfmsg(NOCSPACE);
                              rstmbk();
                              outprf(usrnum);
                              vda->refused=1;
                         }
                         else {
                              loadcargo(vda->index);
                              ships[vda->shipno]->credits-=vda->price;
                              sprintf(buf,"\33[19;1H\33[0;32mYou have \33[1;32m%ld \33[0;32mcredits!\33[0m",ships[vda->shipno]->credits);
                              prf(buf);
                              switch (vda->index) {
                              case 0:
                                   ports[port].qty[0]-=vda->qty;
                                   break;
                              case 1:
                                   ports[port].qty[1]-=vda->qty;
                                   break;
                              case 2:
                                   ports[port].qty[2]-=vda->qty;
                                   break;
                              case 3:
                                   ports[port].qty[3]-=vda->qty;
                                   break;
                              case 4:
                                   ports[port].qty[4]-=vda->qty;
                                   break;
                              }
                              setmbk(pcmsg);
                              prfmsg(SPCLR);
                              rstmbk();
                              outprf(usrnum);
                         }
                    }
                    else if (vda->index == 5) {
                         if (vda->qty+ships[vda->shipno]->men > 25000L) {
                              setmbk(pcmsg);
                              prfmsg(NOSPACE);
                              rstmbk();
                              outprf(usrnum);
                              vda->refused=1;
                         }
                         else {
                              ships[vda->shipno]->credits-=vda->price;
                              prf("\33[19;1H\33[K");
                              sprintf(buf,"\33[19;1H\33[0;32mYou have \33[1;32m%ld \33[0;32mcredits!\33[0m",ships[vda->shipno]->credits);
                              prf(buf);
                              ships[vda->shipno]->men+=vda->qty;
                              ports[port].qty[5]-=vda->qty;
                         }
                    }
                    else if (vda->index == 6) {
                         nholds=0;
                         do {
                         } while (ships[vda->shipno]->holds[nholds++].type != -1);
                         nholds--;
                         if (vda->qty+(long)nholds > 16L) {
                              setmbk(pcmsg);
                              prfmsg(IIMNYHLD);
                              rstmbk();
                              outprf(usrnum);
                              vda->refused=1;
                         }
                         else {
                              ships[vda->shipno]->credits-=vda->price;
                              prf("\33[19;1H\33[K");
                              sprintf(buf,"\33[19;1H\33[0;32mYou have \33[1;32m%ld \33[0;32mcredits!\33[0m",ships[vda->shipno]->credits);
                              prf(buf);
                              for (i=nholds;(long)nholds+vda->qty > (long)i;i++) {
                                   ships[vda->shipno]->holds[i].type=0;
                                   ships[vda->shipno]->holds[i].qty=0;
                              }
                              ports[port].qty[6]-=vda->qty;
                         }
                    }
                    else if (vda->index == 7) {
                         if (vda->qty+(long)ships[vda->shipno]->fuel > 30000L) {
                              setmbk(pcmsg);
                              prfmsg(NOSPACE);
                              rstmbk();
                              outprf(usrnum);
                              vda->refused=1;
                         }
                         else {
                              ships[vda->shipno]->credits-=vda->price;
                              prf("\33[19;1H\33[K");
                              sprintf(buf,"\33[19;1H\33[0;32mYou have \33[1;32m%ld \33[0;32mcredits!\33[0m",ships[vda->shipno]->credits);
                              prf(buf);
                              ships[vda->shipno]->fuel=ships[vda->shipno]->fuel+((int)vda->qty);
                              ports[port].qty[7]-=vda->qty;
                         }
                    }
               }
               else {
                    if (vda->index < 5) {
                         unloadcargo(vda->index);
                    }
                    else if (vda->index == 5) {
                         ships[vda->shipno]->men-=vda->qty;
                    }
                    else if (vda->index == 6) {
                         nholds=0;
                         do {
                         } while (ships[vda->shipno]->holds[nholds++].type != -1);
                         nholds-=2;
                         for (i=nholds;(long)nholds-vda->qty < (long)i;i--) {
                              ships[vda->shipno]->holds[i].type=-1;
                              ships[vda->shipno]->holds[i].qty=0;
                         }
                    }
                    else if (vda->index == 7) {
                         ships[vda->shipno]->fuel=ships[vda->shipno]->fuel-((int)vda->qty);
                    }
                    ships[vda->shipno]->credits+=vda->price;
                    prf("\33[19;1H\33[K");
                    sprintf(buf,"\33[19;1H\33[0;32mYou have \33[1;32m%ld \33[0;32mcredits!\33[0m",ships[vda->shipno]->credits);
                    prf(buf);
                    switch (vda->index) {
                    case 0:
                         if (ports[port].qty[0] < 1000000000L) {
                              ports[port].qty[0]+=vda->qty;
                         }
                         break;
                    case 1:
                         if (ports[port].qty[1] < 1000000000L) {
                              ports[port].qty[1]+=vda->qty;
                         }
                         break;
                    case 2:
                         if (ports[port].qty[2] < 1000000000L) {
                              ports[port].qty[2]+=vda->qty;
                         }
                         break;
                    case 3:
                         if (ports[port].qty[3] < 1000000000L) {
                              ports[port].qty[3]+=vda->qty;
                         }
                         break;
                    case 4:
                         if (ports[port].qty[4] < 1000000000L) {
                              ports[port].qty[4]+=vda->qty;
                         }
                         break;
                    case 5:
                         if (ports[port].qty[5] < 1000000000L) {
                              ports[port].qty[5]+=vda->qty;
                         }
                         break;
                    case 6:
                         if (ports[port].qty[6] < 1000000000L) {
                              ports[port].qty[6]+=vda->qty;
                         }
                         break;
                    case 7:
                         if (ports[port].qty[7] < 1000000000L) {
                              ports[port].qty[7]+=vda->qty;
                         }
                         break;
                    }
                    setmbk(pcmsg);
                    prfmsg(SPCLR);
                    rstmbk();
                    outprf(usrnum);
               }
               done=1;
               break;
          case 'N':
          case 'n':
               setmbk(pcmsg);
               prfmsg(SPCLR);
               rstmbk();
               outprf(usrnum);
               done=1;
               break;
          default:
               done=0;
               break;
          }
          outprf(usrnum);
     }
     return(done);
}

/* how much more of an item the ship can hold */
long cargospace(int item)
{
     int i;
     int shipno;
     int limit;
     long space;
     struct vda *vda;

     i=0;
     space=0L;
     item++;
     vda=vdaptr;
     shipno=vda->shipno;
     switch (item) {
     case 1:
     case 2:
          limit=4500;
          break;
     case 3:
     case 4:
          limit=6000;
          break;
     case 5:
          limit=3500;
          break;
     }
     for (;ships[shipno]->holds[i].type != -1;i++) {
          if (ships[shipno]->holds[i].type == item) {
               space+=(long)(limit-ships[shipno]->holds[i].qty);
          }
          else if (ships[shipno]->holds[i].type == 0) {
               space+=(long)limit;
          }
     }
     return(space);
}

/* put goods in the cargo holds */
void loadcargo(int item)
{
     int i;
     int limit;
     int shipno;
     long left;
     struct vda *vda;

     i=0;
     vda=vdaptr;
     shipno=vda->shipno;
     item++;
     left=vda->qty;
     switch (item) {
     case 1:
     case 2:
          limit=4500;
          break;
     case 3:
     case 4:
          limit=6000;
          break;
     case 5:
          limit=3500;
          break;
     }
     for (;ships[shipno]->holds[i].type != -1 && i < 16;i++) {
          if (ships[shipno]->holds[i].type == item && left > 0L) {
               if ((long)(limit-ships[shipno]->holds[i].qty) >= left) {
                    ships[shipno]->holds[i].qty+=((int)left);
                    left=0L;
               }
               else {
                    left-=(long)(limit-ships[shipno]->holds[i].qty);
                    ships[shipno]->holds[i].qty=limit;
               }
          }
          else if (ships[shipno]->holds[i].type == 0 && left > 0L) {
               if ((long)limit < left) {
                    ships[shipno]->holds[i].qty=limit;
                    left-=(long)limit;
                    ships[shipno]->holds[i].type=item;
               }
               else {
                    ships[shipno]->holds[i].qty+=((int)left);
                    ships[shipno]->holds[i].type=item;
                    left=0L;
               }
          }
     }
}

/* how much of an item the ship holds */
long cargoheld(int item)
{
     int i;
     int shipno;
     long held;
     struct vda *vda;

     held=0L;
     vda=vdaptr;
     shipno=vda->shipno;
     item++;
     if (item == 8) {
          held=(long)ships[shipno]->fuel;
     }
     else if (item == 7) {
          i=0;
          do {
          } while (ships[shipno]->holds[i++].type != -1);
          held=(long)(i-1);
     }
     else {
          for (i=0;ships[shipno]->holds[i].type != -1;i++) {
               if (ships[shipno]->holds[i].type == item) {
                    held+=(long)ships[shipno]->holds[i].qty;
               }
          }
     }
     return(held);
}

/* take goods out of the cargo holds */
void unloadcargo(int item)
{
     int i;
     int shipno;
     long left;
     struct vda *vda;

     i=0;
     left=0L;
     vda=vdaptr;
     shipno=vda->shipno;
     item++;
     left=vda->qty;
     for (;ships[shipno]->holds[i].type != -1 && left > 0L;i++) {
          if (ships[shipno]->holds[i].type == item) {
               if ((long)ships[shipno]->holds[i].qty > left) {
                    ships[shipno]->holds[i].qty-=((int)left);
                    left=0L;
               }
               else {
                    if ((long)ships[shipno]->holds[i].qty == left) {
                         ships[shipno]->holds[i].qty=0;
                         ships[shipno]->holds[i].type=0;
                         left=0L;
                         continue;
                    }
                    left-=(long)ships[shipno]->holds[i].qty;
                    ships[shipno]->holds[i].qty=0;
                    ships[shipno]->holds[i].type=0;
               }
          }
     }
}

/* show the ship's status and cargo */
void shipstatus()
{
     int shipno;
     struct vda *vda;
     int nholds;
     long held;
     char ore1[30];
     char ore2[30];
     char ag1[30];
     char ag2[30];
     char gas[30];
     char men[30];
     char weapon[30];
     char shields[30];
     char credits[30];

     vda=vdaptr;
     shipno=vda->shipno;
     setmbk(pcmsg);
     held=cargoheld(0);
     sprintf(ore1,"%ld",held);
     held=cargoheld(1);
     sprintf(ore2,"%ld",held);
     held=cargoheld(2);
     sprintf(ag1,"%ld",held);
     held=cargoheld(3);
     sprintf(ag2,"%ld",held);
     held=cargoheld(4);
     sprintf(gas,"%ld",held);
     sprintf(men,"%ld",ships[shipno]->men);
     switch (ships[shipno]->weapon) {
     case 0:
          sprintf(weapon,"None");
          break;
     case 1:
          sprintf(weapon,"+%d Laser Cannon",ships[shipno]->power);
          break;
     case 2:
          sprintf(weapon,"+%d Plasma Beam",ships[shipno]->power);
          break;
     }
     nholds=numholds(shipno);
     sprintf(shields,"%ld",ships[shipno]->shields);
     sprintf(credits,"%ld",ships[shipno]->credits);
     prfmsg(DISCARGO,ore1,gas,weapon,ore2,men,shields,ag1,nholds,ag2,ships[shipno]->fuel,credits);
     rstmbk();
     outprf(usrnum);
}

/* a key in the ship yard */
void yardkeys(int key)
{
     struct vda *vda;

     vda=vdaptr;
     switch (key) {
     case '8':
     case CRSRUP:
          if (vda->index > 0) {
               storelist(-1,WEAPLSTA);
          }
          break;
     case '2':
     case CRSRDN:
          if (vda->index < 3) {
               storelist(1,WEAPLSTA);
          }
          break;
     case 'B':
     case 'b':
          askbuygear();
          break;
     case 'S':
     case 's':
          asksellgear();
          break;
     case 'C':
     case 'c':
          shipstatus();
          break;
     case 'X':
     case 'x':
          setmbk(pcmsg);
          prfmsg(FRAME);
          rstmbk();
          portscreen();
          break;
     }
}

/* ask how much gear to buy */
void askbuygear()
{
     int port;
     struct vda *vda;
     char buf[100];
     char afford[100];

     vda=vdaptr;
     port=ships[vda->shipno]->port;
     prf("\33[19;1H\33[K");
     prf("\33[20;1H\33[K");
     prf("\33[21;1H\33[K");
     prf("\33[22;1H\33[K");
     afford[0]=0;
     switch (vda->index) {
     case 0:
          sprintf(buf,"\33[19;1H\33[1;32mShield Power Modules cost %ld each.",ports[port].gear[0]);
          sprintf(afford,"\33[20;1H\33[1;32mYou can afford %ld",ships[vda->shipno]->credits/ports[port].gear[0]);
          break;
     case 1:
          sprintf(buf,"\33[19;1H\33[1;32mA Laser Cannon costs %ld.",ports[port].gear[2]);
          break;
     case 2:
          sprintf(buf,"\33[19;1H\33[1;32mPlasma Beam costs %ld.",ports[port].gear[3]);
          break;
     case 3:
          sprintf(buf,"\33[19;1H\33[1;32mWeapon Power Modules cost %ld each.",ports[port].gear[1]);
          sprintf(afford,"\33[20;1H\33[1;32mYou can afford %ld",ships[vda->shipno]->credits/ports[port].gear[1]);
          break;
     }
     prf(buf);
     prf(afford);
     if (vda->index != 1 && vda->index != 2) {
          setmbk(pcmsg);
          prfmsg(SPBUY);
          rstmbk();
          usrptr->substt=ST_GEARQTY;
     }
     else {
          if (vda->index == 1) {
               vda->price=ports[port].gear[2];
          }
          else {
               vda->price=ports[port].gear[3];
          }
          if (ships[vda->shipno]->weapon == vda->index) {
               prf("\33[4;29H\33[1;36;40mYou already have one!");
               usrptr->substt=ST_YARD;
          }
          else if (ships[vda->shipno]->weapon != 0) {
               setmbk(pcmsg);
               prfmsg(SELLOLD);
               rstmbk();
               usrptr->substt=ST_YARD;
          }
          else {
               sprintf(buf,"%ld",vda->price);
               setmbk(pcmsg);
               prfmsg(SPCOST,buf);
               prfmsg(SPYESNO);
               rstmbk();
               usrptr->substt=ST_GEARBUYOK;
          }
     }
     outprf(usrnum);
}

/* ask how much gear to sell */
void asksellgear()
{
     int port;
     char none;
     struct vda *vda;
     char buf[200];

     vda=vdaptr;
     port=ships[vda->shipno]->port;
     none=0;
     prf("\33[19;1H\33[K");
     prf("\33[20;1H\33[K");
     prf("\33[21;1H\33[K");
     prf("\33[22;1H\33[K");
     switch (vda->index) {
     case 0:
          vda->price=ports[port].gear[0]/2L;
          sprintf(buf,"\33[19;1H\33[1;32mShield Power Modules resale for %ld each.\33[20;1H\33[1;33mYou have %d.",ports[port].gear[0]/2L,ships[vda->shipno]->shields/50L);
          if (ships[vda->shipno]->shields <= 0L) {
               none=1;
          }
          break;
     case 1:
          vda->price=ports[port].gear[2]/2L;
          sprintf(buf,"\33[19;1H\33[1;32mA Laser Cannon resales for %ld.",ports[port].gear[2]/2L);
          if (ships[vda->shipno]->weapon != 1) {
               none=1;
          }
          break;
     case 2:
          vda->price=ports[port].gear[3]/2L;
          sprintf(buf,"\33[19;1H\33[1;32mPlasma Beam resales for %ld.",ports[port].gear[3]/2L);
          if (ships[vda->shipno]->weapon != 2) {
               none=1;
          }
          break;
     case 3:
          vda->price=ports[port].gear[1]/2L;
          sprintf(buf,"\33[19;1H\33[1;32mWeapon Power Modules resale for %ld each.\33[20;1H\33[1;33mYou have %d.",ports[port].gear[1]/2L,ships[vda->shipno]->power);
          if (ships[vda->shipno]->power <= 0) {
               none=1;
          }
          break;
     }
     prf(buf);
     if (none != 0) {
          setmbk(pcmsg);
          prfmsg(SPNONE);
          rstmbk();
          usrptr->substt=ST_YARD;
     }
     else if (vda->index != 1 && vda->index != 2) {
          setmbk(pcmsg);
          prfmsg(SPSELL);
          rstmbk();
          usrptr->substt=ST_GEARSELL;
     }
     else {
          sprintf(buf,"%ld",vda->price);
          setmbk(pcmsg);
          prfmsg(SPPAY,buf);
          prfmsg(SPYESNO);
          rstmbk();
          usrptr->substt=ST_GEARSELLOK;
     }
     outprf(usrnum);
}

/* show the price of the gear */
void gearprice()
{
     int port;
     struct vda *vda;
     char buf[80];

     clearscreen();
     vda=vdaptr;
     port=ships[vda->shipno]->port;
     vda->qty=atol(vda->input);
     setmbk(pcmsg);
     prfmsg(SPCLR);
     rstmbk();
     switch (vda->index) {
     case 0:
          vda->price=vda->qty*ports[port].gear[0];
          break;
     case 1:
          vda->price=vda->qty*ports[port].gear[2];
          break;
     case 2:
          vda->price=vda->qty*ports[port].gear[3];
          break;
     case 3:
          vda->price=vda->qty*ports[port].gear[1];
          break;
     default:
          vda->price=0L;
          break;
     }
     sprintf(buf,"%ld",vda->price);
     setmbk(pcmsg);
     prfmsg(SPCOST,buf);
     prfmsg(SPYESNO);
     rstmbk();
     outprf(usrnum);
}
