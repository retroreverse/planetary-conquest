#include "pc.h"

/* draw, prepare or clear the command line under the split screen */
void inputline(int what)
{
     struct vda *vda;

     vda=vdaptr;
     switch (what) {
     case 0:
          setmbk(pcmsg);
          prf(opensplit,usaptr->scnfse,usaptr->scnfse);
          prfmsg(GLOBAL);
          prf(closesplit,usaptr->scnfse);
          rstmbk();
          pausescreen(usaptr->scnfse-20);
          vda->splitscn=0;
          break;
     case 1:
          prf("\33[20;%dr\33[%d;%dH\33[0;1m",usaptr->scnfse,usaptr->scnfse,vda->cmd.len+17);
          break;
     case 2:
          prf(closesplit,usaptr->scnfse);
          break;
     case 3:
          setmbk(pcmsg);
          prf("\33[20;%dr\33[%d;%dH\33[0;1m",usaptr->scnfse,usaptr->scnfse,vda->cmd.len+17);
          prfmsg(EGLOBAL);
          prf(closesplit,usaptr->scnfse);
          rstmbk();
     case 4:
          vda->splitscn=1;
          break;
     }
     outprf(usrnum);
     clrprf();
}
