#include "pc.h"

/* draw the invasion screen */
void invadescreen()
{
     int plnum;
     long soldiers;
     int sectno;
     struct vda *vda;
     char buf[100];

     vda=vdaptr;
     clearscreen();
     plnum=nearplanet();
     if (plnum != -1) {
          sectno=ships[vda->shipno]->sector;
          soldiers=sectors[sectno].planets[plnum]->soldiers;
          setmbk(pcmsg);
          prfmsg(CLEAR1);
          prfmsg(INVADE);
          sprintf(buf,"\33[0;32m\33[4;5HAttacking Soldiers:");
          prf(buf);
          sprintf(buf,"\33[0;31m\33[5;5HSoldiers on Planet:  \33[0;31m%10ld",soldiers);
          prf(buf);
          sprintf(buf,"\33[0;31m\33[6;5HSatellites:");
          prf(buf);
          sprintf(buf,"\33[0;32m\33[8;5HShields:  \33[9;5H\33[0;32mDudes on Ship:       \33[1;32m%10ld",ships[vda->shipno]->men);
          prf(buf);
          rstmbk();
          vda->prevstate=ST_INVADE;
          usrptr->substt=ST_COUNTINV;
     }
     else {
          prf("\33[21;1H\33[K\33[21;1HThere is nothing there to invade!    ");
     }
}

/* land soldiers on a planet */
void deploy(int key)
{
     int sectno;
     int plnum;
     struct vda *vda;
     struct invasion *inv;
     char found;
     char done;
     char buf[140];

     vda=vdaptr;
     if (getnumber(key,5,72,8)) {
          sectno=ships[vda->shipno]->sector;
          plnum=nearplanet();
          vda->landing=atol(vda->input);
          if (ships[vda->shipno]->men < vda->landing) {
               prf("\33[21;1H\33[K\33[21;1HYou don't have that many men!");
               prf("\33[0;33m\33[8;52HSoldiers to deploy?         \33[8;72H\33[0m");
               outprf(usrnum);
               vda->amount=0L;
               usrptr->substt=ST_DEPLOY;
          }
          else if (vda->landing > 0L) {
               if (strcmp(sectors[sectno].planets[plnum]->owner,vda->alias)) {
                    ninv=1;
                    inv=invtail;
                    done=found=0;
                    if (inv == NULL) {
                         done=1;
                    }
                    while (!done) {
                         if (inv->sector == sectno && inv->planet == plnum && inv->shipno == vda->shipno) {
                              inv->troops+=vda->landing;
                              found=1;
                         }
                         if (inv->next == NULL) {
                              done=1;
                         }
                         else {
                              inv=inv->next;
                         }
                    }
                    ninv=0;
                    if (!found) {
                         addinvasion(sectno,plnum,vda->alias,vda->userid,vda->playerid,vda->shipno);
                    }
                    setmbk(pcmsg);
                    ships[vda->shipno]->men-=vda->landing;
                    prf("\33[8;52H                            ");
                    sprintf(buf,"\33[9;26H\33[1;32m%10ld",ships[vda->shipno]->men);
                    prf(buf);
                    vda->amount2=0L;
                    usrptr->substt=ST_COUNTINV;
                    vda->prevstate=ST_INVADE;
               }
               else {
                    prf("\33[0;33m\33[8;52H                          \33[0m");
                    outprf(usrnum);
                    usrptr->substt=ST_INVADE;
               }
          }
          else {
               prf("\33[0;33m\33[8;52H                          \33[0m");
               outprf(usrnum);
               usrptr->substt=ST_INVADE;
          }
     }
}

/* type a number at x,y; true when it is complete */
char getnumber(int key,int maxlen,int x,int y)
{
     struct vda *vda;
     char done;

     done=0;
     if (key < 255) {
          vda=vdaptr;
          if (key == '\r') {
               vda->input[((int)vda->amount)]=0;
               done=1;
               vda->amount=0L;
          }
          else if ((long)maxlen > vda->amount || key == '\b') {
               if (key == '\b') {
                    if (vda->amount > 0L) {
                         prf("\33[%d;%dH\33[1D \33[1D",y,x+(int)vda->amount);
                         vda->amount--;
                         outprf(usrnum);
                    }
               }
               else if ((long)maxlen > vda->amount && key >= '0' && key <= '9') {
                    prf("\33[%d;%dH\33[0;37m%c",y,x+(int)vda->amount,key);
                    vda->input[vda->amount++]=((char)key);
                    outprf(usrnum);
               }
          }
     }
     return(done);
}

/* type a text at x,y; true when it is complete */
char gettext(int key,int maxlen,int x,int y)
{
     struct vda *vda;
     char done;

     done=0;
     if (key < 255) {
          vda=vdaptr;
          if (key == '\r') {
               vda->input[((int)vda->amount)]=0;
               done=1;
               vda->amount=0L;
          }
          else if ((long)maxlen > vda->amount || key == '\b') {
               if (key == '\b') {
                    if (vda->amount > 0L) {
                         prf("\33[%d;%dH\33[1D \33[1D",y,x+(int)vda->amount);
                         vda->amount--;
                         outprf(usrnum);
                    }
               }
               else if ((long)maxlen > vda->amount && key >= ' ' && key <= 'z') {
                    prf("\33[%d;%dH\33[0;37m%c",y,x+(int)vda->amount,key);
                    vda->input[vda->amount++]=((char)key);
                    outprf(usrnum);
               }
          }
     }
     return(done);
}

/* start an invasion */
void addinvasion(int sectno,int plnum,char *alias,char *userid,long playerid,int shipno)
{
     struct vda *vda;
     char joined;
     struct invasion *inv;

     joined=0;
     vda=vdaptr;
     ninv=1;
     inv=invtail;
     if (invtail == NULL) {
          joined=1;
     }
     invtail=alcmem(81);
     if (joined != 0) {
          invtail->next=NULL;
          invtail->prev=NULL;
          invlist=invtail;
     }
     else {
          invtail->next=inv;
          invtail->next->prev=invtail;
     }
     invtail->prev=NULL;
     strcpy(invtail->alias,alias);
     strcpy(invtail->userid,userid);
     invtail->troops=vda->landing;
     invtail->playerid=playerid;
     invtail->shipno=shipno;
     invtail->sector=sectno;
     invtail->planet=plnum;
     invtail->over=vda->atkpage;
     vda->invasion=invtail;
     ninvobj++;
     ninv=0;
}

/* take an invasion off the list */
void delinvasion(struct invasion *inv)
{
     if (inv->prev != NULL) {
          if (invlist == inv && inv->next != NULL) {
               invlist=inv->next;
               inv->next->prev=inv->prev;
          }
          else if (invlist == inv) {
               invlist=inv->prev;
          }
          inv->prev->next=inv->next;
     }
     else if (inv->next == NULL) {
          invtail=invlist=NULL;
     }
     else {
          invtail=invlist=inv->next;
          inv->next->prev=NULL;
     }
     free(inv);
     ninvobj--;
}

/* find the player's invasion of a planet */
void findinvasion(int sectno,int plnum)
{
     struct vda *vda;
     struct invasion *inv;
     char found;

     vda=vdaptr;
     found=0;
     inv=invtail;
     while (inv != NULL && !found) {
          if (inv->sector == sectno && inv->planet == plnum && inv->playerid == vda->playerid) {
               vda->invasion=inv;
               found=1;
          }
          else {
               inv=inv->next;
          }
     }
     if (!found) {
          vda->invasion=NULL;
     }
}

/* add up a player's troops on a planet, a part at a time; true at the end */
char countinvaders(int sectno,int plnum,char *alias)
{
     struct invasion *inv;
     struct vda *vda;
     int i;

     vda=vdaptr;
     if (vda->amount2 == 0L) {
          inv=invtail;
     }
     else {
          inv=vda->scaninv;
     }
     for (i=0;i < 100;i++) {
          if (inv == NULL) {
               ninv=0;
               return(1);
          }
          if (inv->sector == sectno && inv->planet == plnum && !strcmp(inv->alias,alias)) {
               vda->amount2+=inv->troops;
          }
          inv=inv->next;
     }
     vda->scaninv=inv;
     ninv=1;
     return(0);
}

/* show who invades a planet, one at a time; true at the end */
char showinvaders(int sectno,int plnum)
{
     struct vda *vda;
     struct invasion *inv;
     char done;
     char buf[120];

     vda=vdaptr;
     if (plnum < 0) {
          return(0);
     }
     done=0;
     inv=vda->scaninv;
     if (inv == NULL) {
          return(1);
     }
     if (inv->sector == sectno && inv->planet == plnum) {
          if (vda->line == 0) {
               prf("\33[4;52H\33[1;31mPlanet is being attacked\33[0m");
          }
          if (vda->line < 10) {
               sprintf(buf,"\33[%d;52H\33[0;33m%-20s \33[0;36m%6ld",vda->line+6,inv->alias,inv->troops);
               prf(buf);
               outprf(usrnum);
          }
          else {
               done=1;
          }
          vda->line++;
     }
     inv=inv->next;
     if (inv == NULL) {
          done=1;
     }
     vda->scaninv=inv;
     return(done);
}
