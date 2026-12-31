#include "gcomm.h"
#include "majorbbs.h"
#include "ain.h"
#ifndef GCWINNT
#include "statscns.h"
#include "bbsutils.h"
#endif
#include <fcntl.h>
#include <sys/stat.h>
#include "w&wpc.h"

#ifdef GCWINNT
#define PCINT short
#define copyfile pc_copyfile
#define gettext pc_gettext
#define color pc_color
#else
#define PCINT int
#endif

#ifdef WG
#define MAXPLAYERS 100
#else
#define MAXPLAYERS 500
#undef  free
#endif
#define vdaptr ((struct vda *)vdaptr)
#define vdaoff(n) ((struct vda *)vdaoff(n))

#define CTRLP   16             /* Ctrl-P: toggle the attack page */
#define SHIPCHR 246            /* what a map cell shows: a ship, */
#define SUNCHR  42             /* the sun, */
#define PLANCHR 111            /* or a planet */

/* usrptr->substt: the screen a player is on */
#define ST_LOGON       0
#define ST_INTRO       2
#define ST_MENU        4
#define ST_FINDHOME    6
#define ST_ASKRACE     7
#define ST_ALIASOK     8
#define ST_STORY       9
#define ST_PICKRACE    10
#define ST_RACEOK      11
#define ST_ALIAS       12
#define ST_TOSYSTEM    14
#define ST_TOGALAXY    15
#define ST_SYSTEM      16
#define ST_WORKERS     17
#define ST_GALAXY      18
#define ST_PLANNAME    19
#define ST_ODAC        20
#define ST_ODACSHIP    21
#define ST_ODACPLAN    22
#define ST_ODACITEM    23
#define ST_ODACRACE    24
#define ST_ODACPORT    25
#define ST_RECALL      26
#define ST_FINDSUN     27
#define ST_FOOD        29
#define ST_FOODKEY     30
#define ST_PLANET      31
#define ST_STOREMSG    32
#define ST_STORE       33
#define ST_STOREQTY    34
#define ST_STOREOK     35
#define ST_YARD        36
#define ST_PLANLIST    37
#define ST_SYSKEY      38
#define ST_SCANINV     39
#define ST_TRANSFER    40
#define ST_TRANSQTY    41
#define ST_NEWSMENU    42
#define ST_NEWS        43
#define ST_INVADE      44
#define ST_COUNTINV    45
#define ST_DEPLOY      46
#define ST_BATTLE      47
#define ST_TOBATTLE    48
#define ST_SYSFIGHT    49
#define ST_GEARQTY     51
#define ST_GEARSELL    52
#define ST_GEARBUYOK   53
#define ST_GEARSELLOK  54
#define ST_SYSOP       55
#define ST_EDITSHIP    56
#define ST_EDITVALUE   57
#define ST_EDITPORT    58
#define ST_GALAXYKEY   59
#define ST_REBUILD     60
#define ST_TOMENU      61
#define ST_SCOREMENU   62
#define ST_SCOREKEY    63
#define ST_BAR         64
#define ST_DRINK       65
#define ST_SAYNAME     66
#define ST_LEAVEBAR    67
#define ST_BARTALK     68
#define ST_BACKWALL    69
#define ST_BACKDOOR    70
#define ST_TRADEYES    71
#define ST_BEATUP      72
#define ST_TRADESECT   73
#define ST_TRADEPRICE  74
#define ST_TRADEPLAN   75
#define ST_TRADEDAYS    76
#define ST_TRADEITEM   77
#define ST_TRADEMORE   78
#define ST_INFO        79
#define ST_JAIL        80
#define ST_HOSPITAL    81
#define ST_ARREST      82
#define ST_PORT        83
#define ST_PORTFIGHT   84
#define ST_INVASIONS   85
#define ST_GALAXYKEY2  86
#define ST_SCANPLAYERS 87
#define ST_SCANSHIPS   88
#define ST_ANYKEY      89
#define ST_STORY2      90
#define ST_STORY3      91
#define ST_HELP2       92
#define ST_HELP3       93
#define ST_LEAVE       94
#define ST_LEFT        95
#define ST_BACKROOM    96
#define ST_SLOTS       97
#define ST_SPIN        98
#define ST_CHECKWIN    99
#define ST_CLOSED      100
#define ST_SLOTHELP    101

/* The five goods are always in this order: Plasmanite, Stargorian ore, Farble fruit, Celarian cabbage,
   Hydrodylimic gas.  A list of eight goes on with workers, cargo holds and fuel. */
#ifdef GCWINNT
#pragma option -a1
#endif
struct planet {
     char name[17];
     PCINT x;
     PCINT y;
     PCINT kind;
     PCINT shipno;
     long ownerid;
     char owner[20];
     char userid[30];
     char yield[5];
     long workers[5];
     long stock[5];
     long food[5];
     long morale;
     long men;
     long soldiers;
     PCINT sat;
     PCINT damage;
     PCINT growday;
     long defense;
     long attacks;
     long taken;
};

struct sector {
     PCINT id;
     PCINT sun;
     PCINT x;
     PCINT y;
     PCINT nplanets;
     struct planet *planets[9];
};

struct invasion {
     struct invasion *next;
     struct invasion *prev;
     char userid[30];
     char alias[20];
     long troops;
     long playerid;
     char spare[8];
     PCINT shipno;
     PCINT sector;
     PCINT planet;
     char over;
};

struct starport {
     long qty[8];
     long max[6];
     PCINT price[6];
     long holdprice;
     PCINT fuelprice;
     PCINT spare[3];
     long gear[6];
     PCINT visits;
     PCINT sales;
     PCINT buys;
};

struct hold {
     PCINT type;
     PCINT qty;
};

struct ship {
     PCINT recno;
     PCINT shipno;
     PCINT active;
     long reserved;
     long lastmove;
     PCINT planets[900];
     char alias[20];
     char userid[30];
     long playerid;
     PCINT port;
     PCINT daysheld;
     PCINT target;
     PCINT galx;
     PCINT galy;
     PCINT oldx;
     PCINT oldy;
     PCINT destx;
     PCINT desty;
     PCINT setx;
     PCINT sety;
     PCINT x;
     PCINT y;
     PCINT lastx;
     PCINT lasty;
     PCINT sector;
     PCINT lastsect;
     char visible;
     char docked;
     char moved;
     char redraw;
     char newplan;
     PCINT fuel;
     long men;
     long credits;
     long shields;
     PCINT weapon;
     PCINT power;
     PCINT deaths;
     char defended;
     char destroyed;
     long deathtime;
     struct hold holds[18];
};

struct score {
     char alias[20];
     char userid[30];
     long points;
     int nplanets;
};

struct trade {
     PCINT sector;
     PCINT planet;
     char name[17];
     long cost;
     long profit;
     PCINT item;
     PCINT days;
     PCINT shipno;
     PCINT port;
};

struct cmdline {
     void (*echo)();
     int len;
     char text[62];
     struct ainscb ain;
};

struct player {
     char userid[30];
     long joined;
     long playerid;
     PCINT shipno;
     char alias[20];
     PCINT race;
     char spare;
     char rank;
     PCINT games;
     PCINT won;
     PCINT lost;
     PCINT taken;
     PCINT given;
     long total;
     long fueltime;
     long owed[4];
     long fueled;
     long rebuilt;
     long lastlogin;
     long nofuel;
     long arrive;
     struct invasion *invasion;
};

struct vda {
     char userid[30];
     long joined;
     long playerid;
     PCINT shipno;
     char alias[20];
     PCINT race;
     char spare;
     char rank;
     PCINT games;
     PCINT won;
     PCINT lost;
     PCINT taken;
     PCINT given;
     long total;
     long fueltime;
     long owed[4];
     long fueled;
     long rebuilt;
     long lastlogin;
     long nofuel;
     long arrive;
     struct invasion *invasion;
     struct trade trade;
     long selected;
     long newspos;
     struct invasion *scaninv;
     struct score score[MAXPLAYERS];
     long amount;
     long amount2;
     long newsfor;
     int index;
     int count;
     int listpos;
     int line;
     int page;
     int planet;
     int sector;
     int prevstate;
     int curx;
     int cury;
     long shown[5];
     long cargo[5];
     long landing;
     int screen[48][16];
     int galaxy[48][16];
     long price;
     long qty;
     int eyes;
     int mouth;
     char input[21];
     char password[11];
     char informer[11];
     char trader[11];
     char stranger[11];
     char blort[11];
     long now;
     long moved;
     long stared;
     long blinked;
     long invaded;
     long curtime;
     struct cmdline cmd;
     int alcohol;
     long sobered;
     char talking;
     char blinking;
     char toldtip;
     char buying;
     char refused;
     char atend;
     char atstart;
     char loggedon;
     char splitscn;
     char atkpage;
};

struct map {
     int cell[48][16];
};

struct winner {
     char name[20];
     PCINT date;
};

struct news {
     long time;
     long playerid;
     PCINT ntime;
     PCINT date;
     char text[120];
};
#ifdef GCWINNT
#pragma option -a.
#endif

extern char demomode;
#ifdef GCWINNT
extern DFAFILE *plrbtv;
extern DFAFILE *shpbtv;
extern DFAFILE *newsbtv;
extern HMCVFILE pcmsg;
#else
extern struct btvblk *plrbtv;
extern struct btvblk *shpbtv;
extern struct btvblk *newsbtv;
extern FILE *pcmsg;
#endif
extern char *pcprod;
extern char *pcvers;
extern int pcstate;
extern int crdrate;
extern int advertise;
extern int buildhours;
extern int winplanets;
extern int windays;
extern int savehours;
extern long users;
extern long maxusers;
extern char regcode[11];
extern struct map *sysmap[100];
extern struct map *portmap[4];
extern struct ship *ships[MAXPLAYERS];
extern char *industry[1000];
extern struct ship *players[MAXPLAYERS];
extern struct sector *sectors;
extern struct starport ports[4];
extern int galmap[48][16];
extern int spare[48][16];
extern int growplanet;
extern int growsector;
extern int turnship;
extern int savesector;
extern int nships;
extern int ninvobj;
extern int ninv;
extern struct invasion *invtail;
extern struct invasion *invlist;
extern char invading;
extern int winscore;
extern int nindustry;
extern char savesplit[];
extern char opensplit[];
extern char endsplit[];
extern char closesplit[];

void addnews(long playerid,char *text);
int numholds(int shipno);
void destroyship(int shipno);
void attackship(int shipno);
void clearship(int shipno);
int shipinrange(void);
void starve(long hungry,int sectno,int plnum);
void freeplanets(long playerid);
char iswinner(int shipno);
void saveship(int shipno);
char checkwin(void);
void runtrades(void);
void selltrade(struct trade *t);
void midnight(void);
void cleannews(void);
void restock(void);
void rojamattack(void);
void nothing(void);
void hangup(void);
void inputline(int what);
void mainmenu(void);
void showgalaxy(void);
void showsystem(void);
void moveship(int dir);
void movecursor(int dir);
void setcourse(void);
int scanplanet(void);
int nearplanet(void);
void animate(void);
void leavegame(void);
char findsystem(int sectno);
void planetkeys(int key);
void planetlistkeys(int key);
void showplanet(void);
void listowned(void);
void showlist(void);
void movelist(int dir);
void movetask(int dir);
void workerkeys(int key);
void moveworkers(void);
void saveports(void);
void savegalaxy(void);
void loadgalaxy(void);
void saveinvasions(void);
void loadinvasions(void);
char shownews(long playerid,int dir);
long ticks(void);
void copyfile(char *from,char *to);
void savesystems(void);
void saveplanets(void);
void saveuser(void);
void addwinner(struct winner *rec);
void askrace(void);
void showrace(int race);
void aliaskeys(int key);
void trim(char *s);
char aliasused(char *alias);
void shiptimer(void);
void growtimer(void);
void updatestock(void);
void invasiontimer(void);
void invasionwon(char *userid,int sectno,int plnum,long loser,int loserno);
void invasionlost(char *userid,int sectno,int plnum);
void invasionreport(char *userid,int sectno,int plnum,char defender);
void savetimer(void);
void entergame(void);
void homeplanet(void);
void scanplayers(void);
void scanships(void);
void showplayers(void);
void showships(void);
void showhonor(void);
void battlescreen(void);
void drawsystem(void);
void scanship(void);
void sysopmenu(void);
void editship(void);
void editport(void);
void clearscreen(void);
void delaccount(char *userid);
void init__planet(void);
void makegalaxy(void);
void loadindustries(void);
void loadships(void);
int logon(void);
int start(void);
void gamestatus(void);
void playgame(void);
int msginjected(void);
void shutdown(void);
void twinkle(char first);
void odacmenu(void);
void odaclist(int dir,int firstmsg);
void odackeys(int key);
void odachelp(int key,int listmsg,int textmsg,int last);
void listinvasions(void);
void foodreport(void);
void newship(void);
void findship(PCINT *x,PCINT *y);
void findsector(int *x,int *y,int sectno);
void drawship(void);
void drawsun(int x,int y);
void lowfuel(void);
void refuel(void);
void delship(int *shipno);
void transferscreen(void);
void transferkeys(int key);
void moveitem(int dir);
void askamount(int item);
void amountkeys(int key);
void transfer(int item);
void countcargo(void);
void showcargo(void);
void itemname(char *name,int item);
void invadescreen(void);
void deploy(int key);
char getnumber(int key,int maxlen,int x,int y);
char gettext(int key,int maxlen,int x,int y);
void addinvasion(int sectno,int plnum,char *alias,char *userid,long playerid,int shipno);
void delinvasion(struct invasion *inv);
void findinvasion(int sectno,int plnum);
char countinvaders(int sectno,int plnum,char *alias);
char showinvaders(int sectno,int plnum);
void portscreen(void);
void animateface(int eyes,int mouth,int talk,int ntalk);
void storekeys(int key);
void storelist(int dir,int firstmsg);
char pricecheck(void);
void askbuy(void);
void asksell(void);
char trade(int key);
long cargospace(int item);
void loadcargo(int item);
long cargoheld(int item);
void unloadcargo(int item);
void shipstatus(void);
void yardkeys(int key);
void askbuygear(void);
void asksellgear(void);
void gearprice(void);
void barkeys(int key);
void orderdrink(int key);
void backwall(int key);
void leavebar(int key);
void bartalk(int key);
void sayname(int key);
void backdoor(int key);
void tradeyes(int key);
void tradesector(int key);
void tradeprice(int key);
void tradeplanet(int key);
void tradedays(int key);
void tradeitem(int key);
void tradeagain(int key);
void infoanswer(int key);
void savetrade(char *filename,struct trade *deal);
void loadtrades(void);
char findplanet(char *name);
void showalcohol(void);
void drawport(void);
void portkeys(int key);
char nearwall(void);
void notdocked(void);
void clearport(void);
void makeports(void);
void makenames(void);
void backroomkeys(int key);
void kahlzakkeys(int key);
void spinwheels(void);
void checkwheels(void);
void closedkey(int key);
void helpkey(int key);
void sortscores(int n,long *score,int *who);
char *makename(void);
void battlekeys(int key);
void editplanet(void);
char licensed(int product,char *name,long *serial,long *nodes);
void addcommas(char *number,int size);
void showlicense(long serial,int firstmsg,char licensed);
void pausescreen(int lines);
char *commastr(long number);
void initcmd(struct cmdline *cmd,void (*echo)());
int readkey(struct cmdline *cmd);
void dbgprintf(char *format,...);
void initdebug(char *title,void (*usrrou)());
long getrate(void);
void setrate(long rate);
void dbgcycle(void);
void dbgstart(void);
unsigned int dbgkey(unsigned int key);
void dbgfinish(void);
void dbgshowrate(void);
void dbgtext(void);
void dbgupdate(void);
void copywindow(char *from,int fromx,int fromy,int width,int height,char *to,int tox,int toy);
char planetat(int sectno,int x,int y);
void makeprices(void);
