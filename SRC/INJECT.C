#include "pc.h"

char savesplit[]="\33[s\33[20;%dr\023\33[%d;1H";
char opensplit[]="\33[20;%dr\023\33[%d;1H";
char endsplit[]="\33[1;%dr\33[u";
char closesplit[]="\33[1;%dr";

/* a message comes in while playing: show it in the split screen */
int msginjected(void)
{
     char cut;
     struct vda *vda;
     char buf[1024];
     char tail[20];
     int lines;
     int left;
     int rc;

     vda=vdaoff(othusn);
     if (vda->splitscn) {
          lines=uacoff(othusn)->scnfse;
          sprintf(buf,savesplit,lines,lines);
          left=1023-strlen(buf);
          sprintf(tail,endsplit,lines);
          left=left-strlen(tail);
          if (strlen(prfbuf) > left) {
               cut=prfbuf[left];
               prfbuf[left]=0;
          }
          else {
               cut=0;
          }
          strcat(buf,prfbuf);
          strcat(buf,tail);
          if (cut != 0) {
               prfbuf[left]=cut;
          }
          btuxmt(othusn,buf);
          rc=1;
     }
     else {
          rc=0;
     }
     return(rc);
}
