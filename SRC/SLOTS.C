#include "pc.h"

/* a key in the back room */
void backroomkeys(int key)
{
     struct vda *vda;
     char buf[80];

     vda=vdaptr;
     switch (key) {
     case 'C':
     case 'L':
     case 'S':
     case 'c':
     case 'l':
     case 's':
          setmbk(pcmsg);
          prfmsg(CONSTRCT);
          rstmbk();
          outprf(usrnum);
          usrptr->substt=ST_CLOSED;
          break;
     case 'K':
     case 'k':
          vda->price=1000L;
          vda->qty=0L;
          setmbk(pcmsg);
          prfmsg(KAHLZAK);
          rstmbk();
          sprintf(buf,"\33[12;18H\33[0m          ");
          prf(buf);
          sprintf(buf,"\33[12;18H\33[1;32;40m%ld ",ships[vda->shipno]->credits);
          prf(buf);
          sprintf(buf,"\33[13;18H\33[0m          ");
          prf(buf);
          sprintf(buf,"\33[13;18H\33[1;32;40m%ld ",vda->price);
          prf(buf);
          outprf(usrnum);
          usrptr->substt=ST_SLOTS;
          break;
     case 'X':
     case 'x':
          clearscreen();
          setmbk(pcmsg);
          prfmsg(BACKWAL1);
          rstmbk();
          outprf(usrnum);
          usrptr->substt=ST_BACKWALL;
          break;
     }
}

/* a key at the Kahlzak slot machine */
void kahlzakkeys(int key)
{
     struct vda *vda;
     char buf[100];

     vda=vdaptr;
     switch (key) {
     case 'P':
     case 'p':
          if (ships[vda->shipno]->credits >= vda->price) {
               strcpy(buf,"\33[0m\33[5;14H \33[5;21H \33[5;28H \33[5;35H \33[5;42H \33[5;49H ");
               prf(buf);
               strcpy(buf,"\33[0m\33[7;14H \33[7;21H \33[7;28H \33[7;35H \33[7;42H \33[7;49H ");
               prf(buf);
               strcpy(buf,"\33[0m\33[9;14H \33[9;21H \33[9;28H \33[9;35H \33[9;42H \33[9;49H ");
               prf(buf);
               vda->now=hrtval();
               vda->moved=hrtval();
               ships[vda->shipno]->credits-=vda->price;
               strcpy(vda->input,"                   ");
               vda->index=0;
               vda->line=0;
               vda->count=0;
               vda->amount=0L;
               sprintf(buf,"\33[12;18H\33[0m          ");
               prf(buf);
               sprintf(buf,"\33[12;18H\33[1;32;40m%ld",ships[vda->shipno]->credits);
               prf(buf);
               sprintf(buf,"\33[15;4H\33[0m                                    ");
               prf(buf);
               spinwheels();
               usrptr->substt=ST_SPIN;
          }
          else {
               sprintf(buf,"\33[15;4H\33[0;31;40mYou don't have enough credits!                         ");
               prf(buf);
          }
          outprf(usrnum);
          break;
     case '+':
     case '=':
     case '>':
          if (vda->price < 10000L) {
               vda->price+=1000L;
               sprintf(buf,"\33[13;18H\33[0m          ");
               prf(buf);
               sprintf(buf,"\33[13;18H\33[1;32;40m%ld",vda->price);
               prf(buf);
               outprf(usrnum);
          }
          break;
     case '-':
     case '<':
          if (vda->price > 1000L) {
               vda->price-=1000L;
               sprintf(buf,"\33[13;18H\33[0m          ");
               prf(buf);
               sprintf(buf,"\33[13;18H\33[1;32;40m%ld",vda->price);
               prf(buf);
               outprf(usrnum);
          }
          break;
     case 'H':
     case 'h':
          clearscreen();
          setmbk(pcmsg);
          prfmsg(KAHLHLP);
          rstmbk();
          outprf(usrnum);
          usrptr->substt=ST_SLOTHELP;
          break;
     case 'X':
     case 'x':
          clearscreen();
          setmbk(pcmsg);
          prfmsg(BACKROOM);
          rstmbk();
          outprf(usrnum);
          usrptr->substt=ST_BACKROOM;
          break;
     }
}

/* the next picture of the turning wheels */
void spinwheels()
{
     struct vda *vda;
     int col;
     char symbol;
     char cell[30];
     char color[12];

     vda=vdaptr;
     vda->now=hrtval();
     if (vda->now-vda->moved > 5000L) {
          switch (vda->index) {
          case 0:
               strcpy(color,"\33[1;32;40m");
               break;
          case 1:
               strcpy(color,"\33[1;37;40m");
               break;
          case 2:
               strcpy(color,"\33[1;35;40m");
               break;
          case 3:
               strcpy(color,"\33[0;36;40m");
               break;
          }
          vda->moved=hrtval();
          symbol=random(25)+224;
          vda->input[vda->line]=symbol;
          if (vda->line < 6) {
               col=vda->line*7+14;
               sprintf(cell,"\33[5;%dH%s%c",col,color,symbol);
          }
          else if (vda->line >= 6 && vda->line < 12) {
               col=vda->line*7-28;
               sprintf(cell,"\33[7;%dH%s%c",col,color,symbol);
          }
          else if (vda->line >= 12 && vda->line < 18) {
               col=vda->line*7-70;
               sprintf(cell,"\33[9;%dH%s%c",col,color,symbol);
          }
          prf(cell);
          outprf(usrnum);
          if (vda->index == 3) {
               vda->line++;
               vda->index=0;
          }
          vda->index++;
          if (vda->line >= 18) {
               usrptr->substt=ST_CHECKWIN;
               vda->line=0;
          }
     }
}

/* the wheels stand still: what did the player win? */
void checkwheels()
{
     int wheel;
     int col;
     char symbol;
     struct vda *vda;
     char buf[100];

     vda=vdaptr;
     wheel=vda->line;
     symbol=vda->input[wheel];
     if (vda->input[wheel] == vda->input[wheel+6] && vda->input[wheel] == vda->input[wheel+12]) {
          col=vda->line*7+14;
          sprintf(buf,"\33[5;%dH\33[1;5;31;40m%c",col,symbol);
          prf(buf);
          sprintf(buf,"\33[7;%dH\33[1;5;31;40m%c",col,symbol);
          prf(buf);
          sprintf(buf,"\33[9;%dH\33[1;5;31;40m%c",col,symbol);
          prf(buf);
          outprf(usrnum);
          vda->amount++;
     }
     else if (vda->input[wheel] == vda->input[wheel+6]) {
          col=vda->line*7+14;
          sprintf(buf,"\33[5;%dH\33[1;5;33;40m%c",col,symbol);
          prf(buf);
          sprintf(buf,"\33[7;%dH\33[1;5;33;40m%c",col,symbol);
          prf(buf);
          outprf(usrnum);
          vda->count++;
     }
     else if (vda->input[wheel+6] == vda->input[wheel+12]) {
          symbol=vda->input[wheel+6];
          col=vda->line*7+14;
          sprintf(buf,"\33[7;%dH\33[1;5;33;40m%c",col,symbol);
          prf(buf);
          sprintf(buf,"\33[9;%dH\33[1;5;33;40m%c",col,symbol);
          prf(buf);
          outprf(usrnum);
          vda->count++;
     }
     else if (vda->input[wheel] == vda->input[wheel+12]) {
          col=vda->line*7+14;
          sprintf(buf,"\33[5;%dH\33[1;5;33;40m%c",col,symbol);
          prf(buf);
          sprintf(buf,"\33[9;%dH\33[1;5;33;40m%c",col,symbol);
          prf(buf);
          outprf(usrnum);
          vda->count++;
     }
     vda->line++;
     if (vda->line >= 6) {
          usrptr->substt=ST_SLOTS;
          if ((long)vda->count+vda->amount == 0L) {
               sprintf(buf,"\33[15;4H\33[1;33;40mSorry, you lose!                                      ");
               prf(buf);
          }
          else {
               vda->qty=vda->price*(long)((vda->count-1)*3)+10L*(vda->amount*vda->price)+vda->price;
               if (ships[vda->shipno]->credits+vda->qty < 1000000000L) {
                    ships[vda->shipno]->credits+=vda->qty;
                    sprintf(buf,"\33[12;18H\33[0m          ");
                    prf(buf);
                    sprintf(buf,"\33[12;18H\33[1;32;40m%ld",ships[vda->shipno]->credits);
                    prf(buf);
                    sprintf(buf,"\33[15;4H\33[0m                                    ");
                    prf(buf);
                    sprintf(buf,"\33[15;4H\33[0;36;40mYou won \33[1;36m%ld \33[0;36mcredits!",vda->qty);
                    prf(buf);
                    vda->qty=0L;
               }
          }
          outprf(usrnum);
     }
}

/* any key: back from a game that is not there yet */
void closedkey(int key)
{
     setmbk(pcmsg);
     prfmsg(BACKROOM);
     rstmbk();
     outprf(usrnum);
     usrptr->substt=ST_BACKROOM;
}

/* any key: back from the slot machine's help */
void helpkey(int key)
{
     struct vda *vda;
     char buf[100];

     vda=vdaptr;
     if (key != 0) {
          setmbk(pcmsg);
          prfmsg(KAHLZAK);
          rstmbk();
          sprintf(buf,"\33[12;18H\33[0m          ");
          prf(buf);
          sprintf(buf,"\33[12;18H\33[1;32;40m%ld ",ships[vda->shipno]->credits);
          prf(buf);
          sprintf(buf,"\33[13;18H\33[0m          ");
          prf(buf);
          sprintf(buf,"\33[13;18H\33[1;32;40m%ld ",vda->price);
          prf(buf);
          outprf(usrnum);
          usrptr->substt=ST_SLOTS;
     }
}
