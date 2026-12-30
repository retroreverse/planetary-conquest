#include "pc.h"
#include <ctype.h>

/* put thousands separators in a number */
void addcommas(char *number,int size)
{
     int digits;
     int decimals;
     char *p;
     char *q;
     char sign;
     char buf[256];

     digits=0;
     decimals=0;
     for (p=number;isspace(*p);p++) {
     }
     if (*p == '+' || *p == '-') {
          sign=*p;
          p++;
     }
     else {
          sign=0;
     }
     strcpy(buf,p);
     while (isdigit(*p)) {
          p++;
          digits++;
     }
     if (*p == '.') {
          decimals++;
          p++;
          while (isdigit(*p)) {
               p++;
               decimals++;
          }
     }
     if ((sign ? 1 : 0)+decimals+digits+(digits ? (digits-1)/3 : 0) < size) {
          p=number;
          if (sign) {
               *p=sign;
               p++;
               sign=0;
          }
          for (q=buf;isdigit(*q);digits--) {
               if (sign && digits%3 == 0) {
                    *p=',';
                    p++;
               }
               *p=*q;
               q++;
               p++;
               sign=1;
          }
          if (decimals) {
               *p='.';
               p++;
               q++;
               while (isdigit(*q)) {
                    *p=*q;
                    q++;
                    p++;
               }
          }
          *p=0;
     }
}
