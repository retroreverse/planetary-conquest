#include "pc.h"

/* start an empty command line */
void initcmd(struct cmdline *cmd,void (*echo)())
{
     cmd->echo=echo;
     cmd->text[0]=0;
     cmd->len=0;
     ainscb=&cmd->ain;
     ainbeg();
}

/* the next key; keys typed on the command line are kept from the game */
int readkey(struct cmdline *cmd)
{
     char c;
     int key;
     int i;
     int rc;

     key=0;
     ainscb=&cmd->ain;
     while (key == 0 && btuibw(usrnum) > 0) {
          while (key == 0 && btuica(usrnum,&c,1) == 1) {
               key=ainchr(c);
          }
          if (cmd->len != 0) {
               if (key == '\b' || key == CRSRLF) {
                    (*cmd->echo)(1);
                    cmd->text[--cmd->len]=0;
                    prf("\b");
                    outprf(usrnum);
                    clrprf();
                    (*cmd->echo)(2);
                    if (cmd->len == 0) {
                         (*cmd->echo)(3);
                    }
               }
               else if (key == '\r' || key == '\n') {
                    (*cmd->echo)(1);
                    prf("\n");
                    strcpy(input,cmd->text);
                    parsin();
                    for (i=0;i < nglobs;i++) {
                         rc=(*globs[i])();
                         if (rc != 0) {
                              if (rc == -2) {
                                   outprf(usrnum);
                              }
                              break;
                         }
                    }
                    if (nglobs == i) {
                         prf("\a");
                         outprf(usrnum);
                    }
                    (*cmd->echo)(2);
                    clrprf();
                    cmd->len=0;
                    cmd->text[0]=0;
                    (*cmd->echo)(4);
               }
               else if (cmd->len < 61 && key >= ' ' && key < 127) {
                    (*cmd->echo)(1);
                    cmd->text[cmd->len++]=key;
                    cmd->text[cmd->len]=0;
                    prf("%c",key);
                    outprf(usrnum);
                    clrprf();
                    (*cmd->echo)(2);
               }
               else {
                    prf("\a");
                    outprf(usrnum);
                    clrprf();
               }
               key=0;
          }
          else if (key == '/' && (usrptr->flags&NOGLOB) == 0L) {
               (*cmd->echo)(0);
               (*cmd->echo)(1);
               cmd->text[cmd->len++]=key;
               cmd->text[cmd->len]=0;
               prf("%c",key);
               outprf(usrnum);
               clrprf();
               (*cmd->echo)(2);
               key=0;
          }
     }
     return(key);
}
