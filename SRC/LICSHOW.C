#include "pc.h"

/* show who the software is licensed to */
void showlicense(long serial,int firstmsg,char licensed)
{
     int length;
     char *num;
     int colen;
     int bblen;
     int skipthe;

     if (licensed) {
          num=commastr(serial);
          prfmsg(firstmsg,(65-strlen(num))/2,num);
          colen=strlen(company);
          bblen=strlen(bbsttl);
          if (toupper(bbsttl[0]) == 'T' && toupper(bbsttl[1]) == 'H' && toupper(bbsttl[2]) == 'E' && toupper(bbsttl[3]) == ' ') {
               bblen-=4;
               skipthe=1;
          }
          else {
               skipthe=0;
          }
          if ((length=colen+bblen) < 57) {
               prfmsg(firstmsg+(skipthe ? 1 : 2),(57-length)/2,company,bbsttl);
          }
          else {
               colen+=14;
               bblen+=8;
               prfmsg(firstmsg+(skipthe ? 3 : 4),(80-colen)/2,company,(80-bblen)/2,bbsttl);
          }
     }
     else {
          prfmsg(firstmsg+5);
     }
     prfmsg(firstmsg+6);
}
