#include "pc.h"

/* the advertisement a user sees at logon */
int logon(void)
{
     if (advertise) {
          setmbk(pcmsg);
          prfmsg(ANNOUNCE);
          outprf(usrnum);
          rstmbk();
     }
     return(0);
}
