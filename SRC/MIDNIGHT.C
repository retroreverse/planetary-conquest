#include "pc.h"

/* the nightly cleanup: winner check, growth, food, news, trades */
void midnight()
{
     FILE *fp;
     long now;
     long cutoff;
     long people;
     long hungry;
     long food;
     long killed;
     long wontime;
     int i;
     int crop;
     int nlost;
     int fd;
     struct player rec;
     char buf[120];
     char name[18];
     char city[12];
     int j;
     int story;
     char more;

     cleannews();
     if (random(1) == 0) {
          story=random(15)*2;
          setmbk(pcmsg);
          strcpy(buf,getmsg(story+NEWS1A));
          strcpy(city,makename());
          strcat(buf,city);
          strcat(buf,getmsg(story+NEWS1B));
          rstmbk();
          addnews(-1L,buf);
     }
     restock();
     setmbk(pcmsg);
     setbtv(plrbtv);
     time(&cutoff);
     cutoff-=86400L*(long)numopt(PURGEDAY,1,365);
     rec.lastlogin=cutoff-1L;
     more=qlobtv(2);
     while (more) {
          gcrbtv(&rec,2);
          if (rec.lastlogin < cutoff) {
               delbtv();
               sprintf(buf,"%s was removed from the game",rec.userid);
               shocst("PC: PLAYER REMOVED FROM GAME",buf);
               clearship(rec.shipno);
               setbtv(shpbtv);
               if (acqbtv(NULL,&rec.shipno,1)) {
                    updbtv(ships[rec.shipno]);
               }
               rstbtv();
          }
          more=qprbtv();
     }
     rstbtv();
     rojamattack();
     if (!checkwin()) {
          nlost=0;
          for (i=0;i < 100;i++) {
               for (j=0;j < sectors[i].nplanets;j++) {
                    if (today() != sectors[i].planets[j]->growday) {
                         sectors[i].planets[j]->growday=today();
                         if (sectors[i].planets[j]->ownerid != -1L) {
                              strcpy(name,sectors[i].planets[j]->name);
                              people=sectors[i].planets[j]->men+sectors[i].planets[j]->workers[0]+sectors[i].planets[j]->workers[1]+sectors[i].planets[j]->workers[2]+sectors[i].planets[j]->workers[3]+sectors[i].planets[j]->workers[4]+sectors[i].planets[j]->soldiers;
                              hungry=people;
                              crop=random(2);
                              switch (crop) {
                              case 0:
                                   food=sectors[i].planets[j]->stock[2];
                                   if (food >= people) {
                                        sectors[i].planets[j]->stock[2]-=people;
                                        hungry=0L;
                                   }
                                   else {
                                        hungry-=sectors[i].planets[j]->stock[2];
                                        sectors[i].planets[j]->stock[2]=0L;
                                        food=sectors[i].planets[j]->stock[3];
                                        if (food > hungry) {
                                             sectors[i].planets[j]->stock[3]-=hungry;
                                             hungry=0L;
                                        }
                                        else {
                                             hungry-=sectors[i].planets[j]->stock[3];
                                             sectors[i].planets[j]->stock[3]=0L;
                                             if (hungry > 0L) {
                                                  starve(hungry,i,j);
                                             }
                                        }
                                   }
                                   break;
                              case 1:
                                   food=sectors[i].planets[j]->stock[3];
                                   if (food > people) {
                                        sectors[i].planets[j]->stock[3]-=people;
                                        hungry=0L;
                                   }
                                   else {
                                        hungry-=sectors[i].planets[j]->stock[3];
                                        sectors[i].planets[j]->stock[3]=0L;
                                        food=sectors[i].planets[j]->stock[2];
                                        if (food > hungry) {
                                             sectors[i].planets[j]->stock[2]-=hungry;
                                             hungry=0L;
                                        }
                                        else {
                                             hungry-=sectors[i].planets[j]->stock[2];
                                             sectors[i].planets[j]->stock[2]=0L;
                                             if (hungry > 0L) {
                                                  starve(hungry,i,j);
                                             }
                                        }
                                   }
                                   break;
                              }
                              if (people == 0L) {
                                   nlost++;
                                   sprintf(buf,"\33[1;33mRojams \33[1;32mrecaptured %s in solar system \33[1;32m%d",sectors[i].planets[j]->name,i);
                                   addnews(sectors[i].planets[j]->ownerid,buf);
                                   strcpy(sectors[i].planets[j]->userid,"");
                                   strcpy(sectors[i].planets[j]->owner,"Rojam Civilization");
                                   sectors[i].planets[j]->ownerid=-1L;
                                   sectors[i].planets[j]->shipno=-1;
                                   sectors[i].planets[j]->soldiers=(long)(random(500)+50);
                                   time(&sectors[i].planets[j]->taken);
                                   if (sectors[i].planets[j]->kind == 1) {
                                        if (sectors[i].planets[j]->yield[0] > 10) {
                                             sectors[i].planets[j]->workers[0]=(long)(random(500)+1);
                                        }
                                        else {
                                             sectors[i].planets[j]->workers[1]=(long)(random(500)+1);
                                        }
                                   }
                                   else if (sectors[i].planets[j]->kind == 2) {
                                        if (sectors[i].planets[j]->yield[2] > 10) {
                                             sectors[i].planets[j]->workers[2]=(long)(random(500)+1);
                                        }
                                        else {
                                             sectors[i].planets[j]->workers[3]=(long)(random(500)+1);
                                        }
                                   }
                                   else {
                                        sectors[i].planets[j]->workers[4]=(long)(random(500)+1);
                                   }
                              }
                              else if (sectors[i].planets[j]->soldiers > 250000L) {
                                   story=random(20);
                                   if (story == 0) {
                                        killed=(long)(random(901)+100);
                                        sectors[i].planets[j]->soldiers-=killed;
                                        sprintf(buf,"\33[1;33m%ld \33[0;33msoldiers were killed in a brawl on \33[1;33m%s \33[0;33min solar system \33[0;33m%d",killed,sectors[i].planets[j]->name,i);
                                        addnews(sectors[i].planets[j]->ownerid,buf);
                                   }
                              }
                         }
                    }
               }
          }
          if (nlost != 0) {
               sprintf(buf,"PC: %d planets recaptured by Rojam",nlost);
               shocst("PC: RECAPTURED PLANETS",buf);
          }
          rstmbk();
          runtrades();
          savegalaxy();
     }
     else {
          demomode=1;
          time(&now);
          fp=fopen("W&WPCWIN.REF","r");
          fd=fileno(fp);
          wontime=gettnd(fd);
          setmbk(pcmsg);
          story=numopt(RESET,0,7);
          rstmbk();
          if (wontime+86400L*(long)story <= now) {
               shocst("PC: AUTO RESET","Resetting Planetary Conquest");
               unlink("W&WPCPL.REF");
               unlink("W&WPCSS.REF");
               unlink("W&WPCSP.REF");
               unlink("W&WPCINV.REF");
               unlink("W&WPCWIN.REF");
               unlink("W&WTRADE.REF");
               if (plrbtv != NULL) {
                    clsbtv(plrbtv);
               }
               if (shpbtv != NULL) {
                    clsbtv(shpbtv);
               }
               if (newsbtv != NULL) {
                    clsbtv(newsbtv);
               }
               unlink("W&WPC.DAT");
               unlink("W&WPCNEW.DAT");
               unlink("W&WPCSHP.DAT");
               copyfile("W&WPC.VIR","W&WPC.DAT");
               copyfile("W&WPCNEW.VIR","W&WPCNEW.DAT");
               copyfile("W&WPCSHP.VIR","W&WPCSHP.DAT");
          }
     }
}

/* there was not enough food: people die */
void starve(long hungry,int sectno,int plnum)
{
     int group;
     int tries;
     long left;
     long dead;
     char buf[120];

     dead=hungry/4L+random(hungry/4L);
     if (dead != 0L) {
          sprintf(buf,"\33[1;33m%ld \33[0;32mworkers on \33[1;33m%s \33[0;32mstarved to death!",dead,sectors[sectno].planets[plnum]->name);
          addnews(sectors[sectno].planets[plnum]->ownerid,buf);
     }
     left=dead;
     group=random(7);
     tries=0;
     while (left != 0L) {
          switch (group) {
          case 0:
               if (sectors[sectno].planets[plnum]->men >= dead) {
                    sectors[sectno].planets[plnum]->men-=dead;
                    left=0L;
               }
               else if (sectors[sectno].planets[plnum]->men != 0L) {
                    left=dead-sectors[sectno].planets[plnum]->men;
                    sectors[sectno].planets[plnum]->men=0L;
               }
               break;
          case 1:
               if (sectors[sectno].planets[plnum]->workers[0] >= dead) {
                    sectors[sectno].planets[plnum]->workers[0]-=dead;
                    left=0L;
                    break;
               }
               if (sectors[sectno].planets[plnum]->workers[0] != 0L) {
                    left=dead-sectors[sectno].planets[plnum]->workers[0];
                    sectors[sectno].planets[plnum]->workers[0]=0L;
               }
               break;
          case 2:
               if (sectors[sectno].planets[plnum]->workers[1] >= dead) {
                    sectors[sectno].planets[plnum]->workers[1]-=dead;
                    left=0L;
                    break;
               }
               if (sectors[sectno].planets[plnum]->workers[1] != 0L) {
                    left=dead-sectors[sectno].planets[plnum]->workers[1];
                    sectors[sectno].planets[plnum]->workers[1]=0L;
               }
               break;
          case 3:
               if (sectors[sectno].planets[plnum]->workers[2] >= dead) {
                    sectors[sectno].planets[plnum]->workers[2]-=dead;
                    left=0L;
                    break;
               }
               if (sectors[sectno].planets[plnum]->workers[2] != 0L) {
                    left=dead-sectors[sectno].planets[plnum]->workers[2];
                    sectors[sectno].planets[plnum]->workers[2]=0L;
               }
               break;
          case 4:
               if (sectors[sectno].planets[plnum]->workers[3] >= dead) {
                    left=0L;
                    sectors[sectno].planets[plnum]->workers[3]-=dead;
               }
               else if (sectors[sectno].planets[plnum]->workers[3] != 0L) {
                    left=dead-sectors[sectno].planets[plnum]->workers[3];
                    sectors[sectno].planets[plnum]->workers[3]=0L;
               }
               break;
          case 5:
               if (sectors[sectno].planets[plnum]->workers[4] >= dead) {
                    sectors[sectno].planets[plnum]->workers[4]-=dead;
                    left=0L;
                    break;
               }
               if (sectors[sectno].planets[plnum]->workers[4] != 0L) {
                    left=dead-sectors[sectno].planets[plnum]->workers[4];
                    sectors[sectno].planets[plnum]->workers[4]=0L;
               }
               break;
          case 6:
               if (sectors[sectno].planets[plnum]->soldiers >= dead) {
                    sectors[sectno].planets[plnum]->soldiers-=dead;
                    left=0L;
                    break;
               }
               if (sectors[sectno].planets[plnum]->soldiers != 0L) {
                    left=dead-sectors[sectno].planets[plnum]->soldiers;
                    sectors[sectno].planets[plnum]->soldiers=0L;
               }
               break;
          }
          if (group < 6) {
               group++;
          }
          else {
               group=0;
          }
          tries++;
          if (tries > 6) {
               break;
          }
     }
}

/* delete old news */
void cleannews(void)
{
     long now;
     long day;
     long cutoff;
     int days;
     char more;
     struct news rec;
     char buf[240];
     int ndel;
     int nread;

     setmbk(pcmsg);
     days=numopt(DELNEWS,2,90);
     rstmbk();
     setbtv(newsbtv);
     day=86400L;
     time(&now);
     cutoff=0L;
     more=qltbtv(&cutoff,0);
     ndel=nread=0;
     cutoff=now-day*days;
     gcrbtv(&rec,0);
     while (more && rec.time <= cutoff) {
          nread++;
          if (rec.playerid != -1L) {
               delbtv();
               ndel++;
          }
          more=qprbtv();
          gcrbtv(&rec,0);
     }
     sprintf(buf,"Deleted %d records from News. [%d]",ndel,nread);
     shocst("PC: NEWS CLEANUP",buf);
     rstbtv();
}

/* fill the starports up again */
void restock()
{
     int i;

     shocst("PC: RESTOCKING STARPORTS","Refining Hydrodylimic Gas to Fuel");
     for (i=0;i < 4;i++) {
          if (ports[i].qty[0] < ports[i].max[0]) {
               ports[i].qty[0]=ports[i].max[0];
          }
          if (ports[i].qty[1] < ports[i].max[1]) {
               ports[i].qty[1]=ports[i].max[1];
          }
          if (ports[i].qty[2] < ports[i].max[2]) {
               ports[i].qty[2]=ports[i].max[2];
          }
          if (ports[i].qty[3] < ports[i].max[3]) {
               ports[i].qty[3]=ports[i].max[3];
          }
          if (ports[i].qty[4] < ports[i].max[4]) {
               ports[i].qty[4]=ports[i].max[4];
          }
          if (ports[i].qty[5] < ports[i].max[5]) {
               ports[i].qty[5]=ports[i].max[5];
          }
          ports[i].qty[6]=75L;
          if (ports[i].qty[7] < 1000000000L) {
               ports[i].qty[7]+=ports[i].qty[4]/3L;
               ports[i].qty[4]=0L;
          }
     }
}

/* the Rojam attack a few random planets */
void rojamattack()
{
     int nattacks;
     int force;
     int i;
     int sectno;
     char buf[120];
     int plnum;

     nattacks=random(10)+1;
     force=random(1000)+1;
     for (i=0;i < nattacks;i++) {
               sectno=random(100);
               plnum=random(sectors[sectno].nplanets);
               if (sectors[sectno].planets[plnum]->ownerid == -1L) {
                    sectors[sectno].planets[plnum]->soldiers+=(long)force;
               }
               else {
                    if ((long)(force*10) < sectors[sectno].planets[plnum]->soldiers) {
                         force*=5;
                    }
                    if ((long)force <= sectors[sectno].planets[plnum]->soldiers) {
                         sectors[sectno].planets[plnum]->soldiers-=(long)force;
                         sprintf(buf,"\33[0;31mPlanet \33[1;37m%s \33[0;31min solar system \33[1;37m%d \33[0;31mwas attacked by Rojam",sectors[sectno].planets[plnum]->name,sectno);
                         addnews(sectors[sectno].planets[plnum]->ownerid,buf);
                    }
                    else {
                         sprintf(buf,"\33[0;31mPlanet \33[1;37m%s \33[0;31min solar system \33[1;37m%d \33[0;31mwas taken over by Rojam",sectors[sectno].planets[plnum]->name,sectno);
                         addnews(sectors[sectno].planets[plnum]->ownerid,buf);
                         strcpy(sectors[sectno].planets[plnum]->userid,"");
                         strcpy(sectors[sectno].planets[plnum]->owner,"Rojam Civilization");
                         sectors[sectno].planets[plnum]->ownerid=-1L;
                         sectors[sectno].planets[plnum]->shipno=-1;
                         sectors[sectno].planets[plnum]->soldiers=(long)(random(500)+50);
                         time(&sectors[sectno].planets[plnum]->taken);
                         if (sectors[sectno].planets[plnum]->kind == 1) {
                              sectors[sectno].planets[plnum]->workers[0]=(long)(random(500)+1);
                         }
                         else if (sectors[sectno].planets[plnum]->kind == 2) {
                              sectors[sectno].planets[plnum]->workers[2]=(long)(random(500)+1);
                         }
                         else {
                              sectors[sectno].planets[plnum]->workers[4]=(long)(random(500)+1);
                         }
                    }
               }
     }
     sprintf(buf,"\33[0;31mThere were \33[1;37m%d \33[0;31mRojam attacks detected in the past 24 hours",nattacks);
     addnews(-1L,buf);
}

/* an empty routine */
void nothing()
{

}

/* give a player's planets back to the Rojam */
void freeplanets(long playerid)
{
     int j;
     int i;

     for (i=0;i < 100;i++) {
          for (j=0;j < sectors[i].nplanets;j++) {
               if (sectors[i].planets[j]->ownerid == playerid) {
                    strcpy(sectors[i].planets[j]->userid,"");
                    strcpy(sectors[i].planets[j]->owner,"Rojam Civilization");
                    sectors[i].planets[j]->ownerid=-1L;
                    sectors[i].planets[j]->shipno=-1;
                    sectors[i].planets[j]->soldiers=(long)(random(500)+50);
                    if (sectors[i].planets[j]->kind == 1) {
                         sectors[i].planets[j]->workers[0]=(long)(random(500)+1);
                    }
                    else if (sectors[i].planets[j]->kind == 2) {
                         sectors[i].planets[j]->workers[2]=(long)(random(500)+1);
                    }
                    else {
                         sectors[i].planets[j]->workers[4]=(long)(random(500)+1);
                    }
               }
          }
     }
}

/* does this player own enough planets for long enough?  (It looks at the first planet only, again and again.) */
char iswinner(int shipno)
{
     int i;
     int j;
     int nowned;
     long now;
     int sectno;

     for (i=0;i < nships+1;i++) {
          ships[i]->active=0;
     }
     for (sectno=0;sectno < 100;sectno++) {
          for (j=0;j < sectors[sectno].nplanets;j++) {
               if (sectors[sectno].planets[j]->ownerid != -1L) {
                    ships[sectors[sectno].planets[j]->shipno]->active++;
               }
          }
     }
     if (ships[shipno]->active >= winplanets) {
          ships[shipno]->daysheld++;
          saveship(shipno);
          time(&now);
          nowned=0;
          for (i=0;i < ships[shipno]->active;i++) {
               sectno=(ships[shipno]->planets[0]&0xFF00)>>8;
               j=ships[shipno]->planets[0]&0xFF;
               if (now-sectors[sectno].planets[j]->taken > windays*86400L) {
                    nowned++;
               }
          }
          if (nowned >= winplanets) {
               return(1);
          }
          else {
               return(0);
          }
     }
     else {
          ships[shipno]->daysheld=0;
          saveship(shipno);
     }
     return(0);
}

/* save a ship */
void saveship(int shipno)
{
     setbtv(shpbtv);
     if (acqbtv(NULL,&shipno,1)) {
          updbtv(ships[shipno]);
     }
     else {
          shocst("PC: BTV ERROR","acqbtv error in SaveShip");
     }
     rstbtv();
}

/* does anyone win the game? */
char checkwin(void)
{
     struct winner rec;
     char buf[80];
     int i;
     int fd;

     if (access("W&WPCWIN.REF",0)) {
          for (i=0;i < nships+1;i++) {
               if (iswinner(i)) {
                    if ((fd=open("W&WPCWIN.REF",O_RDWR|O_CREAT|O_BINARY,S_IREAD|S_IWRITE)) == -1) {
                         shocst("ERROR - Can't open W&WPCWIN.REF","");
                    }
                    else {
                         write(fd,ships[i]->alias,strlen(ships[i]->alias));
                         close(fd);
                         sprintf(buf,"%s won Planetary Conquest",ships[i]->alias);
                         shocst("PC: WINNER!!!",buf);
                         strcpy(rec.name,ships[i]->alias);
                         rec.date=today();
                         addwinner(&rec);
                         return(1);
                    }
               }
          }
          return(0);
     }
     return(1);
}

/* carry out the trade deals */
void runtrades(void)
{
     char buf[200];
     struct player rec;
     struct trade deal;
     int fd;

     if (!access("W&WTRADE.REF",0)) {
          if ((fd=open("W&WTRADE.REF",O_RDWR|O_BINARY)) == -1) {
               shocst("ERROR - Can't open the W&WTRADE.REF","");
          }
          else {
               while (read(fd,&deal,sizeof(struct trade)) == sizeof(struct trade)) {
                    if (deal.days != 0 && sectors[deal.sector].planets[deal.planet]->shipno == deal.shipno) {
                         selltrade(&deal);
                         sprintf(buf,"\33[0;35mTrader profit from \33[1;35m%s \33[0;35min solar system \33[1;35m%d \33[0;35mwas \33[1;32m%ld",deal.name,deal.sector,deal.profit);
                         addnews(sectors[deal.sector].planets[deal.planet]->ownerid,buf);
                         setbtv(plrbtv);
                         if (acqbtv(NULL,&deal.shipno,3)) {
                              gcrbtv(&rec,3);
                              rec.owed[deal.port]+=deal.profit;
                              updbtv(&rec);
                         }
                         rstbtv();
                         deal.days--;
                         if (deal.days != 0) {
                              savetrade("W&Wtemp.ref",&deal);
                         }
                    }
               }
               close(fd);
               unlink("W&WTRADE.REF");
               if (!access("W&WTEMP.REF",0)) {
                    rename("W&WTEMP.REF","W&WTRADE.REF");
               }
          }
     }
}

/* move the goods of a trade deal from the planet to the starport */
void selltrade(struct trade *deal)
{
     int plnum;
     int sectno;
     long qty;

     sectno=deal->sector;
     plnum=deal->planet;
     switch (deal->item) {
     case 1:
          if (sectors[sectno].planets[plnum]->stock[0] >= 450000L) {
               qty=450000L;
               ports[deal->port].qty[0]+=450000L;
               sectors[sectno].planets[plnum]->stock[0]-=qty;
          }
          else {
               qty=sectors[sectno].planets[plnum]->stock[0];
               ports[deal->port].qty[0]+=qty;
               sectors[sectno].planets[plnum]->stock[0]=0L;
          }
          deal->profit=qty*(long)ports[deal->port].price[0];
          break;
     case 2:
          if (sectors[sectno].planets[plnum]->stock[1] >= 450000L) {
               qty=450000L;
               ports[deal->port].qty[1]+=450000L;
               sectors[sectno].planets[plnum]->stock[1]-=qty;
          }
          else {
               qty=sectors[sectno].planets[plnum]->stock[1];
               ports[deal->port].qty[1]+=qty;
               sectors[sectno].planets[plnum]->stock[1]=0L;
          }
          deal->profit=qty*(long)ports[deal->port].price[1];
          break;
     case 3:
          if (sectors[sectno].planets[plnum]->stock[2] >= 450000L) {
               qty=450000L;
               ports[deal->port].qty[2]+=450000L;
               sectors[sectno].planets[plnum]->stock[2]-=450000L;
          }
          else {
               qty=sectors[sectno].planets[plnum]->stock[2];
               ports[deal->port].qty[2]+=qty;
               sectors[sectno].planets[plnum]->stock[2]=0L;
          }
          deal->profit=qty*(long)ports[deal->port].price[2];
          break;
     case 4:
          if (sectors[sectno].planets[plnum]->stock[3] >= 450000L) {
               qty=450000L;
               ports[deal->port].qty[3]+=450000L;
               sectors[sectno].planets[plnum]->stock[3]-=qty;
          }
          else {
               qty=sectors[sectno].planets[plnum]->stock[3];
               ports[deal->port].qty[3]+=qty;
               sectors[sectno].planets[plnum]->stock[3]=0L;
          }
          deal->profit=qty*(long)ports[deal->port].price[3];
          break;
     case 5:
          if (sectors[sectno].planets[plnum]->stock[4] >= 450000L) {
               qty=450000L;
               ports[deal->port].qty[4]+=450000L;
               sectors[sectno].planets[plnum]->stock[4]-=qty;
          }
          else {
               qty=sectors[sectno].planets[plnum]->stock[4];
               ports[deal->port].qty[4]+=qty;
               sectors[sectno].planets[plnum]->stock[4]=0L;
          }
          deal->profit=qty*(long)ports[deal->port].price[4];
          break;
     default:
          deal->profit=0L;
          break;
     }
}
