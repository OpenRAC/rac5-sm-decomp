/* LEVEL_07:0x019800 -- placement copy of LEVEL_01_019098.c: stores a pair of 4x4 matrices in the global camera pair, then triggers the refresh sequence. */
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
extern struct Game *D_002082AC;
extern struct Q D_0024AA40;
extern struct Sz *D_0021B090;
extern struct Buf *D_002036CC;
extern int D_00220B28;
extern int D_002451A0;
extern int D_00245190;
extern int D_0022F4F0;
extern long long func_0646C0(struct Q *q);
extern int func_027768(int offset, unsigned char mask);
extern void func_0277E0(int a, int b, int c);
extern void func_0BAFC8(int *p, int n);
extern void func_027340(int *a, int *b, int c);
extern void func_028BF8(int a);
extern int func_1362A0(int a);
extern void *memcpy(void *d, const void *s, unsigned int n);

void func_019800(struct Mat *m, unsigned char flag, int doit)
{
    struct Pair *p;

    p = &D_002082AC->pair;
    if (func_0646C0(&D_0024AA40)) {
        if (D_0024AA40.ma != 0) {
            p->a = *D_0024AA40.ma;
        }
        p->b = *m;
        p->n = 1;
    } else {
        p->a = *m;
        if (D_0024AA40.mb != 0) {
            p->b = *D_0024AA40.mb;
        }
        p->n = 0;
    }
    if (doit) {
        if (flag == 0 && ((struct Game2 *)D_002082AC)->state == 1) {
            if (func_027768(0xA1, 0xFF) == 0) {
                func_0277E0(0xA1, 1, 0xFF);
            } else {
                func_0BAFC8(&D_00220B28, 0x2BC);
            }
        } else {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                func_0BAFC8(&D_00220B28, 0x2BC);
            } while (0);
        }
    }
    p->flag = flag;
    p->one = 1;
    memcpy(D_002036CC->dst, D_002036CC->src, ((D_0021B090->size + 0x1F) & ~0x1F) >> 3);
    func_027340(&D_002451A0, &D_00245190, 1);
    func_028BF8(D_0022F4F0);
    func_1362A0(D_0022F4F0);
}

/* RAC5 role
 * Symbol: func_019800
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
 * Evidence: D_00220B28 holds the string mt_continue_point. The update of
 *   the class ContinuePoint, whose placement variables are activateTrigger
 *   and index, passes its matrix and its index through LEVEL_01:0x1590C8.
 *   The function of Secret Agent Clank that ContinuePoint_SetActive calls
 *   has the retail symbol LEVEL_SetContinuePoint__FPC7MATRIX4UcUib and
 *   nearly the same steps. LEVEL_01:0x018F38 reads the stored record back,
 *   func_0646C0 tests player state 0x21, and func_1362A0 starts a save. Who
 *   uses the second body is not established here.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x019800; 11 complete USA placements
 *   share this behavior
 */
