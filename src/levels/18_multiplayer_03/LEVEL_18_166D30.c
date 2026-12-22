/* RAC5 role
 * Symbol: func_166D30
 * Name: DamageEntitiesInRadius
 * Kind: inferred
 * Subsystem: Weapons / Damage
 * Confidence: medium
 * Behavior: Collects up to 32 entities within a radius of the object. For
 *   each one that passes the table lookup and the team check it calls the
 *   damage method of the entity's class with one configured entry, scaling the
 *   amount by a global factor for entry kinds 1 and 2, reports the result to
 *   the object's owner and spawns a hit effect when the result is not zero.
 * Evidence: LEVEL_16 0x163488 calls it with radius 2. func_01A0A0 extends
 *   the position by the radius on every axis, func_036BF8 compares tags of the
 *   two parties, and func_014C70 turns the result into an amount for the owner
 *   record. The entry at offset 0x530 of D_001CF1A8 has the kind, amount and
 *   two more words of the other damage entries.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x166D30; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x166D30 */
struct Obj1635D8;
struct Ent1635D8;

typedef struct Cls1635D8 {
    char pad_00[0x20];
    int (*fn_20)(struct Ent1635D8 *e, int a, int b, int c, int d, struct Obj1635D8 *o, float amount);
} Cls1635D8;

typedef struct Link1635D8 {
    char *p_00;
} Link1635D8;

typedef struct Ent1635D8 {
    char pad_00[0x40];
    Cls1635D8 *p_40;
    char pad_44[0x58 - 0x44];
    Link1635D8 *p_58;
} Ent1635D8;

typedef struct Obj1635D8 {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[0x58 - 0x3C];
    Link1635D8 *p_58;
} Obj1635D8;

typedef struct Info1635D8 {
    int kind;
    float amount;
    int w_08;
    int w_0C;
} Info1635D8;

typedef struct Table1635D8 {
    char pad_00[0x530];
    Info1635D8 info;
} Table1635D8;

extern Table1635D8 D_001CF1A8;
extern float D_001E09B0;

extern unsigned int func_01A0A0(Ent1635D8 **buf, int n, float *pos, int a, int b, int c, int d, float radius);
extern float func_160E40(Ent1635D8 *e);
extern int func_014D50(char *e);
extern int func_036BF8(const void *p, const void *o);
extern int func_014C70(char *p, int a, char *e, int r);
extern void func_18E1E8(Obj1635D8 *o, Ent1635D8 *e, int a, int b);

static __inline__ int GetKind(Table1635D8 *t)
{
    return t->info.kind;
}

void func_166D30(Obj1635D8 *o, float radius)
{
    Ent1635D8 *buf[32];
    unsigned int n;
    unsigned int i;
    Ent1635D8 *e;
    Cls1635D8 *cls;
    Table1635D8 *table;
    Info1635D8 *info;
    float amount;
    int r;

    n = func_01A0A0(buf, 32, o->pos, 0x129, 0x101, 2, 1, radius);
    for (i = 0; i < n; i++) {
        e = buf[i];
        if (func_160E40(e) == -1.0f) {
            continue;
        }
        if (func_014D50((char *)e) != 0 && func_036BF8(e->p_58->p_00, o) == 0) {
            continue;
        }
        cls = e->p_40;
        if (cls->fn_20 == 0) {
            r = -1;
        } else {
            table = &D_001CF1A8;
            info = &table->info;
            if (GetKind(table) != 0 && GetKind(table) >= 0 && GetKind(table) < 3) {
                amount = D_001E09B0 * info->amount;
            } else {
                amount = info->amount;
            }
            r = cls->fn_20(e, info->w_08, info->w_0C, 0, 0, o, amount);
        }
        func_014C70(o->p_58->p_00, 0xD, (char *)e, r);
        if (r != 0) {
            func_18E1E8(o, e, 1, 0);
        }
    }
}
