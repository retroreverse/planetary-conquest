#include "pc.h"

/* a player's connection is gone */
void hangup()
{
     struct vda *vda;
     char buf[80];

     if (usrptr->state == pcstate) {
          vda=vdaptr;
          sprintf(buf,"User-ID: %s",vda->userid);
          shocst("PC: USER DROPPED CARRIER",buf);
          if (vda->loggedon != 0) {
               setbtv(plrbtv);
               if (acqbtv(NULL,vda->userid,0)) {
                    updbtv(vda);
               }
               rstbtv();
               setbtv(shpbtv);
               if (acqbtv(NULL,&vda->shipno,1)) {
                    updbtv(ships[vda->shipno]);
               }
               rstbtv();
          }
          users--;
          if (users < 0L) {
               users=0L;
          }
     }
}
