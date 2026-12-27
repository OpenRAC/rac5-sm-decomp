/* RAC5 role
 * Symbol: func_19A460
 * Name: UpdateTreehouseSign
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: high
 * Behavior: Offers prompt 0x15FA when the player is within one unit and the interaction
 *   flag is set. On acceptance, shows the sign's message with option 0x1649 and closes on
 *   either response.
 * Evidence: TreehouseSign.update indexes D_001F5D28 with the sign byte. Results 1 and 2
 *   from func_0D03B0 restore the waiting state.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x19B878
 */
typedef struct {
    char pad_00[0x30];
    float x;
    float y;
    float z;
} Pos;

typedef struct {
    char pad_00[0x30];
    float x;
    float y;
    float z;
    char pad_3C[0x924];
    long long flags_960;
} Game;

typedef struct {
    char pad_00[0x18];
    unsigned int mask_18;
} Sub;

typedef struct {
    char pad_00[0x45];
    unsigned char idx_45;
    char pad_46[0xE];
    int *state_54;
} Obj;

extern Game D_00201040;
extern int D_001F5D28[];
extern char D_00362358[];

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_127FB0(int id);
extern void func_0AED38(int a, void *b, void *c, int d);
extern int func_0AE8C8(void);
extern void func_081088(int a);
extern void func_0D08A8(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0D03B0(void);

void func_19A460(Obj *o)
{
    int *st;
    Game *g;
    float *pa;
    float *pb;
    float dx;
    float dy;
    float dz;
    Sub *sub;
    int r;

    g = &D_00201040;
    st = o->state_54;
    switch (*st) {
    case 0:
        pb = (float *)((char *)g + 0x30);
        pa = (float *)((char *)o + 0x30);
        dx = pa[0] - pb[0];
        dy = pa[1] - pb[1];
        dz = pa[2] - pb[2];
        if (dx * dx + dy * dy + dz * dz < 1.0f) {
            if (g->flags_960 & 0x200000000LL) {
                func_0AED38(1, func_127FB0(0x15FA), 0, 0);
                r = func_0AE8C8();
                if (r == 1) {
                    *st = r;
                }
            }
        }
        break;
    case 1:
        func_081088(0x400);
        sprintf(D_00362358, func_127FB0(D_001F5D28[o->idx_45]));
        func_0D08A8(2, D_00362358, func_127FB0(0x1649), 0);
        r = func_0D03B0();
        if ((unsigned int)(r - 1) < 2) {
            sub = (Sub *)((char *)g + 0xC0);
            sub->mask_18 &= ~1;
            *st = 0;
            func_081088(2);
        }
        break;
    }
}
