#include "pc.h"

/* draw the screen to choose a race */
void askrace()
{
     clearscreen();
     setmbk(pcmsg);
     prfmsg(PICKRACE);
     rstmbk();
     showrace(0);
}

/* show a race */
void showrace(int race)
{
     int i;
     char *names[10]={"Garkatoid","Humanoid","Hemaroid","Thungpah","Plimsie","Mechanoid","Phiblian","Fragtalac","Ocoloid","Zaxmolian"};
     char buf[80];
     char color[16];

     clearscreen();
     setmbk(pcmsg);
     prfmsg(RACE1+race);
     rstmbk();
     sprintf(buf,"\33[6;10H\33[0;37m%-9s",names[race]);
     prf(buf);
     for (i=0;i < 10;i++) {
          if (race == i) {
               strcpy(color,"\33[0;30;47m");
          }
          else {
               strcpy(color,"\33[0;37;40m");
          }
          sprintf(buf,"\33[%d;58H%s%-9s\33[0m",i+8,color,names[i]);
          prf(buf);
     }
}

/* type an alias, and check that it is free */
void aliaskeys(int key)
{
     struct vda *vda;

     vda=vdaptr;
     if (key == '\r') {
          vda->alias[vda->index++]=0;
          trim(vda->alias);
          usrptr->substt=vda->prevstate;
          if (strlen(vda->alias) < 2 || aliasused(vda->alias)) {
               prf("\33[21;1H\33[K\33[21;2HThat alias is already in use, pick again ");
               setmbk(pcmsg);
               prfmsg(PIKALIAS);
               rstmbk();
               vda->index=0;
               vda->prevstate=ST_FINDHOME;
               usrptr->substt=ST_ALIAS;
          }
          else {
               prf("\33[21;1H\33[K\33[21;2HAre you sure this is the name you want (Y/N) ?");
          }
     }
     else if (vda->index < 19 || key == '\b') {
          if (key == '\b') {
               if (vda->index > 0) {
                    vda->index--;
                    prf("\33[1D \33[1D");
               }
          }
          else if (key == ' ' || (key >= 'A' && key <= 'z')) {
               vda->alias[vda->index++]=(char)key;
               prf("\33[11;%dH\33[1;33m%c",vda->index+28,key);
          }
     }
}

/* cut spaces off a text */
void trim(char *s)
{
     int from;
     int to;
     char buf[22];

     from=0;
     to=0;
     do {
     } while (s[from++] == ' ');
     from--;
     while (s[from] != 0) {
          buf[to]=s[from];
          from++;
          to++;
     }
     do {
          to--;
     } while (buf[to] == ' ');
     to++;
     buf[to]=0;
     strcpy(s,buf);
}

/* is the alias taken? */
char aliasused(char *alias)
{
     char used;
     struct player rec;
     char more;

     used=0;
     setbtv(plrbtv);
     if (slobtv(&rec)) {
          do {
               if (!strcmp(rec.alias,alias)) {
                    used=1;
                    more=0;
               }
               else {
                    more=snxbtv(&rec);
               }
          } while (more);
     }
     rstbtv();
     return(used);
}
