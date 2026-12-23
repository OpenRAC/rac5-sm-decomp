/* RAC5 role
 * Symbol: func_168D58
 * Name: DrawSelectableGridMarker
 * Kind: inferred
 * Subsystem: Multiplayer menu / Object highlight
 * Confidence: low
 * Behavior: Draw routine of a selectable object. When one of two distance
 *   queries finds something within 576 units, it allocates an effect record
 *   and private copies of a grid and of a header, optionally recolors the
 *   grid cells when the shown entry equals the selected one, and draws the
 *   object with them. It then draws a marker above the object whose color
 *   and texture column depend on the two entry numbers.
 * Evidence: func_081128 and func_081168 provide temporary memory,
 *   func_080590 draws the object with the effect record, and func_08E3E0
 *   queues a particle record at the object's position plus the offset
 *   D_001BE070. Which object this is and what the two entry bytes select
 *   are not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x168D58; 1 USA placements
 */

/* USA LEVEL_16.REL:0x168D58, 1092 bytes, 1 placement; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 1092 bytes; 7 differing words by position, 7 after alignment; first difference
 * +0x108. No matching credit.
 * Remaining difference: the high halves of the addresses of D_001A4444 and D_001BE080 are
 * exchanged between $fp and $t1. A test of the bit (D_001A4444 >> i) & 1 in the search over
 * the two players, whose chosen value is replaced before it is read, makes the body exact,
 * but retail holds no instruction of it.
 * Reopen with evidence of the original statement in the retail code, or when the rule of
 * blocker 19 changes.
 */
/* LEVEL_16:0x168D58 -- when a player is close enough, builds a highlight copy of a grid and draws the object's marker. */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct V16 {
    int w[4];
} V16;

typedef struct Big {
    char b[0x360];
} Big;

typedef struct Mid {
    char b[0x60];
} Mid;

typedef struct Cell {
    char pad0[0x10];
    V16 v;
    char pad20[0x10];
} Cell;

typedef struct Grid {
    Cell c[6][3];
} Grid;

typedef struct Effect {
    int w0;
    float f4;
    int w8;
    float fC;
    short s10;
    int w14;
    Mid *mid;
    Grid *grid;
} Effect;

typedef struct State {
    char pad0[0x68];
    unsigned char sel;
    unsigned char cur;
} State;

typedef struct Obj {
    char pad0[0x30];
    Vec3 pos;
    char pad3C[0x1C];
    State *st;
} Obj;

typedef struct Table {
    char pad0[0x68];
    int w68;
} Table;

typedef struct Block {
    int i[16];
} Block;

extern void *func_081128(unsigned int size);
extern int func_081168(int amount);
extern void *func_112998(Vec3 *pos, float *outDist);
extern void func_080590(Block *src, void *param, int k0, int k1, int k2);
extern void func_08E3E0(Vec3 *v, unsigned int a, unsigned int col, int z, float a0, float a1, float f0, float f1, float g0, float g1);
extern unsigned char D_001D68F8[];
extern Big D_002E54C0;
extern Mid D_002E5820;
extern V16 D_001D69C0;
extern V16 D_001D69D0;
extern Table D_0024E240;
extern Vec3 D_001BE070;
extern float D_001BE07C;
extern unsigned int D_001BE080;
extern unsigned int D_001A4444;

static __inline__ void AddVec(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void func_168D58(Obj *o)
{
    State *st;
    unsigned int idx;
    unsigned int i;
    int found;
    unsigned int row;
    unsigned int col;
    Vec3 v;
    Vec3 offset; /* unused; the retail frame reserves these 16 bytes */
    float d;
    Effect *e;
    Mid *mid;
    Grid *g;
    float lo;
    unsigned int colour;

    found = 0;
    st = o->st;
    idx = D_001D68F8[st->sel];
    for (i = 0; i < 2; i++) {
        d = 10000.0f;
        func_112998(&o->pos, &d);
        if (d <= 576.0f) {
            found = 1;
            break;
        }
    }
    if (found) {
        e = (Effect *)func_081128(0x20);
        mid = (Mid *)func_081128(0x60);
        g = (Grid *)func_081168(0x360);
        if (e != 0 && mid != 0 && g != 0) {
            *(Big *)g = D_002E54C0;
            *mid = D_002E5820;
            e->w14 = D_0024E240.w68;
            e->fC = 1.0f;
            e->f4 = 1.4f;
            e->s10 = 6;
            e->mid = mid;
            e->w0 = 0;
            e->w8 = 0;
            e->grid = g;
            if (st->cur == idx) {
                for (row = 0; row < 6; row++) {
                    for (col = 0; col < 3; col++) {
                        if (col == 0 && row < 3) {
                            g->c[row][col].v = D_001D69D0;
                        } else {
                            g->c[row][col].v = D_001D69C0;
                        }
                    }
                }
            }
            func_080590((Block *)o, e, 0, 0, 0xFF);
            lo = (float)((int)idx - (int)st->cur) * 0.1f;
            AddVec(&v, &o->pos, &D_001BE070);
            D_001A4444 = 0xFFFFFFFF;
            colour = (st->cur == idx) ? 0xFF00FF00 : 0xFF00FFFF;
            func_08E3E0(&v, D_001BE080, colour, 0, D_001BE07C, D_001BE07C, lo, lo + 0.1f, 0.0f, 1.0f);
        }
    }
}
