#include "pc.h"

/* the module's status handler: animation and screens that are drawn in parts */
void gamestatus()
{
     int sectno;
     int plnum;
     struct vda *vda;
     int event;
     char buf[120];

     vda=vdaptr;
     event=status;
     switch (event) {
     case 4:
          playgame();
          if (usrptr->substt != ST_LEFT) {
               btuinj(usrnum,CYCLE);
          }
          break;
     case CYCLE:
          playgame();
          switch (usrptr->substt) {
          case ST_CHECKWIN:
               checkwheels();
               break;
          case ST_SPIN:
               spinwheels();
               break;
          case ST_BARTALK:
               animateface(vda->eyes,vda->mouth,0,0);
               break;
          case ST_BAR:
               animateface(BTEYES1,BTMOUTH1,BARTLK1,12);
               break;
          case ST_DRINK:
               if (!vda->toldtip) {
                    animateface(BTEYES1,BTMOUTH1,0,0);
               }
               time(&vda->blinked);
               if (vda->blinked-vda->stared > 30L) {
                    vda->toldtip=0;
                    setmbk(pcmsg);
                    prfmsg(CLBARTLK);
                    prfmsg(BUYDRINK);
                    rstmbk();
                    time(&vda->stared);
                    outprf(usrnum);
               }
               break;
          case ST_BEATUP:
               time(&vda->blinked);
               if (vda->blinked-vda->stared >= 2L) {
                    switch (vda->index) {
                    case 1:
                         setmbk(pcmsg);
                         prfmsg(OW);
                         rstmbk();
                         outprf(usrnum);
                         vda->index=2;
                         time(&vda->stared);
                         break;
                    default:
                         time(&vda->fueltime);
                         vda->fueltime+=900L;
                         setmbk(pcmsg);
                         prfmsg(HOSPITAL,15);
                         rstmbk();
                         outprf(usrnum);
                         usrptr->substt=ST_HOSPITAL;
                         break;
                    }
               }
               break;
          case ST_INVASIONS:
               listinvasions();
               outprf(usrnum);
               break;
          case ST_SCANSHIPS:
               scanships();
               break;
          case ST_SCANPLAYERS:
               vda->index+=10;
               scanplayers();
               break;
          case ST_COUNTINV:
               sectno=ships[vda->shipno]->sector;
               plnum=nearplanet();
               if (countinvaders(sectno,plnum,vda->alias)) {
                    sprintf(buf,"\33[4;26H\33[1;32m%10ld",vda->amount2);
                    prf(buf);
                    if (vda->amount2 != 0L) {
                         setmbk(pcmsg);
                         prfmsg(INVRET);
                         rstmbk();
                    }
                    outprf(usrnum);
                    usrptr->substt=vda->prevstate;
               }
               break;
          case ST_RECALL:
               if (ninv == 0) {
                    delinvasion(vda->invasion);
                    usrptr->substt=vda->prevstate;
               }
               break;
          case ST_SCANINV:
               sectno=ships[vda->shipno]->sector;
               plnum=nearplanet();
               ninv=1;
               if (showinvaders(sectno,plnum)) {
                    if (vda->line == 0) {
                         prf("\33[4;52HNo invasions detected");
                    }
                    outprf(usrnum);
                    usrptr->substt=ST_SYSKEY;
               }
               ninv=0;
               dbgprintf("gCycleInUse: %d",0);
               break;
          case ST_FOOD:
               foodreport();
               break;
          case ST_FINDHOME:
               homeplanet();
               if (usrptr->substt != ST_FINDHOME) {
                    findship(&ships[vda->shipno]->galx,&ships[vda->shipno]->galy);
                    ships[vda->shipno]->oldx=ships[vda->shipno]->destx=ships[vda->shipno]->galx;
                    ships[vda->shipno]->oldy=ships[vda->shipno]->desty=ships[vda->shipno]->galy;
                    vda->curx=ships[vda->shipno]->galx;
                    vda->cury=ships[vda->shipno]->galy;
               }
               break;
          case ST_ASKRACE:
               askrace();
               outprf(usrnum);
               usrptr->substt=ST_PICKRACE;
               break;
          case ST_STORY:
               vda->moved=hrtval();
               animate();
               break;
          case ST_SYSFIGHT:
               drawsystem();
               break;
          case ST_PORT:
          case ST_PORTFIGHT:
               drawport();
               break;
          case ST_TOMENU:
               clearscreen();
               mainmenu();
               outprf(usrnum);
               usrptr->substt=ST_MENU;
               break;
          case ST_SYSTEM:
               if (ships[vda->shipno]->destroyed != 0) {
                    clearscreen();
                    mainmenu();
                    outprf(usrnum);
                    usrptr->substt=ST_MENU;
               }
               else {
                    drawsystem();
               }
               break;
          case ST_GALAXY:
               if (vda->nofuel == 0L && !ships[vda->shipno]->docked && ships[vda->shipno]->fuel < 250) {
                    time(&vda->nofuel);
                    sprintf(buf,"\33[19;1H\33[K\33[19;1H\a\33[1;31mOUT OF FUEL: \33[1;33mDispatching fuel ship... ETA 15 minutes");
                    prf(buf);
                    sprintf(buf,"\33[20;1H\33[K\33[20;1H\33[0;36mSee \33[1;36mODAC \33[0;36m'Ship Info' for fuel ship ETA");
                    prf(buf);
                    outprf(usrnum);
               }
               else if (vda->nofuel != 0L) {
                    time(&vda->curtime);
                    if (vda->nofuel+900L < vda->curtime) {
                         vda->nofuel=0L;
                         refuel();
                    }
               }
               if (ships[vda->shipno]->redraw != 0) {
                    drawship();
                    if (ships[vda->shipno]->docked != 0) {
                         setmbk(pcmsg);
                         prfmsg(DOCKOPT);
                         rstmbk();
                    }
                    else if (ships[vda->shipno]->visible != 0) {
                         setmbk(pcmsg);
                         prfmsg(SSOPT);
                         rstmbk();
                    }
                    outprf(usrnum);
               }
               break;
          case ST_TOGALAXY:
               if (ships[vda->shipno]->destroyed != 0) {
                    clearscreen();
                    mainmenu();
                    outprf(usrnum);
                    usrptr->substt=ST_MENU;
               }
               else {
                    showgalaxy();
                    outprf(usrnum);
                    usrptr->substt=ST_GALAXY;
               }
               break;
          case ST_TOSYSTEM:
               if (ships[vda->shipno]->destroyed != 0) {
                    clearscreen();
                    mainmenu();
                    outprf(usrnum);
                    usrptr->substt=ST_MENU;
               }
               else {
                    showsystem();
                    outprf(usrnum);
                    usrptr->substt=ST_SYSTEM;
               }
               break;
          case ST_STORE:
               animateface(vda->eyes,vda->mouth,TTXT1A,3);
               break;
          case ST_STOREQTY:
               animateface(vda->eyes,vda->mouth,0,3);
               break;
          case ST_STOREMSG:
               if (!vda->toldtip) {
                    animateface(vda->eyes,vda->mouth,0,3);
               }
               break;
          case ST_YARD:
               animateface(vda->eyes,vda->mouth,STXT2A,3);
               break;
          case ST_ODAC:
          case ST_ODACSHIP:
          case ST_ODACPLAN:
          case ST_ODACITEM:
          case ST_ODACRACE:
          case ST_ODACPORT:
          case ST_FOODKEY:
               twinkle(0);
               break;
          case ST_TOBATTLE:
               battlescreen();
               usrptr->substt=ST_BATTLE;
               break;
          }
          if (usrptr->substt != ST_LEFT) {
               btuinj(usrnum,CYCLE);
          }
          break;
     case 251:
     case 254:
          btucls(usrnum);
          btucli(usrnum);
          break;
     default:
          dfsthn();
          break;
     }
}

/* the keys a player typed, by screen */
void playgame()
{
     int key;
     char leave;
     int sectno;
     int plnum;
     int pick;
     int fd;
     int port;
     int x;
     int y;
     struct vda *vda;
     int passes=3;
     char buf[120];
     char line[26];
     char *list[10]={"Garkatoid","Humanoid","Hemaroid","Thungpah","Plimsie","Mechanoid","Phiblian","Fragtalac","Ocoloid","Zaxmolian"};

     vda=vdaptr;
     do {
          key=readkey(&vda->cmd);
          if (key != 0) {
               switch (usrptr->substt) {
               case ST_ANYKEY:
                    usrptr->substt=vda->prevstate;
                    break;
               case ST_GALAXYKEY:
                    showgalaxy();
                    outprf(usrnum);
                    usrptr->substt=vda->prevstate;
                    break;
               case ST_INTRO:
                    clearscreen();
                    mainmenu();
                    outprf(usrnum);
                    usrptr->substt=ST_MENU;
                    break;
               case ST_SCOREKEY:
                    clearscreen();
                    setmbk(pcmsg);
                    prfmsg(SCOREMNU);
                    outprf(usrnum);
                    rstmbk();
                    usrptr->substt=ST_SCOREMENU;
                    break;
               case ST_SYSOP:
                    switch (key) {
                    case 'S':
                    case 's':
                         vda->index=0;
                         vda->count=0;
                         if (nships != -1) {
                              editship();
                              usrptr->substt=ST_EDITSHIP;
                         }
                         else {
                              prf("\33[15;21H\33[1;31mNo ships have been built at this time.");
                              outprf(usrnum);
                         }
                         break;
                    case 'P':
                    case 'p':
                         break;
                    default:
                         break;
                    case 'X':
                    case 'x':
                         usrptr->substt=ST_TOMENU;
                         break;
                    }
                    break;
               case ST_EDITPORT:
                    if (key > 'Z') {
                         key-=32;
                    }
                    switch (key) {
                    case 'A':
                    case 'B':
                    case 'C':
                    case 'D':
                    case 'E':
                    case 'F':
                    case 'G':
                    case 'H':
                    case 'I':
                    case 'J':
                    case 'K':
                    case 'L':
                    case 'M':
                    case 'N':
                    case 'O':
                    case 'P':
                    case 'Q':
                    case 'R':
                    case 'S':
                    case 'T':
                         vda->count=key-64;
                         prf("\33[16;5H\33[1;32mEnter new value:                 ");
                         outprf(usrnum);
                         vda->prevstate=ST_EDITPORT;
                         usrptr->substt=ST_EDITVALUE;
                         break;
                    case '+':
                    case '>':
                    case PGUP:
                         if (vda->index < 3) {
                              vda->index++;
                         }
                         else {
                              vda->index=0;
                         }
                         editport();
                         break;
                    case '-':
                    case '<':
                    case PGDN:
                         if (vda->index > 0) {
                              vda->index--;
                         }
                         else {
                              vda->index=3;
                         }
                         editport();
                         break;
                    case 'X':
                         saveports();
                         mainmenu();
                         outprf(usrnum);
                         usrptr->substt=ST_MENU;
                    }
                    break;
               case ST_EDITSHIP:
                    if (key > 'Z') {
                         key-=32;
                    }
                    switch (key) {
                    case 'B':
                         prf("\33[15;5H\33[1;5;31mWarning: \33[0;33mChanging this will reset user.  Press \33[1;33mRETURN \33[0;33mto abort.");
                    case 'A':
                    case 'C':
                    case 'D':
                    case 'E':
                    case 'F':
                    case 'G':
                    case 'H':
                         vda->count=key-64;
                         prf("\33[16;5H\33[1;32mEnter new value:                 ");
                         outprf(usrnum);
                         vda->prevstate=ST_EDITSHIP;
                         usrptr->substt=ST_EDITVALUE;
                         break;
                    case '+':
                    case '>':
                    case PGUP:
                         if (vda->index >= nships) {
                              vda->index=0;
                         }
                         else {
                              vda->index++;
                         }
                         editship();
                         break;
                    case '-':
                    case '<':
                    case PGDN:
                         if (vda->index == 0) {
                              vda->index=nships;
                         }
                         else {
                              vda->index--;
                         }
                         editship();
                         break;
                    case 'X':
                    case 'x':
                         mainmenu();
                         outprf(usrnum);
                         usrptr->substt=ST_MENU;
                    }
                    break;
               case ST_EDITVALUE:
                    if (vda->count == 1) {
                         if (gettext(key,19,22,16)) {
                              if (vda->input[0] != 0) {
                                   strcpy(ships[vda->index]->alias,vda->input);
                              }
                              editship();
                              setbtv(shpbtv);
                              if (acqbtv(NULL,&ships[vda->index]->shipno,1)) {
                                   updbtv(ships[vda->index]);
                              }
                              rstbtv();
                              usrptr->substt=vda->prevstate;
                         }
                    }
                    else {
                         if (getnumber(key,7,22,16)) {
                              vda->price=atol(vda->input);
                              switch (vda->count) {
                              case 2:
                                   if (vda->price == 999L) {
                                        clearship(vda->index);
                                   }
                                   break;
                              case 3:
                                   if (vda->price <= 30000L) {
                                        ships[vda->index]->fuel=((int)vda->price);
                                   }
                                   break;
                              case 4:
                                   if (vda->price <= 25000L) {
                                        ships[vda->index]->men=vda->price;
                                   }
                                   break;
                              case 5:
                                   if (vda->price <= 25000000L) {
                                        ships[vda->index]->credits=vda->price;
                                   }
                                   break;
                              case 6:
                                   if (vda->price <= 1000000L) {
                                        ships[vda->index]->shields=vda->price;
                                   }
                                   break;
                              case 7:
                                   if (vda->price <= 2L) {
                                        ships[vda->index]->weapon=((int)vda->price);
                                   }
                                   break;
                              case 8:
                                   if (vda->price <= 5000L) {
                                        ships[vda->index]->power=((int)vda->price);
                                   }
                                   break;
                              }
                              editship();
                              setbtv(shpbtv);
                              if (acqbtv(NULL,&ships[vda->index]->shipno,1)) {
                                   updbtv(ships[vda->index]);
                              }
                              rstbtv();
                              usrptr->substt=ST_EDITSHIP;
                         }
                    }
                    break;
               case ST_HELP2:
                    setmbk(pcmsg);
                    prfmsg(HLPFRAME);
                    prfmsg(HELP2);
                    rstmbk();
                    outprf(usrnum);
                    usrptr->substt=ST_HELP3;
                    break;
               case ST_HELP3:
                    setmbk(pcmsg);
                    prfmsg(HLPFRAME);
                    prfmsg(HELP3);
                    rstmbk();
                    outprf(usrnum);
                    usrptr->substt=ST_INTRO;
                    break;
               case ST_MENU:
                    switch (key) {
                    case CTRLP:
                         vda->atkpage=(char)!vda->atkpage;
                         prf("\33[20;1H\33[K\33[20;1H\33[1;36m\aAttack page is now ");
                         if (vda->atkpage != 0) {
                              prf("on.");
                         }
                         else {
                              prf("off.");
                         }
                         outprf(usrnum);
                         break;
                    case 'H':
                    case 'h':
                         setmbk(pcmsg);
                         prfmsg(HLPFRAME);
                         prfmsg(HELP1);
                         rstmbk();
                         outprf(usrnum);
                         usrptr->substt=ST_HELP2;
                         break;
                    case '!':
                         if (maxusers > 1L) {
                              if (haskey(regcode)) {
                                   sysopmenu();
                                   outprf(usrnum);
                                   usrptr->substt=ST_SYSOP;
                              }
                         }
                         else {
                              setmbk(pcmsg);
                              prfmsg(NOTREG);
                              rstmbk();
                              outprf(usrnum);
                         }
                         break;
                    case 'P':
                    case 'p':
                         time(&vda->curtime);
                         if (!access("W&WPCWIN.REF",0)) {
                              if ((fd=open("W&WPCWIN.REF",O_RDWR|O_BINARY)) == -1) {
                                   shocst("ERROR - Can't open W&WPCWIN.REF","");
                              }
                              else {
                                   setmem(buf,20,0);
                                   read(fd,buf,19);
                                   close(fd);
                                   setmbk(pcmsg);
                                   prfmsg(WINNER);
                                   rstmbk();
                                   pick=40-((unsigned)strlen(buf)>>1);
                                   sprintf(line,"\33[5;%dH\33[1;5;32m%s\33[0m",pick,buf);
                                   prf(line);
                                   outprf(usrnum);
                                   usrptr->substt=ST_INTRO;
                              }
                         }
                         else {
                              entergame();
                         }
                         break;
                    case 'S':
                    case 's':
                         setmbk(pcmsg);
                         prfmsg(SCOREMNU);
                         outprf(usrnum);
                         rstmbk();
                         usrptr->substt=ST_SCOREMENU;
                         break;
                    case 'X':
                    case 'x':
                         clearscreen();
                         setmbk(pcmsg);
                         prfmsg(PCBYE);
                         outprf(usrnum);
                         rstmbk();
                         usrptr->substt=ST_LEAVE;
                         break;
                    }
                    break;
               case ST_SCOREMENU:
                    switch (key) {
                    case 'T':
                    case 't':
                         vda->index=0;
                         vda->count=0;
                         if (nships > -1) {
                              scanplayers();
                              usrptr->substt=ST_SCANPLAYERS;
                         }
                         else {
                              showplayers();
                              outprf(usrnum);
                              usrptr->substt=ST_SCOREKEY;
                         }
                         break;
                    case 'B':
                    case 'b':
                         vda->index=0;
                         if (nships > -1) {
                              prf("\33[2JScanning All Ships...");
                              scanships();
                              outprf(usrnum);
                              usrptr->substt=ST_SCANSHIPS;
                         }
                         else {
                              showships();
                              usrptr->substt=ST_SCOREKEY;
                         }
                         break;
                    case 'H':
                    case 'h':
                         showhonor();
                         usrptr->substt=ST_SCOREKEY;
                         break;
                    case 'X':
                    case 'x':
                         mainmenu();
                         outprf(usrnum);
                         usrptr->substt=ST_MENU;
                    }
                    break;
               case ST_PICKRACE:
                    switch (key) {
                    case '8':
                    case CRSRUP:
                         if (vda->amount > 0L) {
                              vda->amount--;
                         }
                         showrace(((int)vda->amount));
                         outprf(usrnum);
                         break;
                    case '2':
                    case CRSRDN:
                         if (vda->amount < 9L) {
                              vda->amount++;
                         }
                         showrace(((int)vda->amount));
                         outprf(usrnum);
                         break;
                    case '\r':
                    case ' ':
                         vda->race=((int)vda->amount);
                         prf("\33[21;1H\33[K\33[21;2HAre you sure this is the race you want (Y/N) ?");
                         outprf(usrnum);
                         usrptr->substt=ST_RACEOK;
                         break;
                    }
                    break;
               case ST_RACEOK:
                    if (key == 'Y' || key == 'y') {
                         if (nships == 0) {
                              setmbk(pcmsg);
                              sprintf(buf,"%s",getmsg(NEWGAME));
                              addnews(-1L,buf);
                              rstmbk();
                         }
                         setmbk(pcmsg);
                         prfmsg(PIKALIAS);
                         prf("\33[21;2H\33[K");
                         outprf(usrnum);
                         rstmbk();
                         vda->index=0;
                         vda->prevstate=ST_FINDHOME;
                         usrptr->substt=ST_ALIAS;
                    }
                    else {
                         vda->index=0;
                         prf("\33[21;2H\33[K");
                         outprf(usrnum);
                         usrptr->substt=ST_PICKRACE;
                    }
                    break;
               case ST_ALIAS:
                    aliaskeys(key);
                    strcpy(ships[vda->shipno]->alias,vda->alias);
                    outprf(usrnum);
                    break;
               case ST_ALIASOK:
                    if (key == 'Y' || key == 'y') {
                         clearscreen();
                         setmbk(pcmsg);
                         prfmsg(INTROGUY);
                         prfmsg(INTROMSG,vda->alias);
                         rstmbk();
                         outprf(usrnum);
                         sprintf(buf,"\33[0;36mA \33[1;36m%s \33[0;36mcalled \33[1;36m%s\33[0;36m has entered this galaxy.",list[vda->race],vda->alias);
                         addnews(-1L,buf);
                         usrptr->substt=ST_STORY;
                    }
                    else {
                         prf("\33[21;2H\33[K");
                         prf("\33[11;29H                    \33[0m");
                         outprf(usrnum);
                         vda->index=0;
                         usrptr->substt=ST_ALIAS;
                    }
                    break;
               case ST_STORY:
                    clearscreen();
                    setmbk(pcmsg);
                    prfmsg(HLPFRAME);
                    prfmsg(HELP1);
                    rstmbk();
                    outprf(usrnum);
                    usrptr->substt=ST_STORY2;
                    break;
               case ST_STORY2:
                    clearscreen();
                    setmbk(pcmsg);
                    prfmsg(HLPFRAME);
                    prfmsg(HELP2);
                    rstmbk();
                    outprf(usrnum);
                    usrptr->substt=ST_STORY3;
                    break;
               case ST_STORY3:
                    clearscreen();
                    setmbk(pcmsg);
                    prfmsg(HLPFRAME);
                    prfmsg(HELP3);
                    rstmbk();
                    outprf(usrnum);
                    vda->prevstate=ST_TOGALAXY;
                    usrptr->substt=ST_ANYKEY;
                    break;
               case ST_PLANNAME:
                    if (gettext(key,16,27,19)) {
                         sectno=vda->sector;
                         plnum=vda->planet;
                         if (vda->input[0] != 0) {
                              strcpy(sectors[sectno].planets[plnum]->name,vda->input);
                         }
                         sprintf(buf,"\33[1;32m\33[2;10H%-16s",sectors[sectno].planets[plnum]->name);
                         prf(buf);
                         prf("\33[19;1H\33[K");
                         outprf(usrnum);
                         usrptr->substt=ST_PLANET;
                    }
                    break;
               case ST_SYSTEM:
                    switch (key) {
                    case 'H':
                    case 'h':
                         clearscreen();
                         setmbk(pcmsg);
                         prfmsg(HLPFRAME);
                         prfmsg(HELP4);
                         rstmbk();
                         outprf(usrnum);
                         usrptr->substt=ST_SYSKEY;
                         break;
                    case 'B':
                    case 'b':
                         battlescreen();
                         usrptr->substt=ST_SYSFIGHT;
                         break;
                    case 'I':
                    case 'i':
                         vda->amount2=0L;
                         invadescreen();
                         if (vda->amount2 > 0L) {
                              setmbk(pcmsg);
                              prfmsg(INVRET);
                              rstmbk();
                              outprf(usrnum);
                              break;
                         }
                         outprf(usrnum);
                         break;
                    case 'S':
                    case 's':
                         plnum=scanplanet();
                         if (plnum != -1) {
                              vda->line=0;
                              vda->scaninv=invtail;
                              usrptr->substt=ST_SCANINV;
                         }
                         break;
                    case 'C':
                    case 'c':
                         transferscreen();
                         break;
                    case '4':
                    case CRSRLF:
                         if (ships[vda->shipno]->x > 0) {
                              moveship(0);
                         }
                         break;
                    case '7':
                    case HOME:
                         if (ships[vda->shipno]->y > 0 && ships[vda->shipno]->x > 0) {
                              moveship(1);
                         }
                         break;
                    case '8':
                    case CRSRUP:
                         if (ships[vda->shipno]->y > 0) {
                              moveship(2);
                         }
                         break;
                    case '9':
                    case PGUP:
                         if (ships[vda->shipno]->y > 0 && ships[vda->shipno]->x < 47) {
                              moveship(3);
                         }
                         break;
                    case '6':
                    case CRSRRT:
                         if (ships[vda->shipno]->x < 47) {
                              moveship(4);
                         }
                         break;
                    case '3':
                    case PGDN:
                         if (ships[vda->shipno]->y < 15 && ships[vda->shipno]->x < 47) {
                              moveship(5);
                         }
                         break;
                    case '2':
                    case CRSRDN:
                         if (ships[vda->shipno]->y < 15) {
                              moveship(6);
                         }
                         break;
                    case '1':
                    case END:
                         if (ships[vda->shipno]->y < 15 && ships[vda->shipno]->x > 0) {
                              moveship(7);
                         }
                         break;
                    case 'X':
                    case 'x':
                         usrptr->substt=ST_TOGALAXY;
                         break;
                    }
                    break;
               case ST_SYSKEY:
                    showsystem();
                    outprf(usrnum);
                    usrptr->substt=ST_SYSTEM;
                    break;
               case ST_TRANSFER:
                    transferkeys(key);
                    vda->line=0;
                    break;
               case ST_TRANSQTY:
                    if (key != CRSRUP && key != CRSRDN) {
                         amountkeys(key);
                    }
                    break;
               case ST_GALAXY:
                    switch (key) {
                    case '@':
                         sprintf(buf,"\33[23;1H\33[K\33[23;1HDestination: [%d, %d]",ships[vda->shipno]->destx,ships[vda->shipno]->desty);
                         prf(buf);
                         outprf(usrnum);
                         break;
                    case CTRLP:
                         vda->atkpage=(char)!vda->atkpage;
                         prf("\33[20;1H\33[K\33[20;1H\33[1;36m\aAttack page is now ");
                         if (vda->atkpage != 0) {
                              prf("on.");
                         }
                         else {
                              prf("off.");
                         }
                         outprf(usrnum);
                         break;
                    case 'L':
                    case 'l':
                         prf("\33[23;1H\33[K\33[23;1HFind which solar system? ");
                         outprf(usrnum);
                         usrptr->substt=ST_FINDSUN;
                         break;
                    case ' ':
                         setcourse();
                         break;
                    case 'E':
                    case 'e':
                         if (vda->alcohol >= 210) {
                              setmbk(pcmsg);
                              prfmsg(COP2);
                              outprf(usrnum);
                              rstmbk();
                              usrptr->substt=ST_ARREST;
                              break;
                         }
                         if (ships[vda->shipno]->fuel < 2000) {
                              lowfuel();
                         }
                         if (ships[vda->shipno]->galx == ships[vda->shipno]->setx && ships[vda->shipno]->galy == ships[vda->shipno]->sety) {
                              sprintf(buf,"\33[20;1H\33[K\33[20;1H\33[1;33mChanging course at this time would put too much stress on the engines.");
                              prf(buf);
                              sprintf(buf,"\33[21;1H\33[K\33[21;1H\33[0;31mUnable to comply!");
                              prf(buf);
                              outprf(usrnum);
                              break;
                         }
                         setmbk(pcmsg);
                         prfmsg(NOOPT);
                         outprf(usrnum);
                         rstmbk();
                         time(&ships[vda->shipno]->lastmove);
                         if (ships[vda->shipno]->docked != 0) {
                              port=ships[vda->shipno]->port;
                              x=ships[vda->shipno]->x;
                              y=ships[vda->shipno]->y;
                              portmap[port]->cell[x][y]=0;
                              ships[vda->shipno]->defended=0;
                         }
                         sectno=ships[vda->shipno]->sector;
                         sysmap[sectno]->cell[ships[vda->shipno]->x][ships[vda->shipno]->y]=0;
                         ships[vda->shipno]->visible=0;
                         ships[vda->shipno]->docked=0;
                         ships[vda->shipno]->destx=ships[vda->shipno]->setx;
                         ships[vda->shipno]->desty=ships[vda->shipno]->sety;
                         sprintf(buf,"\33[20;1H\33[K\33[20;1H\33[0;33mEngines engaged sir...");
                         prf(buf);
                         outprf(usrnum);
                         break;
                    case 'S':
                    case 's':
                         if (ships[vda->shipno]->visible != 0) {
                              memset(vda->screen,0,sizeof(struct map));
                              showsystem();
                              outprf(usrnum);
                              usrptr->substt=ST_SYSTEM;
                         }
                         else if (ships[vda->shipno]->docked != 0) {
                              portscreen();
                         }
                         break;
                    case 'C':
                    case 'c':
                         clearscreen();
                         setmbk(pcmsg);
                         prfmsg(COM);
                         outprf(usrnum);
                         rstmbk();
                         usrptr->substt=ST_NEWSMENU;
                         break;
                    case 'P':
                    case 'p':
                         vda->index=vda->listpos=0;
                         vda->page=1;
                         clearscreen();
                         setmbk(pcmsg);
                         prfmsg(PMINFO);
                         prfmsg(PLANMAN);
                         rstmbk();
                         showplanet();
                         vda->count=0;
                         movetask(0);
                         outprf(usrnum);
                         break;
                    case 'O':
                    case 'o':
                         vda->index=0;
                         odacmenu();
                         vda->prevstate=ST_TOGALAXY;
                         usrptr->substt=ST_ODAC;
                         break;
                    case '4':
                    case CRSRLF:
                         if (vda->curx > 0) {
                              movecursor(0);
                         }
                         break;
                    case '7':
                    case HOME:
                         if (vda->cury > 0 && vda->curx > 0) {
                              movecursor(1);
                         }
                         break;
                    case '8':
                    case CRSRUP:
                         if (vda->cury > 0) {
                              movecursor(2);
                         }
                         break;
                    case '9':
                    case PGUP:
                         if (vda->cury > 0 && vda->curx < 47) {
                              movecursor(3);
                         }
                         break;
                    case '6':
                    case CRSRRT:
                         if (vda->curx < 47) {
                              movecursor(4);
                         }
                         break;
                    case '3':
                    case PGDN:
                         if (vda->cury < 15 && vda->curx < 47) {
                              movecursor(5);
                         }
                         break;
                    case '2':
                    case CRSRDN:
                         if (vda->cury < 15) {
                              movecursor(6);
                         }
                         break;
                    case '1':
                    case END:
                         if (vda->cury < 15 && vda->curx > 0) {
                              movecursor(7);
                         }
                         break;
                    case 'X':
                    case 'x':
                         saveuser();
                         mainmenu();
                         outprf(usrnum);
                         usrptr->substt=ST_MENU;
                         break;
                    }
                    break;
               case ST_NEWSMENU:
                    switch (key) {
                    case 'G':
                    case 'g':
                         time(&vda->newspos);
                         vda->atstart=1;
                         vda->atend=0;
                         vda->newsfor=-1L;
                         shownews(vda->newsfor,0);
                         usrptr->substt=ST_NEWS;
                         break;
                    case 'P':
                    case 'p':
                         time(&vda->newspos);
                         vda->atstart=1;
                         vda->atend=0;
                         vda->newsfor=vda->playerid;
                         shownews(vda->newsfor,0);
                         usrptr->substt=ST_NEWS;
                         break;
                    case 'X':
                    case 'x':
                         usrptr->substt=ST_TOGALAXY;
                    }
                    break;
               case ST_NEWS:
                    switch (key) {
                    case 'P':
                    case 'p':
                         shownews(vda->newsfor,1);
                         break;
                    case 'N':
                    case 'n':
                         shownews(vda->newsfor,0);
                         break;
                    case 'X':
                    case 'x':
                         clearscreen();
                         setmbk(pcmsg);
                         prfmsg(COM);
                         outprf(usrnum);
                         rstmbk();
                         usrptr->substt=ST_NEWSMENU;
                    }
                    break;
               case ST_INVADE:
                    switch (key) {
                    case 'L':
                    case 'l':
                         plnum=nearplanet();
                         sectno=ships[vda->shipno]->sector;
                         if (!strcmp(sectors[sectno].planets[plnum]->owner,vda->alias)) {
                              prf("\33[21;1H\33[K\33[21;1H\33[1;33mInvading your own planet would be insane!");
                         }
                         else if (ships[vda->shipno]->men > 0L) {
                              prf("\33[0;33m\33[8;52HSoldiers to deploy?         \33[8;72H\33[0m");
                              vda->amount=0L;
                              usrptr->substt=ST_DEPLOY;
                         }
                         else {
                              prf("\33[21;1H\33[K\33[21;3HYou have no one to send down to the planet");
                         }
                         outprf(usrnum);
                         break;
                    default:
                         break;
                    case 'R':
                    case 'r':
                         sectno=ships[vda->shipno]->sector;
                         plnum=nearplanet();
                         findinvasion(sectno,plnum);
                         if (vda->invasion != NULL) {
                              sprintf(buf,"\33[1;36m%s \33[0;36mtried to take over \33[1;36m%s \33[0;36min solar system \33[1;36m%d\33[0m",vda->alias,sectors[sectno].planets[plnum]->name,sectno);
                              addnews(sectors[sectno].planets[plnum]->ownerid,buf);
                              if (ships[vda->shipno]->men+vda->invasion->troops <= 25000L) {
                                   ships[vda->shipno]->men+=vda->invasion->troops;
                                   vda->amount2=vda->invasion->troops;
                                   sprintf(buf,"\33[21;1H\33[K\33[21;1H%ld of your men have just retreated!    ",vda->amount2);
                                   prf(buf);
                                   vda->amount2=0L;
                                   invadescreen();
                                   if (ninv == 0) {
                                        delinvasion(vda->invasion);
                                   }
                                   else {
                                        vda->prevstate=ST_INVADE;
                                        usrptr->substt=ST_RECALL;
                                   }
                              }
                              else {
                                   vda->amount2=25000L-ships[vda->shipno]->men;
                                   ships[vda->shipno]->men=25000L;
                                   vda->invasion->troops-=vda->amount2;
                                   sprintf(buf,"\33[21;1H\33[K\33[21;1HOnly %ld of your men could retreat    ",vda->amount2);
                                   prf(buf);
                                   vda->amount2=0L;
                                   invadescreen();
                              }
                         }
                         else {
                              prf("\33[20;1H\33[K\33[20;1H\33[1;31mYou have no invasions to this planet.\33[0m");
                         }
                         outprf(usrnum);
                         break;
                    case 'X':
                    case 'x':
                         usrptr->substt=ST_TOSYSTEM;
                         break;
                    }
                    break;
               case ST_DEPLOY:
                    deploy(key);
                    time(&vda->invaded);
                    break;
               case ST_ODAC:
                    odackeys(key);
                    break;
               case ST_ODACSHIP:
                    odachelp(key,LIST2A,LASER,6);
                    break;
               case ST_ODACPLAN:
                    odachelp(key,LIST3A,PLAN0,4);
                    break;
               case ST_ODACITEM:
                    odachelp(key,LIST4A,ORE1,5);
                    break;
               case ST_ODACRACE:
                    odachelp(key,LIST5A,ROJAM,2);
                    break;
               case ST_ODACPORT:
                    odachelp(key,LIST6A,SP0,4);
                    break;
               case ST_FOODKEY:
                    usrptr->substt=ST_FOOD;
                    break;
               case ST_STORE:
                    storekeys(key);
                    break;
               case ST_STOREQTY:
                    if (getnumber(key,6,29,5)) {
                         if (atol(vda->input)) {
                              if (pricecheck()) {
                                   vda->prevstate=ST_STORE;
                                   usrptr->substt=ST_STOREOK;
                              }
                              else {
                                   vda->prevstate=ST_STORE;
                                   usrptr->substt=ST_STOREMSG;
                              }
                         }
                         else {
                              setmbk(pcmsg);
                              prfmsg(SPCLR);
                              rstmbk();
                              outprf(usrnum);
                              usrptr->substt=ST_STORE;
                         }
                    }
                    break;
               case ST_STOREOK:
                    if (trade(key)) {
                         if (vda->refused != 0) {
                              usrptr->substt=ST_STOREMSG;
                         }
                         else {
                              usrptr->substt=vda->prevstate;
                         }
                         if (vda->prevstate != ST_STORE) {
                              vda->prevstate=ST_STORE;
                         }
                    }
                    break;
               case ST_STOREMSG:
                    if (key != 0) {
                         if (!vda->toldtip) {
                              setmbk(pcmsg);
                              prfmsg(SPCLR);
                              rstmbk();
                              outprf(usrnum);
                              vda->refused=0;
                         }
                         usrptr->substt=vda->prevstate;
                    }
                    break;
               case ST_YARD:
                    yardkeys(key);
                    break;
               case ST_GEARQTY:
                    if (getnumber(key,6,29,5)) {
                         if (atol(vda->input)) {
                              gearprice();
                              usrptr->substt=ST_GEARBUYOK;
                         }
                         else {
                              prf("\33[19;1H\33[K");
                              prf("\33[20;1H\33[K");
                              setmbk(pcmsg);
                              prfmsg(SPCLR);
                              rstmbk();
                              outprf(usrnum);
                              usrptr->substt=ST_YARD;
                         }
                    }
                    break;
               case ST_GEARBUYOK:
                    switch (key) {
                    case 'Y':
                    case 'y':
                         prf("\33[19;1H\33[K");
                         prf("\33[20;1H\33[K");
                         setmbk(pcmsg);
                         prfmsg(SPCLR);
                         rstmbk();
                         if (ships[vda->shipno]->credits >= vda->price) {
                              switch (vda->index) {
                              case 0:
                                   if (ships[vda->shipno]->shields >= 1000000L) {
                                        prf("\33[19;1HYour shields are max'ed out!");
                                   }
                                   else {
                                        ships[vda->shipno]->shields+=50L*vda->qty;
                                        sprintf(buf,"\33[19;1HYou just bought %ld shield power modules",vda->qty);
                                        prf(buf);
                                        ships[vda->shipno]->credits-=vda->price;
                                   }
                                   break;
                              case 1:
                                   ships[vda->shipno]->weapon=1;
                                   prf("\33[19;1HYou just bought a Laser Cannon");
                                   ships[vda->shipno]->credits-=vda->price;
                                   break;
                              case 2:
                                   ships[vda->shipno]->weapon=2;
                                   prf("\33[19;1HYou just bought a Plasma Cannon");
                                   ships[vda->shipno]->credits-=vda->price;
                                   break;
                              case 3:
                                   if (ships[vda->shipno]->power >= 5000) {
                                        prf("\33[19;1HYou cannot hold anymore power modules");
                                   }
                                   else {
                                        ships[vda->shipno]->power=ships[vda->shipno]->power+((int)vda->qty);
                                        sprintf(buf,"\33[19;1HYou just bought %ld weapon power modules",vda->qty);
                                        prf(buf);
                                        ships[vda->shipno]->credits-=vda->price;
                                   }
                                   break;
                              }
                         }
                         else {
                              setmbk(pcmsg);
                              prfmsg(LOWCRED);
                              rstmbk();
                         }
                         break;
                    }
                    outprf(usrnum);
                    usrptr->substt=ST_YARD;
                    break;
               case ST_GEARSELL:
                    if (getnumber(key,6,29,5)) {
                         if (atol(vda->input)) {
                              vda->qty=atol(vda->input);
                              switch (vda->index) {
                              case 0:
                                   if (ships[vda->shipno]->shields/50L < vda->qty) {
                                        setmbk(pcmsg);
                                        prfmsg(CHKAGAIN);
                                        rstmbk();
                                        leave=1;
                                   }
                                   break;
                              case 3:
                                   if ((long)ships[vda->shipno]->power < vda->qty) {
                                        setmbk(pcmsg);
                                        prfmsg(CHKAGAIN);
                                        rstmbk();
                                        leave=1;
                                   }
                                   break;
                              }
                              if (leave != 0) {
                                   usrptr->substt=ST_YARD;
                              }
                              else {
                                   setmbk(pcmsg);
                                   prfmsg(SPCLR);
                                   sprintf(buf,"%ld",vda->price*vda->qty);
                                   prfmsg(SPCOST,buf);
                                   prfmsg(SPYESNO);
                                   rstmbk();
                                   usrptr->substt=ST_GEARSELLOK;
                              }
                         }
                         else {
                              prf("\33[19;1H\33[K");
                              prf("\33[20;1H\33[K");
                              setmbk(pcmsg);
                              prfmsg(SPCLR);
                              rstmbk();
                              usrptr->substt=ST_YARD;
                         }
                         outprf(usrnum);
                    }
                    break;
               case ST_GEARSELLOK:
                    switch (key) {
                    case 'Y':
                    case 'y':
                         prf("\33[19;1H\33[K");
                         prf("\33[20;1H\33[K");
                         setmbk(pcmsg);
                         prfmsg(SPCLR);
                         rstmbk();
                         switch (vda->index) {
                         case 0:
                              ships[vda->shipno]->shields-=50L*vda->qty;
                              sprintf(buf,"\33[19;1HYou just sold %ld shield power modules",vda->qty);
                              prf(buf);
                              ships[vda->shipno]->credits+=vda->price*vda->qty;
                              break;
                         case 1:
                              ships[vda->shipno]->weapon=0;
                              prf("\33[19;1HYou just sold a Laser Cannon");
                              ships[vda->shipno]->credits+=vda->price;
                              break;
                         case 2:
                              ships[vda->shipno]->weapon=0;
                              prf("\33[19;1HYou just sold a Plasma Cannon");
                              ships[vda->shipno]->credits+=vda->price;
                              break;
                         case 3:
                              ships[vda->shipno]->power=ships[vda->shipno]->power-((int)vda->qty);
                              sprintf(buf,"\33[19;1HYou just sold %ld weapon power modules",vda->qty);
                              prf(buf);
                              ships[vda->shipno]->credits+=vda->price*vda->qty;
                         }
                         break;
                    }
                    outprf(usrnum);
                    usrptr->substt=ST_YARD;
                    break;
               case ST_BAR:
                    barkeys(key);
                    break;
               case ST_DRINK:
                    orderdrink(key);
                    break;
               case ST_ARREST:
                    time(&vda->arrive);
                    vda->arrive+=900L;
                    setmbk(pcmsg);
                    pick=random(99)+1;
                    prfmsg(JAIL,15,ships[vda->shipno]->port,pick);
                    outprf(usrnum);
                    rstmbk();
                    usrptr->substt=ST_JAIL;
                    break;
               case ST_JAIL:
               case ST_HOSPITAL:
                    if (key == 'x' || key == 'X') {
                         saveuser();
                         usrptr->substt=ST_TOMENU;
                    }
                    break;
               case ST_BACKWALL:
                    backwall(key);
                    break;
               case ST_BACKROOM:
                    backroomkeys(key);
                    break;
               case ST_SLOTS:
                    kahlzakkeys(key);
                    break;
               case ST_CLOSED:
                    closedkey(key);
                    break;
               case ST_SLOTHELP:
                    helpkey(key);
                    break;
               case ST_LEAVEBAR:
                    leavebar(key);
                    break;
               case ST_BARTALK:
                    bartalk(key);
                    break;
               case ST_SAYNAME:
                    sayname(key);
                    break;
               case ST_BACKDOOR:
                    backdoor(key);
                    break;
               case ST_TRADEYES:
                    tradeyes(key);
                    break;
               case ST_TRADESECT:
                    tradesector(key);
                    break;
               case ST_TRADEPRICE:
                    tradeprice(key);
                    break;
               case ST_TRADEPLAN:
                    tradeplanet(key);
                    break;
               case ST_TRADEDAYS:
                    tradedays(key);
                    break;
               case ST_TRADEITEM:
                    tradeitem(key);
                    break;
               case ST_TRADEMORE:
                    tradeagain(key);
                    break;
               case ST_INFO:
                    infoanswer(key);
                    break;
               case ST_PLANET:
                    planetkeys(key);
                    break;
               case ST_WORKERS:
                    workerkeys(key);
                    break;
               case ST_PLANLIST:
                    planetlistkeys(key);
                    break;
               case ST_SCANINV:
                    break;
               case ST_FINDSUN:
                    if (getnumber(key,2,26,23)) {
                         if (atoi(vda->input) >= 0 && atoi(vda->input) < 100) {
                              movecursor(-1);
                              usrptr->substt=ST_GALAXY;
                         }
                         else {
                              prf("\33[23;1H\33[K\33[23;1HNo such solar system.  Select from 0-99.");
                              outprf(usrnum);
                              usrptr->substt=ST_GALAXY;
                         }
                    }
                    break;
               case ST_PORT:
                    portkeys(key);
                    break;
               case ST_PORTFIGHT:
                    vda->prevstate=ST_PORT;
                    battlekeys(key);
                    break;
               case ST_SYSFIGHT:
                    vda->prevstate=ST_TOSYSTEM;
                    battlekeys(key);
                    break;
               case ST_INVASIONS:
                    break;
               case ST_GALAXYKEY2:
                    usrptr->substt=ST_TOGALAXY;
                    break;
               case ST_REBUILD:
                    if (key == 'y' || key == 'Y') {
                         freeplanets(vda->playerid);
                         clearship(vda->shipno);
                         time(&vda->rebuilt);
                         sprintf(buf,"\33[1;35m%s's\33[0;35m ship was rebuilt.",vda->alias);
                         addnews(-1L,buf);
                         setbtv(plrbtv);
                         if (acqbtv(NULL,vda->userid,0)) {
                              delbtv();
                         }
                         rstbtv();
                         usrptr->substt=ST_TOMENU;
                    }
                    else {
                         prf("\023\33[2J");
                         setmbk(pcmsg);
                         prfmsg(FRAME);
                         rstmbk();
                         portscreen();
                    }
                    break;
               case ST_LEAVE:
                    switch (key) {
                    default:
                         leavegame();
                         break;
                    }
                    break;
               }
          }
          else if (usrptr->substt == ST_PLANET) {
               updatestock();
          }
     } while (--passes != 0 && key != 0);
}
