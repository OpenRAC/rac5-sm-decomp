/* RAC5 role
 * Symbol: func_012848
 * Name: AppendDrawItem
 * Kind: inferred
 * Subsystem: 2D drawing / Item pool
 * Confidence: medium
 * Behavior: Appends one 228-byte record to a pool and returns 1. The record
 *   takes position and size values from the arguments and the current colors
 *   and flags from the pool; its first layer is filled and the other three
 *   layers are reset. It returns 0 when the pool is locked or has no room for
 *   the record.
 * Evidence: The pool fields at 0x28 and 0x2C are the end and the cursor, and
 *   the count at 0x34 grows by one for each record. The names of the copied
 *   fields are not established.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x012848, LEVEL_01.REL + 0x0BA268,
 *   LEVEL_02.REL + 0x0C0B78 and 18 more placements of this source; 21 complete
 *   USA placements share this behavior
 */

/* FRONTEND.REL:0x012848 */
typedef struct {
    int f0;
    unsigned int f4;
    unsigned int f8;
    unsigned char fC;
    char padC[3];
    int f10;
    unsigned int f14;
    unsigned int f18;
    char pad1C[0x24 - 0x1C];
    unsigned char f24;
    char pad25[3];
    int f28;
    int f2C;
} Item;

typedef struct {
    Item it[4];
    float fC0;
    float fC4;
    unsigned int fC8;
    unsigned char fCC;
    unsigned char fCD;
    char padCE[2];
    int fD0;
    int fD4;
    int fD8;
    int fDC;
} Rec;

typedef struct {
    char pad0[0x28];
    unsigned cap;
    Rec *cur;
    int f30;
    int cnt;
    char pad38[4];
    int f3C;
    float f40;
    float f44;
    char pad48[4];
    unsigned char f4C;
    unsigned char f4D;
    char pad4E[0x6C - 0x4E];
    int f6C;
    int f70;
} Pool;

int func_012848(Pool *p, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9)
{
    Rec *r;
    unsigned int k;

    if (p->f30)
        return 0;
    if (p->cap - 0xE4 < (unsigned)p->cur)
        return 0;
    r = p->cur;
    r->fCC = p->f4C;
    r->fCD = p->f4D;
    r->fC0 = p->f40;
    r->fC4 = p->f44;
    r->fC8 = 0xFFFFFFFF;
    r->fD0 = a2;
    r->fD4 = a3;
    r->fD8 = a4;
    r->fDC = a5;
    r->it[0].f8 = p->f70;
    r->it[0].f14 = p->f6C;
    r->it[0].f10 = a8;
    r->it[0].fC = a6;
    r->it[0].f0 = a1;
    r->it[0].f4 = p->f3C;
    r->it[0].f24 = 0;
    r->it[0].f2C = a9;
    r->it[0].f28 = a7;
    for (k = 1; k < 4; k++) {
        r->it[k].f8 = 0xFFFFFFFF;
        r->it[k].f14 = 0xFFFFFFFF;
        r->it[k].f10 = 0;
        r->it[k].fC = 0;
        r->it[k].f0 = 0;
        r->it[k].f4 = 0xFFFFFFFF;
        r->it[k].f18 = 0xFFFFFFFF;
        r->it[k].f24 = 0;
        r->it[k].f2C = a9;
        r->it[k].f28 = a7;
    }
    p->cnt++;
    p->cur = (Rec *)((char *)p->cur + 0xE4);
    if (p->cap < (unsigned)p->cur) {
        p->cur = (Rec *)p->cap;
        return 0;
    }
    return 1;
}
