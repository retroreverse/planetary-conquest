#include "pc.h"

/* the BBS goes down: save everything */
void shutdown()
{
     if (!demomode) {
          saveinvasions();
          savegalaxy();
          saveports();
          if (pcmsg != NULL) {
               clsmsg(pcmsg);
          }
          if (plrbtv != NULL) {
               clsbtv(plrbtv);
          }
          if (shpbtv != NULL) {
               clsbtv(shpbtv);
          }
          if (newsbtv != NULL) {
               clsbtv(newsbtv);
          }
     }
}
