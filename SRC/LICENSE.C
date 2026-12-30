#include "pc.h"

extern long crctbl[256];           /* CRC-32 table (generated at build time)  */

                                   /* add one byte to a CRC-32                */
#define ADDCRC(b,crc) (crctbl[(unsigned char)((char)crc ^ b)] ^ ((crc >> 8) & 0x00FFFFFFL))

#define DIGIT(c)  ((c) >= 'A' ? (c)-55 : (c)-48)
#define MIXED(c)  ((c) >= 'Q' ? (c)-81 : (c)-55)

char licensed(int product,char *name,long *serial,long *nodes)
{
     int i;
     char *code;
     char valid;
     unsigned long crc;
     char c;

     valid=0;
     code=getmsg(product);
     if (serial != NULL) {
          *serial=-1L;
     }
     if (nodes != NULL) {
          *nodes=1L;
     }
     if (code != NULL) {
          if (strlen(code) == 20) {
               for (i=0;i < 20;i++) {
                    code[i]=toupper(code[i]);
               }
               for (i=0,crc=0L;i < strlen(bturno);i++) {
                    c=toupper(bturno[i]);
                    crc=ADDCRC(c,crc);
               }
               for (i=0;i < strlen(name);i++) {
                    crc=ADDCRC(name[i],crc);
               }
               crc=ADDCRC(code[19],crc);
               crc=ADDCRC(code[11],crc);
               crc=ADDCRC(code[0],crc);
               crc=ADDCRC(code[5],crc);
               crc=ADDCRC(code[9],crc);
               crc=ADDCRC(code[3],crc);
               crc=ADDCRC(code[17],crc);
               crc=ADDCRC(code[14],crc);
               if (((long)DIGIT(code[18])<<28|(long)DIGIT(code[8])<<24
                    |(long)MIXED(code[6])<<20|(long)DIGIT(code[10])<<16
                    |(long)DIGIT(code[12])<<12|(long)MIXED(code[1])<<8
                    |(long)DIGIT(code[15])<<4|DIGIT(code[4])) == crc) {
                    valid=1;
                    if (serial != NULL) {
                         *serial=(long)DIGIT(code[17])<<20|(long)DIGIT(code[9])<<16
                              |(long)DIGIT(code[3])<<12|(long)MIXED(code[19])<<8
                              |(long)DIGIT(code[5])<<4|DIGIT(code[14]);
                    }
                    if (nodes != NULL) {
                         *nodes=(long)DIGIT(code[11])<<4|DIGIT(code[0]);
                    }
               }
          }
     }
     return(valid);
}
