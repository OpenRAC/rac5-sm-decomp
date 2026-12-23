/* LEVEL_06:0x017940 -- placement copy of LEVEL_01_019098.c: stores a pair of 4x4 matrices in the global camera pair, then triggers the refresh sequence. */
struct Mat {
    float f[16];
};
struct Pair {
    struct Mat a;
    struct Mat b;
    short n;
    unsigned char flag;
    unsigned char one;
};
struct Game {
    char pad[0x10490];
    struct Pair pair;
};
struct Game2 {
    char pad[0x1C6C];
    int state;
};
struct Q {
    char pad[0x5B0];
    struct Mat *ma;
    struct Mat *mb;
};
struct Sz {
    char pad[0x48];
    unsigned int size;
};
struct Buf {
    char pad[0xC];
    void *dst;
    void *src;
};
extern struct Game *D_001E2EAC;
extern struct Q D_00221EC0;
extern struct Sz *D_001F5990;
extern struct Buf *D_001DE2CC;
extern int D_001FACA8;
extern int D_0021C620;
extern int D_0021C610;
extern int D_00209670;
extern long long func_060778(struct Q *q);
extern int func_0258B8(int offset, unsigned char mask);
extern void func_025930(int a, int b, int c);
extern void func_0B3868(int *p, int n);
extern void func_025490(int *a, int *b, int c);
extern void func_026CD0(int a);
extern int func_129970(int a);
extern void *memcpy(void *d, const void *s, unsigned int n);

void func_017940(struct Mat *m, unsigned char flag, int doit)
{
    struct Pair *p;

    p = &D_001E2EAC->pair;
    if (func_060778(&D_00221EC0)) {
        if (D_00221EC0.ma != 0) {
            p->a = *D_00221EC0.ma;
        }
        p->b = *m;
        p->n = 1;
    } else {
        p->a = *m;
        if (D_00221EC0.mb != 0) {
            p->b = *D_00221EC0.mb;
        }
        p->n = 0;
    }
    if (doit) {
        if (flag == 0 && ((struct Game2 *)D_001E2EAC)->state == 1) {
            if (func_0258B8(0xA1, 0xFF) == 0) {
                func_025930(0xA1, 1, 0xFF);
            } else {
                func_0B3868(&D_001FACA8, 0x2BC);
            }
        } else {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                func_0B3868(&D_001FACA8, 0x2BC);
            } while (0);
        }
    }
    p->flag = flag;
    p->one = 1;
    memcpy(D_001DE2CC->dst, D_001DE2CC->src, ((D_001F5990->size + 0x1F) & ~0x1F) >> 3);
    func_025490(&D_0021C620, &D_0021C610, 1);
    func_026CD0(D_00209670);
    func_129970(D_00209670);
}

/* RAC5 role
 * Symbol: func_017940
 * Name: LEVEL_SetContinuePoint
 * Kind: descriptive
 * Subsystem: Game state / Continue points
 * Confidence: high
 * Behavior: Stores a continue point in the saved game state. The given
 *   matrix becomes the start place of the player, or of his second body in
 *   player state 0x21; the matrix of the other body, when it exists, and
 *   the index of the point are stored beside it. When asked to announce the
 *   point it shows the continue point message, but the first visit to point
 *   0 of level 1 only sets global flag 0xA1. Then it copies one bit per
 *   object of the level and the level data into the saved state and starts
 *   a save.
 * Evidence: D_001FACA8 holds the string mt_continue_point. The update of
 *   the class ContinuePoint, whose placement variables are activateTrigger
 *   and index, passes its matrix and its index through LEVEL_01:0x1590C8.
 *   The function of Secret Agent Clank that ContinuePoint_SetActive calls
 *   has the retail symbol LEVEL_SetContinuePoint__FPC7MATRIX4UcUib and
 *   nearly the same steps. LEVEL_01:0x018F38 reads the stored record back,
 *   func_060778 tests player state 0x21, and func_129970 starts a save. Who
 *   uses the second body is not established here.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x017940; 11 complete USA placements
 *   share this behavior
 */
