#include "pc.h"

/* a user's account is deleted: delete the player too */
void delaccount(char *userid)
{
     char deleted;
     long playerid;
     char buf[80];
     struct player rec;
     int shipno;

     deleted=0;
     setbtv(plrbtv);
     if (acqbtv(NULL,usaptr->userid,0)) {
          sprintf(buf,"[%s][%ld][%ld]",rec.userid,rec.joined,rec.playerid);
          shocst("PC: DEBUGGING",buf);
          shipno=rec.shipno;
          playerid=rec.playerid;
          delbtv();
          deleted=1;
     }
     rstbtv();
     sprintf(buf,"(%d) shipId: %d  userId: %ld",deleted,shipno,playerid);
     shocst("PC: USER PURGED, DELETING SHIP",buf);
     if (deleted != 0) {
          setbtv(shpbtv);
          if (acqbtv(NULL,&ships[shipno]->shipno,1)) {
               clearship(shipno);
               freeplanets(playerid);
               updbtv(ships[shipno]);
          }
          rstbtv();
     }
}
