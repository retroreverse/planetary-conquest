#include "pc.h"

struct module pcmodule={
     "",
     logon,
     start,
     gamestatus,
     msginjected,
     NULL,
     hangup,
     midnight,
     NULL,                         /* delaccount() is there, but not hooked up */
     shutdown
};

char demomode=0;
#ifdef GCWINNT
DFAFILE *plrbtv=NULL;
DFAFILE *shpbtv=NULL;
DFAFILE *newsbtv=NULL;
HMCVFILE pcmsg=NULL;
#else
struct btvblk *plrbtv=NULL;
struct btvblk *shpbtv=NULL;
struct btvblk *newsbtv=NULL;
FILE *pcmsg=NULL;
#endif
char *pcprod="Planet1";
char *pcvers="1.11";
int nindustry;
int winscore;
char invading;
struct invasion *invlist;
struct invasion *invtail;
int ninv;
int ninvobj;
int nships;
int savesector;
int turnship;
int growsector;
int growplanet;
int spare[48][16];
int spare[48][16];
int galmap[48][16];
struct starport ports[4];
struct sector *sectors;
struct ship *players[MAXPLAYERS];
char *industry[1000];
struct ship *ships[MAXPLAYERS];
struct map *portmap[4];
struct map *sysmap[100];
char regcode[11];
long maxusers;
long users;
int savehours;
int windays;
int winplanets;
int buildhours;
int advertise;
int crdrate;
int pcstate;

/* the module's entry point: options, files, galaxy, ships, timers */
void init__planet()
{
     long serial;
     char buf[80];

     stzcpy(pcmodule.descrp,gmdnam("W&WPC.MDF"),25);
     pcstate=register_module(&pcmodule);
     pcmsg=opnmsg("W&WPC.MCV");
     advertise=ynopt(ADVERTIS);
     crdrate=numopt(CRDRATE,0,32767);
     buildhours=numopt(BUILDSHP,1,24);
     winplanets=numopt(PLTOWIN,1,1000);
     windays=numopt(WINDAYS,1,7);
     winscore=lngopt(WINSCORE,500000L,1000000000L);
     savehours=numopt(AUTOSAVE,1,24);
     strcpy(regcode,getmsg(5));
     if (licensed(1,pcprod,&serial,&maxusers)) {
          sprintf(buf,"%ld Node Licenses, Serial Number: %s",maxusers,commastr(serial));
          shocst("PLANETARY CONQUEST LOADED!",buf);
     }
     else {
          shocst("PLANET CONQUEST EVALUATION COPY","Contact W & W Communications at (408) 261-1313 to register.");
     }
     users=0L;
     omdbtv(0);
     plrbtv=opnbtv("W&WPC.DAT",122);
     shpbtv=opnbtv("W&WPCSHP.DAT",sizeof(struct ship));
     newsbtv=opnbtv("W&WPCNEW.DAT",132);
     dclvda(sizeof(struct vda));
     if (!demomode) {
          makegalaxy();
          loadships();
          makeports();
     }
     growplanet=0;
     growsector=0;
     turnship=0;
     savesector=0;
     invtail=invlist=NULL;
     ninvobj=0;
     ninv=0;
     invading=0;
     if (!access("W&WPCWIN.REF",0)) {
          unlink("W&WPCINV.REF");
     }
     if (!demomode) {
          loadinvasions();
          rtkick(6,shiptimer);
          rtkick(6,growtimer);
          rtkick(30,invasiontimer);
          if (savehours < 24) {
               rtkick(savehours*3600,savetimer);
          }
     }
     initdebug("PC Debug",NULL);
}

/* load the galaxy, or make a new one */
void makegalaxy(void)
{
     int i;
     int planfd;
     int nplan;
     int x;
     int y;
     char taken;
     char placed;
     char buf[80];
     int j;
     int sunfd;
     int k;
     int first;
     int second;

     if (!access("W&WPCSS.REF",0)) {
          if ((sunfd=open("W&WPCSS.REF",O_RDWR|O_BINARY)) == -1) {
               shocst("ERROR - Can't open the W&WPCSS.REF","");
          }
          sectors=alcmem(100*sizeof(struct sector));
          memset(galmap,0,sizeof(struct map));
          read(sunfd,sectors,100*sizeof(struct sector));
          close(sunfd);
          if ((planfd=open("W&WPCPL.REF",O_RDWR|O_BINARY)) == -1) {
               shocst("ERROR - Can't open the W&WPCPL.REF","");
          }
          for (i=0;i < 100;i++) {
               galmap[sectors[i].x][sectors[i].y]=sectors[i].sun+i*16;
               sysmap[i]=alcmem(sizeof(struct map));
               memset(sysmap[i],0,sizeof(struct map));
               for (j=0;j < sectors[i].nplanets;j++) {
                    sectors[i].planets[j]=alcmem(sizeof(struct planet));
                    read(planfd,sectors[i].planets[j],sizeof(struct planet));
                    sysmap[i]->cell[sectors[i].planets[j]->x][sectors[i].planets[j]->y]=PLANCHR;
               }
               sysmap[i]->cell[24][7]=SUNCHR;
          }
          close(planfd);
     }
     else {
          if ((planfd=open("W&WPCPL.REF",O_RDWR|O_CREAT|O_BINARY,S_IREAD|S_IWRITE)) == -1) {
               shocst("ERROR - Can't open W&WPCPL.REF file","");
          }
          else {
               nplan=0;
               sectors=alcmem(100*sizeof(struct sector));
               memset(galmap,0,sizeof(struct map));
               for (i=0;i < 100;i++) {
                    sysmap[i]=alcmem(sizeof(struct map));
                    memset(sysmap[i],0,sizeof(struct map));
                    sectors[i].id=i;
                    sectors[i].sun=random(2)+1;
                    placed=0;
                    while (!placed) {
                         taken=0;
                         x=random(48);
                         y=random(16);
                         for (k=0;k < i;k++) {
                              if (sectors[k].x == x && sectors[k].y == y) {
                                   taken=1;
                                   break;
                              }
                              if (x == 12 && (y == 4 || y == 10) || x == 36 && (y == 4 || y == 10)) {
                                   taken=1;
                                   break;
                              }
                         }
                         if (!taken) {
                              placed=1;
                         }
                    }
                    sectors[i].x=x;
                    sectors[i].y=y;
                    sectors[i].nplanets=random(7)+3;
                    sysmap[i]->cell[24][7]=SUNCHR;
                    for (j=0;j < sectors[i].nplanets;j++) {
                         sectors[i].planets[j]=alcmem(sizeof(struct planet));
                         if (ynopt(RANDNAME)) {
                              strcpy(sectors[i].planets[j]->name,makename());
                         }
                         else {
                              strcpy(sectors[i].planets[j]->name,"Unknown");
                         }
                         k=random(100)+1;
                         if (k < 26) {
                              sectors[i].planets[j]->kind=0;
                         }
                         else if (k < 59) {
                              sectors[i].planets[j]->kind=1;
                         }
                         else if (k < 92) {
                              sectors[i].planets[j]->kind=2;
                         }
                         else {
                              sectors[i].planets[j]->kind=3;
                         }
                         sectors[i].planets[j]->taken=0L;
                         sectors[i].planets[j]->shipno=-1;
                         sectors[i].planets[j]->ownerid=-1L;
                         strcpy(sectors[i].planets[j]->owner,"Rojam Civilization");
                         strcpy(sectors[i].planets[j]->userid,"Rojam Dudes");
                         sectors[i].planets[j]->men=0L;
                         sectors[i].planets[j]->soldiers=(long)(random(726)+25);
                         sectors[i].planets[j]->stock[0]=0L;
                         sectors[i].planets[j]->stock[1]=0L;
                         sectors[i].planets[j]->stock[2]=0L;
                         sectors[i].planets[j]->stock[3]=0L;
                         sectors[i].planets[j]->stock[4]=0L;
                         sectors[i].planets[j]->food[0]=0L;
                         sectors[i].planets[j]->food[1]=0L;
                         sectors[i].planets[j]->food[2]=0L;
                         sectors[i].planets[j]->food[3]=0L;
                         sectors[i].planets[j]->food[4]=0L;
                         sectors[i].planets[j]->workers[0]=0L;
                         sectors[i].planets[j]->workers[1]=0L;
                         sectors[i].planets[j]->workers[2]=0L;
                         sectors[i].planets[j]->workers[3]=0L;
                         sectors[i].planets[j]->workers[4]=0L;
                         sectors[i].planets[j]->damage=0;
                         sectors[i].planets[j]->growday=0;
                         sectors[i].planets[j]->defense=0L;
                         sectors[i].planets[j]->attacks=0L;
                         switch (sectors[i].planets[j]->kind) {
                         case 0:
                              first=sectors[i].planets[j]->yield[0]=random(21);
                              second=sectors[i].planets[j]->yield[1]=random(21);
                              if (first > second) {
                                   sectors[i].planets[j]->workers[0]=(long)(random(126)+125);
                              }
                              else {
                                   sectors[i].planets[j]->workers[1]=(long)(random(126)+125);
                              }
                              sectors[i].planets[j]->yield[2]=random(6);
                              sectors[i].planets[j]->yield[3]=random(6);
                              sectors[i].planets[j]->yield[4]=0;
                              break;
                         case 1:
                              first=sectors[i].planets[j]->yield[0]=random(100);
                              second=sectors[i].planets[j]->yield[1]=random(100);
                              if (first > second) {
                                   sectors[i].planets[j]->workers[0]=(long)(random(126)+125);
                              }
                              else {
                                   sectors[i].planets[j]->workers[1]=(long)(random(126)+125);
                              }
                              sectors[i].planets[j]->yield[2]=random(6);
                              sectors[i].planets[j]->yield[3]=random(6);
                              sectors[i].planets[j]->yield[4]=0;
                              break;
                         case 2:
                              first=sectors[i].planets[j]->yield[2]=random(100);
                              second=sectors[i].planets[j]->yield[3]=random(100);
                              if (first > second) {
                                   sectors[i].planets[j]->workers[2]=(long)(random(126)+125);
                              }
                              else {
                                   sectors[i].planets[j]->workers[3]=(long)(random(126)+125);
                              }
                              sectors[i].planets[j]->yield[0]=random(21);
                              sectors[i].planets[j]->yield[1]=random(21);
                              sectors[i].planets[j]->yield[4]=0;
                              break;
                         case 3:
                              sectors[i].planets[j]->workers[4]=(long)(random(126)+125);
                              sectors[i].planets[j]->yield[4]=random(101);
                              sectors[i].planets[j]->yield[0]=0;
                              sectors[i].planets[j]->yield[1]=0;
                              sectors[i].planets[j]->yield[2]=0;
                              sectors[i].planets[j]->yield[3]=0;
                              break;
                         }
                         x=random(48);
                         y=random(16);
                         while (x == 24 && y == 7) {
                              x=random(48);
                              y=random(16);
                         }
                         sectors[i].planets[j]->x=x;
                         sectors[i].planets[j]->y=y;
                         write(planfd,sectors[i].planets[j],sizeof(struct planet));
                         sysmap[i]->cell[sectors[i].planets[j]->x][sectors[i].planets[j]->y]=PLANCHR;
                         nplan++;
                    }
                    galmap[sectors[i].x][sectors[i].y]=sectors[i].sun+i*16;
               }
               close(planfd);
               if ((sunfd=open("W&WPCSS.REF",O_RDWR|O_CREAT|O_BINARY,S_IREAD|S_IWRITE)) == -1) {
                    shocst("ERROR - Can't save W&WPCSS.REF file","");
               }
               else {
                    write(sunfd,sectors,100*sizeof(struct sector));
                    close(sunfd);
                    sprintf(buf,"Added %d planets",nplan);
                    shocst("PC: GALAXY GENERATION!",buf);
               }
          }
     }
     galmap[12][4]=15;
     galmap[12][10]=31;
     galmap[36][4]=47;
     galmap[36][10]=63;
     if (!access("W&WPCSP.REF",0)) {
          if ((sunfd=open("W&WPCSP.REF",O_RDWR|O_BINARY)) == -1) {
               shocst("ERROR - Can't open the W&WPCSP.REF","");
          }
          read(sunfd,ports,sizeof(ports));
          close(sunfd);
     }
     else {
          makeprices();
          if ((sunfd=open("W&WPCSP.REF",O_RDWR|O_CREAT|O_BINARY,S_IREAD|S_IWRITE)) == -1) {
               shocst("ERROR - Can't create W&WPCSP.REF file","");
          }
          else {
               write(sunfd,ports,sizeof(ports));
               close(sunfd);
          }
     }
}

/* load the names of the industries */
void loadindustries(void)
{
     int fd;
     int loaded;
     char nread;
     char buf[80];

     nindustry=0;
     loaded=0;
     if (access("W&WPCIND.REF",0)) {
          if ((fd=open("W&WPCIND.REF",O_RDWR|O_CREAT|O_BINARY,S_IREAD|S_IWRITE)) == -1) {
               shocst("ERROR - Can't create W&WPCIND.REF file","");
               close(fd);
          }
          else {
               close(fd);
          }
     }
     else {
          nread=1;
          while (nread != 0) {
               industry[nindustry]=alcmem(18);
               nread=read(fd,industry[nindustry],18);
               if (!nread) {
                    free(industry[nindustry]);
               }
               else {
                    nindustry++;
                    loaded++;
               }
          }
          close(fd);
     }
     sprintf(buf,"%d industries loaded",loaded);
     shocst("PC: Galactic Industries Loaded",buf);
}

/* load the ships */
void loadships()
{
     char more;
     int sectno;
     int x;
     int y;

     more=1;
     nships=0;
     setbtv(shpbtv);
     while (more != 0) {
          more=qeqbtv(&nships,1);
          if (more != 0) {
               ships[nships]=alcmem(sizeof(struct ship));
               geqbtv(ships[nships],&nships,1);
               sectno=ships[nships]->sector;
               x=ships[nships]->x;
               y=ships[nships]->y;
               if (ships[nships]->playerid != 0L && ships[nships]->visible != 0) {
                    sysmap[sectno]->cell[x][y]=SHIPCHR;
               }
               nships++;
          }
     }
     rstbtv();
     nships--;
}

/* set the starports' stock and prices from the sysop's options */
void makeprices()
{
     int i;
     int ore1price;
     int ore2price;
     int ag1price;
     int ag2price;
     int gasprice;
     int workprice;
     int fuelprice;
     long ore1qty;
     long ore2qty;
     long ag1qty;
     long ag2qty;
     long gasqty;
     long workqty;
     long holdqty;
     long fuelqty;
     long holdprice;
     long shieldprice;
     long weaponprice;
     long laserprice;
     long plasmaprice;

     ore1price=numopt(ORE1AMT,10,120);
     ore2price=numopt(ORE2AMT,10,120);
     ag1price=numopt(AG1AMT,2,120);
     ag2price=numopt(AG2AMT,2,120);
     gasprice=numopt(GASAMT,10,250);
     workprice=numopt(WORKAMT,2,250);
     holdprice=lngopt(CARGOAMT,10000L,500000L);
     fuelprice=numopt(FUELAMT,2,100);
     shieldprice=lngopt(SHLDAMT,10000L,9000000L);
     weaponprice=lngopt(WEAPAMT,10000L,9000000L);
     laserprice=lngopt(LASERAMT,1000000L,9000000L);
     plasmaprice=lngopt(PLASMAMT,1000000L,9000000L);
     ore1qty=lngopt(ORE1QTY,0L,250000L);
     ore2qty=lngopt(ORE2QTY,0L,250000L);
     ag1qty=lngopt(AG1QTY,0L,250000L);
     ag2qty=lngopt(AG2QTY,0L,250000L);
     gasqty=lngopt(GASQTY,0L,250000L);
     workqty=lngopt(WORKQTY,1000000L,100000000L);
     holdqty=75L;
     fuelqty=lngopt(FUELQTY,0L,950000L);
     for (i=0;i < 4;i++) {
          ports[i].qty[0]=ports[i].max[0]=ore1qty;
          ports[i].qty[1]=ports[i].max[1]=ore2qty;
          ports[i].qty[2]=ports[i].max[2]=ag1qty;
          ports[i].qty[3]=ports[i].max[3]=ag2qty;
          ports[i].qty[4]=ports[i].max[4]=gasqty;
          ports[i].qty[5]=ports[i].max[5]=workqty;
          ports[i].qty[6]=holdqty;
          ports[i].qty[7]=fuelqty;
          ports[i].price[0]=ore1price;
          ports[i].price[1]=ore2price;
          ports[i].price[2]=ag1price;
          ports[i].price[3]=ag2price;
          ports[i].price[4]=gasprice;
          ports[i].price[5]=workprice;
          ports[i].holdprice=holdprice;
          ports[i].fuelprice=fuelprice;
          ports[i].gear[0]=shieldprice;
          ports[i].gear[1]=weaponprice;
          ports[i].gear[2]=laserprice;
          ports[i].gear[3]=plasmaprice;
          ports[i].gear[4]=0L;
          ports[i].gear[5]=0L;
          ports[i].visits=0;
          ports[i].sales=0;
          ports[i].buys=0;
     }
}

/* is there a planet at this place? */
char planetat(int sectno,int x,int y)
{
     int i;

     for (i=0;i < sectors[sectno].nplanets;i++) {
          if (sectors[sectno].planets[i]->x == x && sectors[sectno].planets[i]->y == y) {
               return(1);
          }
     }
     return(0);
}
