/* Worldgroup 3.x NT header for ANSI input translator (WGSERVER.EXE exports)
 * and MajorBBS 6.2 DOS Btrieve compatibility prototypes (wg3_compat.c).
 */
#ifndef __NT_AIN_H
#define __NT_AIN_H

#ifdef __cplusplus
extern "C" {
#endif

struct ainscb {
    char state;
};

extern struct ainscb * WGSEXP ainscb;

#define WT4ESC 0
#define WT4BKT 1
#define WT4ALP 2
#define WT4LTO 3

VOID ainbeg(VOID);
INT ainchr(CHAR c);

/* MajorBBS 6.2 DOS Btrieve -> Worldgroup 3.x NT DFA compatibility wrappers */
DFAFILE *opnbtv(char *fn, int sz);
void omdbtv(int mode);
void setbtv(DFAFILE *fp);
void rstbtv(void);
long absbtv(void);
int aabbtv(void *buf, long pos, int key);
void updbtv(void *buf);
void insbtv(void *buf);
void delbtv(void);
void clsbtv(DFAFILE *fp);
int qeqbtv(void *key, int knum);
int qnxbtv(void);
int qprbtv(void);
int qlobtv(int knum);
int qhibtv(int knum);
void gcrbtv(void *buf, int knum);
int acqbtv(void *buf, void *key, int knum);
void geqbtv(void *buf, void *key, int knum);
void gnxbtv(void *buf);
void gprbtv(void *buf);
void globtv(void *buf, int knum);
void ghibtv(void *buf, int knum);
void ggebtv(void *buf, void *key, int knum);
void ggtbtv(void *buf, void *key, int knum);
void glebtv(void *buf, void *key, int knum);
void gltbtv(void *buf, void *key, int knum);
int qgebtv(void *key, int knum);
int qgtbtv(void *key, int knum);
int qlebtv(void *key, int knum);
int qltbtv(void *key, int knum);
int anxbtv(void *buf);
int aprbtv(void *buf);
int alobtv(void *buf, int knum);
int ahibtv(void *buf, int knum);
int agebtv(void *buf, void *key, int knum);
int agtbtv(void *buf, void *key, int knum);
int alebtv(void *buf, void *key, int knum);
int altbtv(void *buf, void *key, int knum);
void upvbtv(void *buf, int len);
void invbtv(void *buf, int len);
void gabbtv(void *buf, long pos, int key);
int slobtv(void *buf);
int shibtv(void *buf);
int snxbtv(void *buf);
int sprbtv(void *buf);
void dinsbtv(void *buf);
void dupdbtv(void *buf);
void ddelbtv(void);
long gettnd(int fhdl);

#ifdef __cplusplus
}
#endif

#endif /* __NT_AIN_H */
