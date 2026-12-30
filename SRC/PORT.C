#include "pc.h"

/* send the map cells of the starport that changed since the last time */
void drawport()
{
     int y;
     int x;
     char changed;
     struct vda *vda;
     char buf[120];

     vda=vdaptr;
     changed=0;
     for (y=0;y < 16;y++) {
          for (x=0;x < 48;x++) {
               if (portmap[ships[vda->shipno]->port]->cell[x][y] != vda->galaxy[x][y]) {
                    if (portmap[ships[vda->shipno]->port]->cell[x][y] == 0) {
                         sprintf(buf,"\33[%d;%dH\33[1m \33[0m",y+2,x+2);
                    }
                    else if (ships[vda->shipno]->x == x && ships[vda->shipno]->y == y) {
                         sprintf(buf,"\33[%d;%dH\33[0m\33[1;36m\366\33[0m",y+2,x+2);
                    }
                    else {
                         sprintf(buf,"\33[%d;%dH\33[0m\33[1m%c\33[0m",y+2,x+2,portmap[ships[vda->shipno]->port]->cell[x][y]);
                    }
                    prf(buf);
                    vda->galaxy[x][y]=portmap[ships[vda->shipno]->port]->cell[x][y];
                    changed=1;
               }
          }
     }
     if (changed != 0) {
          outprf(usrnum);
     }
}

/* a key on the starport map */
void portkeys(int key)
{
     struct vda *vda;
     long now;

     vda=vdaptr;
     vda->count=0;
     switch (key) {
     case '4':
     case CRSRLF:
          if (ships[vda->shipno]->x > 0) {
               moveship(0);
               ships[vda->shipno]->defended=nearwall();
               if (ships[vda->shipno]->defended != 0) {
                    makenames();
               }
               if (vda->alcohol >= 210) {
                    setmbk(pcmsg);
                    prfmsg(COP2);
                    outprf(usrnum);
                    rstmbk();
                    usrptr->substt=ST_ARREST;
               }
          }
          break;
     case '7':
     case HOME:
          if (ships[vda->shipno]->y > 0 && ships[vda->shipno]->x > 0) {
               moveship(1);
               ships[vda->shipno]->defended=nearwall();
               if (ships[vda->shipno]->defended != 0) {
                    makenames();
               }
               if (vda->alcohol >= 210) {
                    setmbk(pcmsg);
                    prfmsg(COP2);
                    outprf(usrnum);
                    rstmbk();
                    usrptr->substt=ST_ARREST;
               }
          }
          break;
     case '8':
     case CRSRUP:
          if (ships[vda->shipno]->y > 0) {
               moveship(2);
               ships[vda->shipno]->defended=nearwall();
               if (ships[vda->shipno]->defended != 0) {
                    makenames();
               }
               if (vda->alcohol >= 210) {
                    setmbk(pcmsg);
                    prfmsg(COP2);
                    outprf(usrnum);
                    rstmbk();
                    usrptr->substt=ST_ARREST;
               }
          }
          break;
     case '9':
     case PGUP:
          if (ships[vda->shipno]->y > 0 && ships[vda->shipno]->x < 47) {
               moveship(3);
               ships[vda->shipno]->defended=nearwall();
               if (ships[vda->shipno]->defended != 0) {
                    makenames();
               }
               if (vda->alcohol >= 210) {
                    setmbk(pcmsg);
                    prfmsg(COP2);
                    outprf(usrnum);
                    rstmbk();
                    usrptr->substt=ST_ARREST;
               }
          }
          break;
     case '6':
     case CRSRRT:
          if (ships[vda->shipno]->x < 47) {
               moveship(4);
               ships[vda->shipno]->defended=nearwall();
               if (ships[vda->shipno]->defended != 0) {
                    makenames();
               }
               if (vda->alcohol >= 210) {
                    setmbk(pcmsg);
                    prfmsg(COP2);
                    outprf(usrnum);
                    rstmbk();
                    usrptr->substt=ST_ARREST;
               }
          }
          break;
     case '3':
     case PGDN:
          if (ships[vda->shipno]->y < 15 && ships[vda->shipno]->x < 47) {
               moveship(5);
               ships[vda->shipno]->defended=nearwall();
               if (ships[vda->shipno]->defended != 0) {
                    makenames();
               }
               if (vda->alcohol >= 210) {
                    setmbk(pcmsg);
                    prfmsg(COP2);
                    outprf(usrnum);
                    rstmbk();
                    usrptr->substt=ST_ARREST;
               }
          }
          break;
     case '2':
     case CRSRDN:
          if (ships[vda->shipno]->y < 15) {
               moveship(6);
               ships[vda->shipno]->defended=nearwall();
               if (ships[vda->shipno]->defended != 0) {
                    makenames();
               }
               if (vda->alcohol >= 210) {
                    setmbk(pcmsg);
                    prfmsg(COP2);
                    outprf(usrnum);
                    rstmbk();
                    usrptr->substt=ST_ARREST;
               }
          }
          break;
     case '1':
     case END:
          if (ships[vda->shipno]->y < 15 && ships[vda->shipno]->x > 0) {
               moveship(7);
               ships[vda->shipno]->defended=nearwall();
               if (ships[vda->shipno]->defended != 0) {
                    makenames();
               }
               if (vda->alcohol >= 210) {
                    setmbk(pcmsg);
                    prfmsg(COP2);
                    outprf(usrnum);
                    rstmbk();
                    usrptr->substt=ST_ARREST;
               }
          }
          break;
     case 'T':
     case 't':
          ships[vda->shipno]->defended=nearwall();
          if (ships[vda->shipno]->defended != 0) {
               vda->eyes=ships[vda->shipno]->port*6+320;
               vda->mouth=ships[vda->shipno]->port*6+318;
               setmbk(pcmsg);
               prfmsg(ships[vda->shipno]->port+TRADER1);
               prfmsg(BSMENU);
               rstmbk();
               outprf(usrnum);
               storelist(0,TRDRLSTA);
               shipstatus();
               usrptr->substt=ST_STORE;
          }
          else {
               notdocked();
          }
          break;
     case 'W':
     case 'w':
          ships[vda->shipno]->defended=nearwall();
          if (ships[vda->shipno]->defended != 0) {
               vda->eyes=ships[vda->shipno]->port*6+372;
               vda->mouth=ships[vda->shipno]->port*6+370;
               setmbk(pcmsg);
               prfmsg(ships[vda->shipno]->port+SYARD);
               prfmsg(BSMENU);
               rstmbk();
               outprf(usrnum);
               storelist(0,WEAPLSTA);
               shipstatus();
               usrptr->substt=ST_YARD;
          }
          else {
               notdocked();
          }
          break;
     case '*':
          ships[vda->shipno]->defended=nearwall();
          if (ships[vda->shipno]->defended != 0) {
               time(&vda->moved);
               time(&vda->stared);
               time(&vda->blinked);
               setmbk(pcmsg);
               prfmsg(BARTEND);
               prfmsg(BAROPT);
               prf("\33[2;30H\33[1;32mWelcome to the bar, friend!\33[0m");
               prf("\33[16;58H\33[0;30;47mAlcohol Level \33[40m     \33[0m");
               rstmbk();
               outprf(usrnum);
               usrptr->substt=ST_BAR;
          }
          else {
               notdocked();
          }
          break;
     case 'R':
     case 'r':
          ships[vda->shipno]->defended=nearwall();
          if (ships[vda->shipno]->defended != 0) {
               setmbk(pcmsg);
               time(&now);
               if (vda->rebuilt+86400L <= now) {
                    prfmsg(SUICIDE);
                    usrptr->substt=ST_REBUILD;
               }
               else {
                    prf("\33[1;33m\33[19;1H\aWe are extremely busy today, try again tomorrow                             ");
               }
               rstmbk();
               outprf(usrnum);
          }
          else {
               notdocked();
          }
          break;
     case 'B':
     case 'b':
          vda->index=0;
          battlescreen();
          usrptr->substt=ST_PORTFIGHT;
          break;
     case 'X':
     case 'x':
          usrptr->substt=ST_TOGALAXY;
          break;
     }
}

/* is the player's ship next to the starport's wall? */
char nearwall()
{
     int i;
     int port;
     int x;
     int y;
     struct vda *vda;
     int dx[8]={-1,0,1,-1,1,-1,0,1};
     int dy[8]={-1,-1,-1,0,0,1,1,1};

     vda=vdaptr;
     port=ships[vda->shipno]->port;
     x=ships[vda->shipno]->x;
     y=ships[vda->shipno]->y;
     for (i=0;i < 8;i++) {
          if (portmap[port]->cell[x+dx[i]][y+dy[i]] == 'x') {
               return(1);
          }
     }
     return(0);
}

/* tell the player to dock first */
void notdocked()
{
     setmbk(pcmsg);
     prfmsg(NOTDOCK);
     rstmbk();
     outprf(usrnum);
}

/* empty starport map with its walls */
void clearport()
{
     int i;
     struct vda *vda;
     int wallx[112]={23,24,22,23,24,25,22,25,22,25,21,22,25,26,18,19,20,21,26,27,28,29,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,18,19,20,21,26,27,28,29,21,22,25,26,22,25,22,25,22,23,24,25,23,24};
     int wally[112]={1,1,2,2,2,2,3,3,4,4,5,5,5,5,6,6,6,6,6,6,6,6,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,9,9,9,9,9,9,9,9,10,10,10,10,11,11,12,12,13,13,13,13,14,14};

     vda=vdaptr;
     memset(vda->galaxy,0,sizeof(struct map));
     for (i=0;i < 112;i++) {
          vda->galaxy[wallx[i]][wally[i]]='x';
     }
}

/* make the maps of the four starports */
void makeports()
{
     int i;
     int j;
     int x;
     int y;
     int wallx[112]={23,24,22,23,24,25,22,25,22,25,21,22,25,26,18,19,20,21,26,27,28,29,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,18,19,20,21,26,27,28,29,21,22,25,26,22,25,22,25,22,23,24,25,23,24};
     int wally[112]={1,1,2,2,2,2,3,3,4,4,5,5,5,5,6,6,6,6,6,6,6,6,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,9,9,9,9,9,9,9,9,10,10,10,10,11,11,12,12,13,13,13,13,14,14};

     for (i=0;i < 4;i++) {
          portmap[i]=alcmem(sizeof(struct map));
          memset(portmap[i],0,sizeof(struct map));
          for (j=0;j < 112;j++) {
               portmap[i]->cell[wallx[j]][wally[j]]='x';
          }
     }
     for (i=0;i < nships+1;i++) {
          if (ships[i]->docked != 0 && !ships[i]->destroyed) {
               x=ships[i]->x;
               y=ships[i]->y;
               portmap[ships[i]->port]->cell[x][y]=SHIPCHR;
          }
     }
}

/* make up the session's names: the back room's password and the strangers in the bar */
void makenames()
{
     struct vda *vda;

     vda=vdaptr;
     strcpy(vda->password,makename());
     strcpy(vda->informer,makename());
     strcpy(vda->trader,makename());
     strcpy(vda->stranger,makename());
     strcpy(vda->blort,makename());
}
