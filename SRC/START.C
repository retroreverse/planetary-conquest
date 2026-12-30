#include "pc.h"

/* a user comes into the module */
int start(void)
{
     char ok;
     long serial;
     struct vda *vda;
     int rc;

     rc=1;
     setmbk(pcmsg);
     vda=vdaptr;
     switch (usrptr->substt) {
     case ST_LOGON:
          if (users < maxusers) {
               memset(vda,0,sizeof(struct vda));
               if (usaptr->ansifl&ANSON) {
                    users++;
                    usrptr->crdrat=crdrate;
                    btutrg(usrnum,200);
                    clearscreen();
                    initcmd(&vda->cmd,inputline);
                    prfmsg(INTRO,pcvers);
                    ok=licensed(1,pcprod,&serial,&maxusers);
                    showlicense(serial,REGSNUM,ok);
                    prf("\33[3;34H\33[0;33mVersion \33[1;33m%s",pcvers);
                    vda->atkpage=1;
                    usrptr->substt=ST_INTRO;
                    btuinj(usrnum,CYCLE);
               }
               else {
                    prfmsg(NOANSI);
                    rc=0;
               }
          }
          else {
               prfmsg(NONODES);
               rc=0;
          }
          break;
     case ST_LEFT:
          users--;
          if (users < 0L) {
               users=0L;
          }
          rc=0;
          break;
     }
     outprf(usrnum);
     rstmbk();
     return(rc);
}
