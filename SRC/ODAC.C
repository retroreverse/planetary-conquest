#include "pc.h"

int color=31;
int column=64;
int step=1;

/* blinking lights on the ODAC, the ship's computer */
void twinkle(char first)
{
     struct vda *vda;
     char star[40];

     vda=vdaptr;
     vda->now=hrtval();
     if (first != 0) {
          vda->moved=hrtval();
          color=31;
          column=64;
          step=1;
          sprintf(star,"\33[16;%dH\33[1;%d;40m\262\33[0m",column,color);
          prf(star);
          outprf(usrnum);
          column++;
     }
     if (vda->now-vda->moved > 7500L) {
          vda->moved=hrtval();
          if (column > 77 || column < 65) {
               step*=-1;
               color++;
               if (color > 36) {
                    color=31;
               }
          }
          sprintf(star,"\33[16;%dH\33[1;%d;40m\262\33[0m",column,color);
          prf(star);
          outprf(usrnum);
          column+=step;
     }
}

/* draw the ODAC and its main menu */
void odacmenu()
{
     clearscreen();
     setmbk(pcmsg);
     prfmsg(ODAC);
     rstmbk();
     outprf(usrnum);
     odaclist(0,LIST1A);
     twinkle(1);
}

/* move the bar in an ODAC list */
void odaclist(int dir,int firstmsg)
{
     int i;
     struct vda *vda;
     char buf[80];
     char color[16];

     setmbk(pcmsg);
     clearscreen();
     vda=vdaptr;
     if (dir == 0) {
          for (i=0;i < 10;i++) {
               if (i == 0) {
                    strcpy(color,"\33[1;33;42m");
               }
               else {
                    strcpy(color,"\33[0;32;40m");
               }
               sprintf(buf,"\33[%d;39H%s %-21s",i+3,color,getmsg(firstmsg+i));
               prf(buf);
          }
     }
     else {
          i=vda->index;
          strcpy(color,"\33[0;32;40m");
          sprintf(buf,"\33[%d;39H%s %-21s\33[0m",i+3,color,getmsg(firstmsg+i));
          prf(buf);
          i=vda->index+=dir;
          strcpy(color,"\33[1;33;42m");
          sprintf(buf,"\33[%d;39H%s %-21s\33[0m",i+3,color,getmsg(firstmsg+i));
          prf(buf);
     }
     rstmbk();
     prf("\33[0;40m");
     outprf(usrnum);
}

/* a key in the ODAC's main menu */
void odackeys(int key)
{
     int i;
     struct vda *vda;
     char text[20];
     char credits[20];
     char shields[20];
     char weapon[26];
     char eta[30];

     vda=vdaptr;
     setmbk(pcmsg);
     switch (key) {
     case 'X':
     case 'x':
          usrptr->substt=ST_TOGALAXY;
          break;
     case '8':
     case CRSRUP:
          if (vda->index > 0) {
               odaclist(-1,LIST1A);
          }
          break;
     case '2':
     case CRSRDN:
          if (vda->index < 9) {
               odaclist(1,LIST1A);
          }
          break;
     case '\r':
     case ' ':
          switch (vda->index) {
          case 0:
               prfmsg(CLRODAC);
               vda->index=0;
               odaclist(0,LIST2A);
               vda->prevstate=ST_ODAC;
               usrptr->substt=ST_ODACSHIP;
               break;
          case 1:
               prfmsg(CLRODAC);
               vda->index=0;
               odaclist(0,LIST3A);
               vda->prevstate=ST_ODAC;
               usrptr->substt=ST_ODACPLAN;
               break;
          case 2:
               prfmsg(CLRODAC);
               vda->index=0;
               odaclist(0,LIST4A);
               vda->prevstate=ST_ODAC;
               usrptr->substt=ST_ODACITEM;
               break;
          case 3:
               prfmsg(CLRODAC);
               vda->index=0;
               odaclist(0,LIST5A);
               vda->prevstate=ST_ODAC;
               usrptr->substt=ST_ODACRACE;
               break;
          case 4:
               prfmsg(CLRODAC);
               for (i=0;i < 16;i++) {
                    if (ships[vda->shipno]->holds[i].type != -1) {
                         if (ships[vda->shipno]->holds[i].qty == 0) {
                              prfmsg(CARGINFO,i+2,i+1,ships[vda->shipno]->holds[i].qty,"Empty");
                         }
                         else {
                              itemname(text,ships[vda->shipno]->holds[i].type);
                              prfmsg(CARGINFO,i+2,i+1,ships[vda->shipno]->holds[i].qty,text);
                         }
                    }
               }
               outprf(usrnum);
               break;
          case 5:
               prfmsg(CLRODAC);
               sprintf(text,"%ld",ships[vda->shipno]->men);
               sprintf(credits,"%ld",ships[vda->shipno]->credits);
               sprintf(shields,"%ld",ships[vda->shipno]->shields);
               switch (ships[vda->shipno]->weapon) {
               case 0:
                    sprintf(weapon,"None");
                    break;
               case 1:
                    sprintf(weapon,"+%d Laser Cannon",ships[vda->shipno]->power);
                    break;
               case 2:
                    sprintf(weapon,"+%d Plasma Cannon",ships[vda->shipno]->power);
                    break;
               }
               prfmsg(SHIPINFO,ships[vda->shipno]->fuel,text,credits,shields,weapon);
               if (vda->nofuel != 0L) {
                    time(&vda->curtime);
                    i=(int)((vda->curtime-vda->nofuel)/60L);
                    i=15-i;
                    sprintf(eta,"\33[14;6H\33[0;36mFuel ship will arrive in approximately \33[1;36m%d \33[0;36mminutes",i);
                    prf(eta);
               }
               outprf(usrnum);
               break;
          case 6:
               prfmsg(CLRODAC);
               vda->index=0;
               odaclist(0,LIST6A);
               vda->prevstate=ST_ODAC;
               usrptr->substt=ST_ODACPORT;
               break;
          case 7:
               prfmsg(CLRODAC);
               vda->line=0;
               ninv=1;
               vda->scaninv=invtail;
               prf("\33[2;6H\33[1;36mSS Planet Name       You   Them");
               prf("\33[3;6H\33[0;36m--------------------------------");
               if (vda->scaninv == NULL) {
                    prf("\33[10;10H\33[0;36mNo invasions detected");
                    ninv=0;
               }
               else {
                    listinvasions();
               }
               if (usrptr->substt != ST_INVASIONS) {
                    outprf(usrnum);
               }
               break;
          case 8:
               listowned();
               vda->count=ships[vda->shipno]->active;
               vda->line=0;
               vda->listpos=0;
               prf("\33[2;6H\33[1;36mSS  Planet Name     Food Needed ");
               prf("\33[3;6H\33[0;36m--------------------------------");
               outprf(usrnum);
               usrptr->substt=ST_FOOD;
               break;
          case 9:
               usrptr->substt=ST_TOGALAXY;
               break;
          }
          break;
     }
     rstmbk();
}

/* a key in one of the ODAC's information lists */
void odachelp(int key,int listmsg,int textmsg,int last)
{
     int port;
     struct vda *vda;
     char ore1[10];
     char ore2[10];
     char ag1[10];
     char ag2[10];
     char gas[10];
     char workers[10];
     char holds[10];
     char fuel[10];
     char holdprice[10];

     vda=vdaptr;
     switch (key) {
     case 'X':
     case 'x':
          usrptr->substt=vda->prevstate;
          vda->index=0;
          odacmenu();
          break;
     case '8':
     case CRSRUP:
          if (vda->index > 0) {
               odaclist(-1,listmsg);
          }
          break;
     case '2':
     case CRSRDN:
          if (vda->index < last) {
               odaclist(1,listmsg);
          }
          break;
     case '\r':
     case ' ':
          setmbk(pcmsg);
          if (vda->index < last) {
               if (usrptr->substt == ST_ODACPORT) {
                    port=vda->index;
                    sprintf(ore1,"%ld",ports[port].qty[0]);
                    sprintf(ore2,"%ld",ports[port].qty[1]);
                    sprintf(ag1,"%ld",ports[port].qty[2]);
                    sprintf(ag2,"%ld",ports[port].qty[3]);
                    sprintf(gas,"%ld",ports[port].qty[4]);
                    sprintf(workers,"%ld",ports[port].qty[5]);
                    sprintf(holds,"%ld",ports[port].qty[6]);
                    sprintf(fuel,"%ld",ports[port].qty[7]);
                    sprintf(holdprice,"%ld",ports[port].holdprice);
                    prfmsg(SP0TXT,port,ore1,ports[port].price[0],ore2,ports[port].price[1],ag1,ports[port].price[2],ag2,ports[port].price[3],gas,ports[port].price[4],workers,ports[port].price[5],holds,holdprice,fuel,ports[port].fuelprice);
               }
               else {
                    prfmsg(textmsg+vda->index*2);
                    prfmsg(vda->index*2+textmsg+1);
               }
          }
          else {
               prfmsg(CLRODAC);
               vda->index=0;
               odaclist(0,LIST1A);
               usrptr->substt=ST_ODAC;
          }
          outprf(usrnum);
          rstmbk();
          break;
     }
}

/* ODAC: list the player's invasions */
void listinvasions()
{
     struct invasion *inv;
     char done;
     struct vda *vda;
     char buf[120];

     vda=vdaptr;
     done=0;
     inv=vda->scaninv;
     if (inv->playerid == vda->playerid) {
          sprintf(buf,"\33[%d;6H\33[0m%2d %-16s %5ld (%ld)",vda->line+4,inv->sector,sectors[inv->sector].planets[inv->planet],inv->troops,sectors[inv->sector].planets[inv->planet]->soldiers);
          prf(buf);
          vda->line++;
          if (vda->line >= 12) {
               done=1;
          }
     }
     inv=inv->next;
     if (inv == NULL) {
          done=1;
     }
     vda->scaninv=inv;
     if (!done) {
          ninv=1;
          usrptr->substt=ST_INVASIONS;
     }
     else {
          if (vda->line == 0) {
               prf("\33[10;10H\33[0;36mYou have no invasions");
          }
          ninv=0;
          usrptr->substt=ST_ODAC;
     }
}

/* ODAC: which planets lack food */
void foodreport()
{
     int sectno;
     int plnum;
     int i;
     long food;
     long people;
     long lacking;
     struct vda *vda;
     char buf[80];

     vda=vdaptr;
     if (vda->count > 0) {
          sectno=(ships[vda->shipno]->planets[vda->listpos]&0xff00)>>8;
          plnum=ships[vda->shipno]->planets[vda->listpos]&0xff;
          food=sectors[sectno].planets[plnum]->stock[2]+sectors[sectno].planets[plnum]->stock[3];
          people=sectors[sectno].planets[plnum]->men+sectors[sectno].planets[plnum]->workers[0]+sectors[sectno].planets[plnum]->workers[1]+sectors[sectno].planets[plnum]->workers[2]+sectors[sectno].planets[plnum]->workers[3]+sectors[sectno].planets[plnum]->workers[4]+sectors[sectno].planets[plnum]->soldiers;
          if (people > food) {
               lacking=people-food;
               sprintf(buf,"\33[%d;6H\33[1;33m%2d  \33[1;34m%-16s \33[1;31m%9ld",vda->line+++4,sectno,sectors[sectno].planets[plnum]->name,lacking);
               prf(buf);
               outprf(usrnum);
          }
          vda->count--;
          vda->listpos++;
          if (vda->line > 11) {
               vda->line=0;
               usrptr->substt=ST_FOODKEY;
          }
     }
     else {
          for (i=vda->line;i < 13;i++) {
               sprintf(buf,"\33[%d;6H                              ",i+4);
               prf(buf);
          }
          prf("\33[14;12H\33[1;37m--- End of report ---\33[0m");
          outprf(usrnum);
          usrptr->substt=ST_ODAC;
     }
}
