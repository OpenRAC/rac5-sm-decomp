/* LEVEL_01:0x019098 -- stores a pair of 4x4 matrices in the global camera pair, then triggers the refresh sequence. */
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
extern struct Game *D_001F3FAC;
extern struct Q D_00235140;
extern struct Sz *D_00206D90;
extern struct Buf *D_001EF3CC;
extern int D_0020BE28;
extern int D_0022F8A0;
extern int D_0022F890;
extern int D_0021A7F0;
extern long long func_0639B8(struct Q *q);
extern int func_027408(int offset, unsigned char mask);
extern void func_027480(int a, int b, int c);
extern void func_0B8F68(int *p, int n);
extern void func_026FE0(int *a, int *b, int c);
extern void func_028898(int a);
extern int func_1332A0(int a);
extern void *memcpy(void *d, const void *s, unsigned int n);

void func_019098(struct Mat *m, unsigned char flag, int doit)
{
    struct Pair *p;

    p = &D_001F3FAC->pair;
    if (func_0639B8(&D_00235140)) {
        if (D_00235140.ma != 0) {
            p->a = *D_00235140.ma;
        }
        p->b = *m;
        p->n = 1;
    } else {
        p->a = *m;
        if (D_00235140.mb != 0) {
            p->b = *D_00235140.mb;
        }
        p->n = 0;
    }
    if (doit) {
        if (flag == 0 && ((struct Game2 *)D_001F3FAC)->state == 1) {
            if (func_027408(0xA1, 0xFF) == 0) {
                func_027480(0xA1, 1, 0xFF);
            } else {
                func_0B8F68(&D_0020BE28, 0x2BC);
            }
        } else {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                func_0B8F68(&D_0020BE28, 0x2BC);
            } while (0);
        }
    }
    p->flag = flag;
    p->one = 1;
    memcpy(D_001EF3CC->dst, D_001EF3CC->src, ((D_00206D90->size + 0x1F) & ~0x1F) >> 3);
    func_026FE0(&D_0022F8A0, &D_0022F890, 1);
    func_028898(D_0021A7F0);
    func_1332A0(D_0021A7F0);
}

/* RAC5 role
 * Symbol: func_019098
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
 * Evidence: D_0020BE28 holds the string mt_continue_point. The update of
 *   the class ContinuePoint, whose placement variables are activateTrigger
 *   and index, passes its matrix and its index through LEVEL_01:0x1590C8.
 *   The function of Secret Agent Clank that ContinuePoint_SetActive calls
 *   has the retail symbol LEVEL_SetContinuePoint__FPC7MATRIX4UcUib and
 *   nearly the same steps. LEVEL_01:0x018F38 reads the stored record back,
 *   func_0639B8 tests player state 0x21, and func_1332A0 starts a save. Who
 *   uses the second body is not established here.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x019098; 11 complete USA placements
 *   share this behavior
 */
