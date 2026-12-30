#include "pc.h"

/* a key at the bar's entrance menu */
void barkeys(int key)
{
     int chance;
     int remark;
     int port;
     struct vda *vda;
     char buf[80];
     char credits[80];

     vda=vdaptr;
     time(&vda->curtime);
     if (vda->alcohol > 0) {
          vda->alcohol=vda->alcohol-(int)((vda->curtime-vda->sobered)/5L);
          vda->sobered=vda->curtime;
          if (vda->alcohol < 0) {
               vda->alcohol=0;
          }
     }
     switch (key) {
     case '*':
          showalcohol();
          break;
     case 'B':
     case 'b':
          clearscreen();
          setmbk(pcmsg);
          prfmsg(CLBARTLK);
          prfmsg(DRINKS);
          prfmsg(BUYDRINK);
          rstmbk();
          prf("\33[16;73H\33[0;30;40m   \33[0m");
          outprf(usrnum);
          time(&vda->moved);
          vda->toldtip=0;
          usrptr->substt=ST_DRINK;
          break;
     case 'V':
     case 'v':
          clearscreen();
          setmbk(pcmsg);
          prfmsg(BACKWAL1);
          rstmbk();
          outprf(usrnum);
          usrptr->substt=ST_BACKWALL;
          break;
     case 'L':
     case 'l':
          setmbk(pcmsg);
          chance=random(100);
          if (chance >= 20) {
               prfmsg(BARLOOK);
               usrptr->substt=ST_LEAVEBAR;
          }
          else if (chance >= 3) {
               vda->index=-1;
               remark=random(8);
               time(&vda->moved);
               time(&vda->stared);
               time(&vda->blinked);
               vda->mouth=remark*6+228;
               vda->eyes=remark*6+230;
               prfmsg(remark+BARDUDE1);
               prfmsg(random(33)+USELES1);
               vda->amount=0L;
               usrptr->substt=ST_BARTALK;
          }
          else {
               vda->index=random(2);
               vda->mouth=vda->index*6+280;
               vda->eyes=vda->index*6+282;
               prfmsg(vda->index+BULLY);
               switch (vda->index) {
               case 0:
                    prfmsg(random(2)+BLORT1);
                    vda->amount=0L;
                    usrptr->substt=ST_BARTALK;
                    break;
               case 1:
                    vda->count=random(3);
                    prfmsg(vda->count+OLDTRAD1);
                    if (vda->count == 2) {
                         usrptr->substt=ST_BARTALK;
                    }
                    else {
                         usrptr->substt=ST_LEAVEBAR;
                    }
                    vda->amount=0L;
                    break;
               case 2:
                    vda->count=random(2);
                    prfmsg(vda->count+INFOGUY1);
                    usrptr->substt=ST_LEAVEBAR;
                    break;
               case 3:
                    vda->count=random(2);
                    prfmsg(vda->count+SPYGUY1);
                    usrptr->substt=ST_LEAVEBAR;
               }
          }
          rstmbk();
          outprf(usrnum);
          break;
     case 'C':
     case 'c':
          time(&vda->moved);
          setmbk(pcmsg);
          port=ships[vda->shipno]->port;
          ships[vda->shipno]->credits+=vda->owed[port];
          if (ships[vda->shipno]->credits > 0L) {
               if (vda->owed[port] != 0L) {
                    sprintf(buf,"%ld",vda->owed[port]);
                    sprintf(credits,"%ld",ships[vda->shipno]->credits);
                    prfmsg(GOODCR1,buf,credits);
                    vda->owed[port]=0L;
               }
               else {
                    sprintf(buf,"%ld",ships[vda->shipno]->credits);
                    prfmsg(GOODCR2,buf);
               }
          }
          else {
               sprintf(buf,"%ld",ships[vda->shipno]->credits);
               prfmsg(BADCRED,buf);
          }
          rstmbk();
          outprf(usrnum);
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

/* a key while ordering from the bartender: drinks, tips and rumors */
void orderdrink(int key)
{
     int rumor;
     struct vda *vda;
     char source[40];

     vda=vdaptr;
     prf("\33[16;73H\33[0;30;40m   \33[0m");
     if (key == 'x' || key == 'X') {
          setmbk(pcmsg);
          prfmsg(ERASEBUY);
          prfmsg(CLBARTLK);
          prfmsg(BAROPT);
          rstmbk();
          outprf(usrnum);
          usrptr->substt=ST_BAR;
     }
     else if (key == '*') {
          showalcohol();
     }
     else {
          if (getnumber(key,2,50,9)) {
               time(&vda->moved);
               key=atol(vda->input);
               if (key > 12 || key == 0) {
                    setmbk(pcmsg);
                    prfmsg(ERASEBUY);
                    prfmsg(ILLDRINK);
                    rstmbk();
                    outprf(usrnum);
                    usrptr->substt=ST_DRINK;
               }
               else if ((long)(key*500+500) > ships[vda->shipno]->credits) {
                    prf("\33[20;1H\33[K\33[20;1H\33[1;31mYou don't have enough money to buy that.");
                    outprf(usrnum);
               }
               else {
                    ships[vda->shipno]->credits-=(long)(key*500+500);
                    time(&vda->curtime);
                    if (vda->alcohol > 0) {
                         vda->alcohol=vda->alcohol-(int)((vda->curtime-vda->sobered)/5L);
                         vda->sobered=vda->curtime;
                         if (vda->alcohol < 0) {
                              vda->alcohol=0;
                         }
                    }
                    vda->alcohol+=key*2;
                    time(&vda->sobered);
                    if (vda->alcohol >= 360) {
                         clearscreen();
                         setmbk(pcmsg);
                         prfmsg(COP1);
                         outprf(usrnum);
                         rstmbk();
                         usrptr->substt=ST_ARREST;
                    }
                    else {
                         switch (key) {
                         case 1:
                         case 2:
                         case 3:
                              rumor=random(50);
                              break;
                         case 4:
                         case 5:
                         case 6:
                              rumor=random(20);
                              break;
                         case 7:
                         case '\b':
                         case TAB:
                              rumor=random(10);
                              break;
                         case '\n':
                         case 11:
                         case 12:
                              rumor=random(4);
                              break;
                         }
                         if (rumor == 0) {
                              time(&vda->moved);
                              vda->toldtip=1;
                              clearscreen();
                              setmbk(pcmsg);
                              prfmsg(ERASEBUY);
                              rumor=random(5);
                              switch (rumor) {
                              case 0:
                                   sprintf(source,"%s.",vda->trader);
                                   prfmsg(rumor+DRKINF1,source);
                                   break;
                              case 1:
                                   sprintf(source,"%s sent ya.",vda->informer);
                                   prfmsg(rumor+DRKINF1,source);
                                   break;
                              case 2:
                                   prfmsg(rumor+DRKINF1,vda->password);
                                   break;
                              case 3:
                                   prfmsg(rumor+DRKINF1,vda->stranger);
                                   break;
                              case 4:
                                   prfmsg(rumor+DRKINF1,vda->blort);
                                   break;
                              }
                              rstmbk();
                              outprf(usrnum);
                              vda->prevstate=ST_DRINK;
                              usrptr->substt=ST_STOREMSG;
                         }
                         else {
                              time(&vda->moved);
                              clearscreen();
                              setmbk(pcmsg);
                              prfmsg(ERASEBUY);
                              prfmsg(random(12)+DRKTLK1);
                              rstmbk();
                              outprf(usrnum);
                         }
                    }
               }
          }
     }
}

/* a key at the bar's back wall: say the password or go back */
void backwall(int key)
{
     struct vda *vda;

     vda=vdaptr;
     switch (key) {
     case 'P':
     case 'p':
          clearscreen();
          setmbk(pcmsg);
          prfmsg(BACKWAL2);
          rstmbk();
          outprf(usrnum);
          vda->amount=0L;
          usrptr->substt=ST_SAYNAME;
          break;
     case 'X':
     case 'x':
          time(&vda->moved);
          time(&vda->stared);
          clearscreen();
          setmbk(pcmsg);
          prfmsg(BARTEND);
          prfmsg(BAROPT);
          prfmsg(CLBARTLK);
          rstmbk();
          outprf(usrnum);
          usrptr->substt=ST_BAR;
          break;
     }
}

/* X: back to the bar's menu */
void leavebar(int key)
{
     if (key == 'x' || key == 'X') {
          clearscreen();
          setmbk(pcmsg);
          prfmsg(BARTEND);
          prfmsg(BAROPT);
          prfmsg(CLBARTLK);
          rstmbk();
          outprf(usrnum);
          usrptr->substt=ST_BAR;
     }
}

/* a key while talking to a stranger at the bar */
void bartalk(int key)
{
     struct vda *vda;

     vda=vdaptr;
     if (vda->index >= 0 && vda->index < 4) {
          switch (vda->index) {
          case 0:
               if (gettext(key,10,50,10)) {
                    if (!stricmp(vda->input,vda->blort)) {
                         setmbk(pcmsg);
                         prfmsg(BLORTOK);
                         rstmbk();
                         outprf(usrnum);
                         usrptr->substt=ST_LEAVEBAR;
                    }
                    else {
                         setmbk(pcmsg);
                         prfmsg(PUNCH);
                         rstmbk();
                         outprf(usrnum);
                         vda->index=1;
                         time(&vda->moved);
                         time(&vda->stared);
                         usrptr->substt=ST_BEATUP;
                    }
               }
               break;
          case 1:
               if (vda->count == 2) {
                    if (gettext(key,10,57,5)) {
                         if (!stricmp(vda->input,vda->trader)) {
                              setmbk(pcmsg);
                              prfmsg(OT1);
                              rstmbk();
                              outprf(usrnum);
                              usrptr->substt=ST_TRADEYES;
                         }
                         else {
                              prf("\33[6;57H          ");
                              setmbk(pcmsg);
                              prfmsg(OT2);
                              rstmbk();
                              outprf(usrnum);
                              usrptr->substt=ST_LEAVEBAR;
                         }
                    }
               }
               break;
          case 2:
               if (gettext(key,10,57,10)) {
                    if (!stricmp(vda->input,vda->informer)) {
                         setmbk(pcmsg);
                         prfmsg(INFOGUY1);
                         rstmbk();
                         outprf(usrnum);
                         usrptr->substt=ST_INFO;
                    }
                    else {
                         prf("\33[6;57H          ");
                         setmbk(pcmsg);
                         prfmsg(INFOGUY2);
                         rstmbk();
                         outprf(usrnum);
                         usrptr->substt=ST_LEAVEBAR;
                    }
               }
               break;
          case 3:
               usrptr->substt=ST_LEAVEBAR;
               break;
          }
     }
     else if (key == 'x' || key == 'X') {
          setmbk(pcmsg);
          prfmsg(BARTEND);
          prfmsg(BAROPT);
          prfmsg(CLBARTLK);
          rstmbk();
          outprf(usrnum);
          usrptr->substt=ST_BAR;
     }
}

/* the password for the back room */
void sayname(int key)
{
     struct vda *vda;

     vda=vdaptr;
     if (gettext(key,10,57,6)) {
          if (!stricmp(vda->input,vda->password) || haskey("PCDEBUG")) {
               setmbk(pcmsg);
               prfmsg(BACKWAL3);
               rstmbk();
               outprf(usrnum);
               usrptr->substt=ST_BACKDOOR;
          }
          else {
               setmbk(pcmsg);
               prfmsg(BACKWAL1);
               rstmbk();
               outprf(usrnum);
               usrptr->substt=ST_BACKWALL;
          }
     }
}

/* a key at the open back door */
void backdoor(int key)
{
     switch (key) {
     case 'E':
     case 'e':
          setmbk(pcmsg);
          prfmsg(BACKROOM);
          rstmbk();
          outprf(usrnum);
          usrptr->substt=ST_BACKROOM;
          break;
     case 'X':
     case 'x':
          setmbk(pcmsg);
          prfmsg(BACKWAL1);
          rstmbk();
          outprf(usrnum);
          usrptr->substt=ST_BACKWALL;
          break;
     }
}

/* the answer to the trader's offer */
void tradeyes(int key)
{
     int yes;
     struct vda *vda;

     vda=vdaptr;
     if (gettext(key,3,76,9)) {
          yes=vda->input[0];
          if (yes == 'y' || yes == 'Y') {
               setmbk(pcmsg);
               prfmsg(TT1);
               rstmbk();
               outprf(usrnum);
               usrptr->substt=ST_TRADESECT;
          }
          else {
               setmbk(pcmsg);
               prfmsg(OTBYE);
               rstmbk();
               outprf(usrnum);
               usrptr->substt=ST_LEAVEBAR;
          }
     }
}

/* the trader asks for the solar system; the cost depends on the distance */
void tradesector(int key)
{
     int sectno;
     struct vda *vda;
     int dist;
     int tox;
     int x;
     int toy;
     int y;
     long cost;
     char buf[80];

     vda=vdaptr;
     if (getnumber(key,2,75,5)) {
          sectno=atol(vda->input);
          vda->trade.sector=sectno;
          findsystem(sectno);
          tox=vda->curx;
          toy=vda->cury;
          x=ships[vda->shipno]->galx;
          y=ships[vda->shipno]->galy;
          dist=max(abs(x-tox),abs(y-toy));
          vda->trade.port=ships[vda->shipno]->port;
          cost=5000L*(long)dist+100000L;
          vda->trade.cost=cost;
          sprintf(buf,"%ld",cost);
          setmbk(pcmsg);
          prfmsg(TT2,buf);
          rstmbk();
          outprf(usrnum);
          usrptr->substt=ST_TRADEPRICE;
     }
}

/* the answer to the trader's price */
void tradeprice(int key)
{
     int yes;
     struct vda *vda;

     vda=vdaptr;
     if (gettext(key,3,60,9)) {
          yes=vda->input[0];
          if (yes == 'y' || yes == 'Y') {
               setmbk(pcmsg);
               prfmsg(TT3);
               rstmbk();
               outprf(usrnum);
               usrptr->substt=ST_TRADEPLAN;
          }
          else {
               setmbk(pcmsg);
               prfmsg(OTBYE);
               rstmbk();
               outprf(usrnum);
               usrptr->substt=ST_LEAVEBAR;
          }
     }
}

/* the trader asks for the planet's name */
void tradeplanet(int key)
{
     struct vda *vda;

     vda=vdaptr;
     if (gettext(key,16,59,7)) {
          if (findplanet(vda->input)) {
               strcpy(vda->trade.name,vda->input);
               setmbk(pcmsg);
               prfmsg(TT5);
               rstmbk();
               outprf(usrnum);
               usrptr->substt=ST_TRADEDAYS;
          }
          else {
               setmbk(pcmsg);
               prfmsg(TT4);
               rstmbk();
               outprf(usrnum);
               usrptr->substt=ST_LEAVEBAR;
          }
     }
}

/* the trader asks for how many days */
void tradedays(int key)
{
     int days;
     struct vda *vda;

     vda=vdaptr;
     if (getnumber(key,2,47,7)) {
          days=atol(vda->input);
          if (vda->trade.cost*(long)days <= ships[vda->shipno]->credits) {
               vda->trade.days=days;
               setmbk(pcmsg);
               prfmsg(TT9);
               rstmbk();
               outprf(usrnum);
               ships[vda->shipno]->credits-=vda->trade.cost*(long)vda->trade.days;
               usrptr->substt=ST_TRADEITEM;
          }
          else {
               setmbk(pcmsg);
               if (days > 1) {
                    prfmsg(TT6);
                    usrptr->substt=ST_TRADEDAYS;
               }
               else {
                    prfmsg(TT8);
                    usrptr->substt=ST_LEAVEBAR;
               }
               rstmbk();
               outprf(usrnum);
          }
     }
}

/* the trader asks for the kind of goods; the deal is saved */
void tradeitem(int key)
{
     struct vda *vda;

     vda=vdaptr;
     if (getnumber(key,2,57,9)) {
          vda->trade.item=atol(vda->input);
          if (vda->trade.item > 5) {
               setmbk(pcmsg);
               prfmsg(TT10);
               rstmbk();
               outprf(usrnum);
               usrptr->substt=ST_TRADEMORE;
          }
          else {
               setmbk(pcmsg);
               prfmsg(TT7);
               rstmbk();
               outprf(usrnum);
               vda->trade.shipno=vda->shipno;
               savetrade("W&WTRADE.REF",&vda->trade);
               usrptr->substt=ST_LEAVEBAR;
          }
     }
}

/* another deal, or done */
void tradeagain(int key)
{
     int yes;
     struct vda *vda;

     vda=vdaptr;
     if (gettext(key,3,64,8)) {
          yes=vda->input[0];
          if (yes == 'y' || yes == 'Y') {
               setmbk(pcmsg);
               prfmsg(TT9);
               rstmbk();
               outprf(usrnum);
               usrptr->substt=ST_TRADEITEM;
          }
          else {
               setmbk(pcmsg);
               prfmsg(OTBYE);
               rstmbk();
               outprf(usrnum);
               ships[vda->shipno]->credits+=vda->trade.cost*(long)vda->trade.days;
               usrptr->substt=ST_LEAVEBAR;
          }
     }
}

/* the answer to the informer */
void infoanswer(int key)
{
     if (gettext(key,3,64,16)) {
          usrptr->substt=ST_LEAVEBAR;
     }
}

/* append a trade deal to a file */
void savetrade(char *filename,struct trade *deal)
{
     int fd;

     if (!access(filename,0)) {
          if ((fd=open(filename,O_RDWR|O_APPEND|O_BINARY)) == -1) {
               shocst("ERROR - Can't open the W&WTRADE.REF","");
          }
          else {
               write(fd,deal,37);
               close(fd);
          }
     }
     else {
          if ((fd=open(filename,O_RDWR|O_CREAT|O_BINARY,S_IREAD|S_IWRITE)) == -1) {
               shocst("ERROR - Can't open W&WTRADE.REF file","");
          }
          else {
               write(fd,deal,37);
               close(fd);
          }
     }
}

/* an empty routine: runtrades() reads the deals */
void loadtrades()
{

}

/* does the solar system of the deal have a planet of this name? */
char findplanet(char *name)
{
     int i;
     struct vda *vda;

     vda=vdaptr;
     for (i=0;i < sectors[vda->trade.sector].nplanets;i++) {
          if (!stricmp(sectors[vda->trade.sector].planets[i]->name,name)) {
               vda->trade.planet=i;
               return(1);
          }
     }
     return(0);
}

/* the alcohol level, in a color that shows how bad it is */
void showalcohol()
{
     struct vda *vda;
     char color[16];
     char buf[80];

     vda=vdaptr;
     if (vda->alcohol > 0) {
          vda->alcohol=vda->alcohol-(int)((vda->curtime-vda->sobered)/5L);
          vda->sobered=vda->curtime;
          if (vda->alcohol < 0) {
               vda->alcohol=0;
          }
     }
     if (vda->alcohol > 209) {
          strcpy(color,"\33[0;31;40m");
     }
     else if (vda->alcohol > 150) {
          strcpy(color,"\33[1;33;40m");
     }
     else {
          strcpy(color,"\33[0;32;40m");
     }
     sprintf(buf,"\33[16;73H%s%d",color,vda->alcohol);
     prf(buf);
     prf("\33[0m");
     outprf(usrnum);
}
