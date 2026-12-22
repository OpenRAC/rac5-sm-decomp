/* RAC5 role
 * Symbol: func_180C50
 * Name: MarkGroupMemberReady
 * Kind: inferred
 * Subsystem: AI / Group positions
 * Confidence: medium
 * Behavior: Marks one member of a group as ready and counts it, once for
 *   each member. While the count is not above the limit of the settings it
 *   also sets the second flag of the member and places the group again with
 *   func_183408.
 * Evidence: The members are 28 bytes apart with their flags at 0x18, the
 *   count is the byte at 0x158 of the group and the limit the byte at 0x15 of
 *   the settings. The meaning of the two flags is inferred from their use.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x180C50; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x180C50 */
typedef struct {
    char pad_00[0x15];
    unsigned char f_15;
} Sub;

typedef struct {
    char pad_00[0x18];
    unsigned char f_18;
    char pad_19[3];
} Entry;

typedef struct {
    char pad_00[0x158];
    unsigned char f_158;
} Ctx;

typedef struct {
    char pad_00[0x54];
    Sub *f_54;
    Ctx *f_58;
} Obj;

extern void func_183408(Ctx *group, Sub *settings);

void func_180C50(Obj *a0, int a1)
{
    Ctx *c;
    Entry *e;
    Sub *t;
    unsigned char v;

    t = a0->f_54;
    c = a0->f_58;
    e = (Entry *)((char *)c + a1 * 28);
    v = e->f_18;
    if ((v & 1) == 0) {
        e->f_18 = v | 1;
        c->f_158 = c->f_158 + 1;
        if (t->f_15 >= c->f_158) {
            e->f_18 = e->f_18 | 2;
            func_183408(c, t);
        }
    }
}
