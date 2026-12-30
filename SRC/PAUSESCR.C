#include "pc.h"

/* "Press any key to continue" after this many lines */
void pausescreen(int lines)
{
     if (lines == 0) {
          lines=usaptr->scnfse-1;
     }
     btucpc(usrnum,19);
     btupbc(usrnum,20);
     btuxnf(usrnum,0,-19,lines,"Press any key to continue");
}
