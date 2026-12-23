/* LEVEL_05:0x018760 -- placement copy of LEVEL_01_019098.c: stores a pair of 4x4 matrices in the global camera pair, then triggers the refresh sequence. */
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
extern struct Game *D_001E332C;
extern struct Q D_00220E40;
extern struct Sz *D_001F5E10;
extern struct Buf *D_001DE74C;
extern int D_001FAD28;
extern int D_0021B5A0;
extern int D_0021B590;
extern int D_002096F0;
extern long long func_061620(struct Q *q);
extern int func_026148(int offset, unsigned char mask);
extern void func_0261C0(int a, int b, int c);
extern void func_0B7510(int *p, int n);
extern void func_025D20(int *a, int *b, int c);
extern void func_027538(int a);
extern int func_12EC18(int a);
extern void *memcpy(void *d, const void *s, unsigned int n);

void func_018760(struct Mat *m, unsigned char flag, int doit)
{
    struct Pair *p;

    p = &D_001E332C->pair;
    if (func_061620(&D_00220E40)) {
        if (D_00220E40.ma != 0) {
            p->a = *D_00220E40.ma;
        }
        p->b = *m;
        p->n = 1;
    } else {
        p->a = *m;
        if (D_00220E40.mb != 0) {
            p->b = *D_00220E40.mb;
        }
        p->n = 0;
    }
    if (doit) {
        if (flag == 0 && ((struct Game2 *)D_001E332C)->state == 1) {
            if (func_026148(0xA1, 0xFF) == 0) {
                func_0261C0(0xA1, 1, 0xFF);
            } else {
                func_0B7510(&D_001FAD28, 0x2BC);
            }
        } else {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                func_0B7510(&D_001FAD28, 0x2BC);
            } while (0);
        }
    }
    p->flag = flag;
    p->one = 1;
    memcpy(D_001DE74C->dst, D_001DE74C->src, ((D_001F5E10->size + 0x1F) & ~0x1F) >> 3);
    func_025D20(&D_0021B5A0, &D_0021B590, 1);
    func_027538(D_002096F0);
    func_12EC18(D_002096F0);
}

/* RAC5 role
 * Symbol: func_018760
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
 * Evidence: D_001FAD28 holds the string mt_continue_point. The update of
 *   the class ContinuePoint, whose placement variables are activateTrigger
 *   and index, passes its matrix and its index through LEVEL_01:0x1590C8.
 *   The function of Secret Agent Clank that ContinuePoint_SetActive calls
 *   has the retail symbol LEVEL_SetContinuePoint__FPC7MATRIX4UcUib and
 *   nearly the same steps. LEVEL_01:0x018F38 reads the stored record back,
 *   func_061620 tests player state 0x21, and func_12EC18 starts a save. Who
 *   uses the second body is not established here.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x018760; 11 complete USA placements
 *   share this behavior
 */
