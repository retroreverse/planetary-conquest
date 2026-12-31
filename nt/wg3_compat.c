/* Worldgroup 3.x NT compatibility wrappers for Planetary Conquest (W&WPC.DLL).
 * Bridges MajorBBS 6.2 DOS Btrieve (btvutl) calls to Worldgroup 3.x NT DFA API
 * and enforces compile-time on-disk Btrieve/REF struct layout invariants.
 */
#include "pc.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Compile-time verification of exact DOS Btrieve (.VIR) and .REF record sizes */
typedef char check_player_size[(sizeof(struct player) == 122) ? 1 : -1];
typedef char check_ship_size[(sizeof(struct ship) == 2005) ? 1 : -1];
typedef char check_news_size[(sizeof(struct news) == 132) ? 1 : -1];
typedef char check_invasion_size[(sizeof(struct invasion) == 81) ? 1 : -1];
typedef char check_winner_size[(sizeof(struct winner) == 22) ? 1 : -1];

/* ---- Btrieve -> Worldgroup 3.x DFA wrappers ---- */

#define BTV_STACK_MAX 32
static DFAFILE *btv_stack[BTV_STACK_MAX];
static int btv_sp = 0;
static DFAFILE *cur_btv = NULL;
static char gcr_scratch[4096];

static void *btv_buf(void *buf) {
    if (buf != NULL) return buf;
    return (cur_btv != NULL) ? (void *)cur_btv->data : (void *)gcr_scratch;
}

static void *btv_key(void *key) {
    if (key != NULL) return key;
    return (cur_btv != NULL) ? (void *)cur_btv->key : NULL;
}

DFAFILE *opnbtv(char *fn, int sz) {
    DFAFILE *fp = dfaOpen(fn, (USHORT)sz, NULL);
    if (fp != NULL) {
        if (btv_sp < BTV_STACK_MAX) btv_stack[btv_sp++] = cur_btv;
        cur_btv = fp;
    }
    return fp;
}

void omdbtv(int mode) {
    (void)mode;
}

void setbtv(DFAFILE *fp) {
    if (btv_sp < BTV_STACK_MAX) btv_stack[btv_sp++] = cur_btv;
    cur_btv = fp;
    dfaSetBlk(fp);
}

void rstbtv(void) {
    if (btv_sp > 0) cur_btv = btv_stack[--btv_sp];
    dfaRstBlk();
}

long absbtv(void) { return dfaAbs(); }
int aabbtv(void *buf, long pos, int key) { return dfaAcqAbs(btv_buf(buf), pos, (SHORT)key); }
void updbtv(void *buf) { dfaUpdate(btv_buf(buf)); }
void insbtv(void *buf) { dfaInsert(btv_buf(buf)); }
void delbtv(void) { dfaDelete(); }
void clsbtv(DFAFILE *fp) { dfaClose(fp); }
int qeqbtv(void *key, int knum) { return dfaQueryEQ(btv_key(key), (SHORT)knum); }
int qnxbtv(void) { return dfaQueryNX(); }
int qprbtv(void) { return dfaQueryPR(); }
int qlobtv(int knum) { return dfaQueryLO((SHORT)knum); }
int qhibtv(int knum) { return dfaQueryHI((SHORT)knum); }
void gcrbtv(void *buf, int knum) { dfaAbsRec(btv_buf(buf), (SHORT)knum); }
int acqbtv(void *buf, void *key, int knum) { return dfaAcqEQ(btv_buf(buf), btv_key(key), (SHORT)knum); }
void geqbtv(void *buf, void *key, int knum) { dfaGetEQ(btv_buf(buf), btv_key(key), (SHORT)knum); }
void gnxbtv(void *buf) { dfaGetNX(btv_buf(buf)); }
void gprbtv(void *buf) { dfaGetPR(btv_buf(buf)); }
void globtv(void *buf, int knum) { dfaGetLO(btv_buf(buf), (SHORT)knum); }
void ghibtv(void *buf, int knum) { dfaGetHI(btv_buf(buf), (SHORT)knum); }
void ggebtv(void *buf, void *key, int knum) { dfaGetGE(btv_buf(buf), btv_key(key), (SHORT)knum); }
void ggtbtv(void *buf, void *key, int knum) { dfaGetGT(btv_buf(buf), btv_key(key), (SHORT)knum); }
void glebtv(void *buf, void *key, int knum) { dfaGetLE(btv_buf(buf), btv_key(key), (SHORT)knum); }
void gltbtv(void *buf, void *key, int knum) { dfaGetLT(btv_buf(buf), btv_key(key), (SHORT)knum); }
int qgebtv(void *key, int knum) { return dfaQueryGE(btv_key(key), (SHORT)knum); }
int qgtbtv(void *key, int knum) { return dfaQueryGT(btv_key(key), (SHORT)knum); }
int qlebtv(void *key, int knum) { return dfaQueryLE(btv_key(key), (SHORT)knum); }
int qltbtv(void *key, int knum) { return dfaQueryLT(btv_key(key), (SHORT)knum); }
int anxbtv(void *buf) { return dfaAcqNX(btv_buf(buf)); }
int aprbtv(void *buf) { return dfaAcqPR(btv_buf(buf)); }
int alobtv(void *buf, int knum) { return dfaAcqLO(btv_buf(buf), (SHORT)knum); }
int ahibtv(void *buf, int knum) { return dfaAcqHI(btv_buf(buf), (SHORT)knum); }
int agebtv(void *buf, void *key, int knum) { return dfaAcqGE(btv_buf(buf), btv_key(key), (SHORT)knum); }
int agtbtv(void *buf, void *key, int knum) { return dfaAcqGT(btv_buf(buf), btv_key(key), (SHORT)knum); }
int alebtv(void *buf, void *key, int knum) { return dfaAcqLE(btv_buf(buf), btv_key(key), (SHORT)knum); }
int altbtv(void *buf, void *key, int knum) { return dfaAcqLT(btv_buf(buf), btv_key(key), (SHORT)knum); }
void upvbtv(void *buf, int len) { dfaUpdateV(btv_buf(buf), (USHORT)len); }
void invbtv(void *buf, int len) { dfaInsertV(btv_buf(buf), (USHORT)len); }
void gabbtv(void *buf, long pos, int key) { dfaGetAbs(btv_buf(buf), pos, (SHORT)key); }
int slobtv(void *buf) { return dfaStepLO(btv_buf(buf)); }
int shibtv(void *buf) { return dfaStepHI(btv_buf(buf)); }
int snxbtv(void *buf) { return dfaStepNX(btv_buf(buf)); }
int sprbtv(void *buf) { return dfaStepPR(btv_buf(buf)); }
void dinsbtv(void *buf) { dfaInsert(btv_buf(buf)); }
void dupdbtv(void *buf) { dfaUpdate(btv_buf(buf)); }
void ddelbtv(void) { dfaDelete(); }

long gettnd(int fhdl) {
    struct stat st;
    if (fstat(fhdl, &st) == 0) {
        return (long)st.st_mtime;
    }
    return 0L;
}

#ifdef __cplusplus
}
#endif
