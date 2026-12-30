#include "pc.h"

/* a number with thousands separators */
char *commastr(long number)
{
     static char buf[16];

     sprintf(buf,"%ld",number);
     addcommas(buf,16);
     return(buf);
}
