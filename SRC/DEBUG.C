#include "pc.h"
#include <stdarg.h>
#ifdef GCWINNT
static long dbgrate=16L;

void dbgprintf(char *format,...) { (void)format; }
void initdebug(char *title,void (*usrrou)()) { (void)title; (void)usrrou; }
long getrate(void) { return(dbgrate); }
void setrate(long rate) { if (rate > 0L) dbgrate=rate; }
void dbgcycle(void) {}
void dbgstart(void) {}
unsigned int dbgkey(unsigned int key) { return(key); }
void dbgfinish(void) {}
void dbgshowrate(void) {}
void dbgtext(void) {}
void dbgupdate(void) {}
void copywindow(char *from,int fromx,int fromy,int width,int height,char *to,int tox,int toy)
{
     (void)from; (void)fromx; (void)fromy; (void)width;
     (void)height; (void)to; (void)tox; (void)toy;
}
#else
#include <phapi.h>

struct statsc dbgscreen={
     "Debug",
     "W&WDEBUG.BIN",
     dbgstart,
     dbgkey,
     dbgupdate,
     dbgcycle,
     dbgfinish
};
void (*dbguser)()=NULL;
long dbgrate=16L;
long dbgcycles=0L;
char dbgchanged=0;
char dbgimage[4000]={0};
char dbgactive=0;
char dbgtitle[]="Debug";
char dbgfile[]="W&WDEBUG.BIN";

/* print a line in the debug window of the console screen */
void dbgprintf(char *format,...)
{
     va_list args;
     int x;
     int y;
     char buf[512];

     va_start(args,format);
     vsprintf(buf,format,args);
     x=curcurx();
     y=curcury();
     setwin(dbgimage,16,3,70,18,1);
     sstatr(31);
     printfat(16,18,"%d: ",channel[usrnum]);
     sstatr(23);
     printf("%s",buf);
     if (buf[0] != 0 && buf[strlen(buf)-1] != '\n') {
          printf("\n");
     }
     rstwin();
     locate(x,y);
     dbgchanged=1;
}

/* put the debug screen in the system's list of statistics screens */
void initdebug(char *title,void (*usrrou)())
{
     if (!dbgactive) {
          if (title != NULL) {
               dbgscreen.name=alcmem(strlen(title)+1);
               strcpy(dbgscreen.name,title);
          }
          else {
               dbgscreen.name=dbgtitle;
          }
          dbgscreen.filnam=dbgfile;
          dbgscreen.inirou=dbgstart;
          dbgscreen.keyhit=dbgkey;
          dbgscreen.occrou=dbgupdate;
          dbgscreen.cycrou=dbgcycle;
          dbgscreen.finrou=dbgfinish;
          dbguser=usrrou;
          dbgrate=16L;
          dbgcycles=0L;
          dbgchanged=0;
          scblank(dbgimage,23);
          register_stascn(&dbgscreen);
          dbgactive=1;
     }
}

/* how many cycles go by between updates */
long getrate()
{
     return(dbgrate);
}

/* set how many cycles go by between updates */
void setrate(long rate)
{
     if (rate > 0L) {
          dbgrate=rate;
     }
}

/* debug screen: called all the time; shows free memory */
void dbgcycle()
{
     int x;
     int y;
     long avail;

     if (dbgcycles%dbgrate == 0L) {
          x=curcurx();
          y=curcury();
          actvscn(stahdl);
          sstatr(dbgcycles/dbgrate%2L ? 28 : 20);
          printfat(22,1,"\3");
          sstatr(26);
          avail=0L;
          DosMemAvail((PULONG)&avail);
          printfat(41,1,"%-10s",commastr(avail));
          avail=0L;
          DosRealAvail((PULONG)&avail);
          printfat(61,1,"%-9s",commastr(avail));
          if (dbguser != NULL) {
               (*dbguser)(3,NULL);
          }
          locate(x,y);
     }
     dbgcycles++;
     if (dbgchanged) {
          dbgtext();
     }
}

/* debug screen: it is brought up */
void dbgstart()
{
     int x;
     int y;

     x=curcurx();
     y=curcury();
     dbgcycles=0L;
     dbgcycle();
     dbgupdate();
     dbgshowrate();
     dbgtext();
     if (dbguser != NULL) {
          (*dbguser)(0,NULL);
     }
     locate(x,y);
}

/* debug screen: + and - change the update rate */
unsigned int dbgkey(unsigned int key)
{
     int x;
     int y;

     x=curcurx();
     y=curcury();
     actvscn(stahdl);
     switch (key) {
     case '+':
          dbgrate++;
          if (dbgrate < 1L) {
               dbgrate=1L;
          }
          dbgshowrate();
          key=0;
          break;
     case '-':
          dbgrate--;
          if (dbgrate < 1L) {
               dbgrate=1L;
          }
          dbgshowrate();
          key=0;
          break;
     default:
          if (dbguser != NULL) {
               (*dbguser)(1,&key);
          }
          break;
     }
     locate(x,y);
     return(key);
}

/* debug screen: it is left */
void dbgfinish()
{
     if (dbguser != NULL) {
          (*dbguser)(4,NULL);
     }
}

/* debug screen: show the update rate */
void dbgshowrate()
{
     char buf[16];

     sstatr(20);
     sprintf(buf,"(%s)",commastr(dbgrate));
     printfat(24,1,"%-6s",buf);
}

/* debug screen: show the text window */
void dbgtext()
{
     copywindow(dbgimage,16,3,54,15,actvscn(stahdl),16,3);
     dbgchanged=0;
}

/* debug screen: update what the user routine shows */
void dbgupdate()
{
     int x;
     int y;

     if (dbguser != NULL) {
          x=curcurx();
          y=curcury();
          actvscn(stahdl);
          (*dbguser)(2,NULL);
          locate(x,y);
     }
}

/* copy a part of one text screen image to another */
void copywindow(char *from,int fromx,int fromy,int width,int height,char *to,int tox,int toy)
{
     int i;

     for (i=0;i < height;i++) {
          movmem(from+(fromy+i)*160+fromx*2,to+(toy+i)*160+tox*2,width*2);
     }
}
#endif
