/* USA LEVEL_08.REL 0x19AD90, actor callback.
 *
 * Pinned GNU EE -O2 -G0 with gnu-ee-trial as links 328 bytes with four
 * differing words from +0x74. The class and method loads use the opposite
 * temporary registers, and the successful target path jumps directly
 * to the shared float store, skipping the retail join's preceding nop.
 * Reopen with a verified method-dispatch form or an explanation for the
 * join placement that also preserves the byte-kind table updates.
 */

typedef struct Table {
    int ids[8];
    unsigned char kinds[8];
    unsigned char count;
} Table;
struct Obj;
struct Target;
struct Navigation;

typedef struct {
    struct Target *target;
} NodeResult;

typedef struct Ent {
    char pad00[0x40];
    struct Vt *vt;
} Ent;

typedef struct Vt {
    char pad00[0x20];
    void (*fn20)(Ent *self, int a, int b, int c, int d, struct Obj *o, float f);
} Vt;

typedef struct {
    float f0;
    char pad04[0x18 - 4];
    Table table;
    char pad44[0x1C];
    struct Target *target;
} R58;

typedef struct {
    struct Navigation *navigation;
} R54;

typedef struct Obj {
    char pad00[0x30];
    char sub30[0x45 - 0x30];
    unsigned char state;
    char pad46[0x54 - 0x46];
    R54 *r54;
    R58 *r58;
    char pad5C[0x70 - 0x5C];
    float f70;
} Obj;

extern int func_220198(Table *table, int id, int value);
extern void func_2201E8(Table *table, void *item, int kind);
extern NodeResult *func_1FA3F0(struct Navigation *navigation, Obj *o, char *position,
                        float *distance, struct Target *excluded, float min,
                            float max, float lower, float upper);

void func_19AD90(Obj *o, Ent *e)
{
    R58 *r58;
    R54 *r54;
    NodeResult *hit;
    struct Target *target;
    float f;

    r58 = o->r58;
    r54 = o->r54;
    if (0.16666667f <= r58->f0) {
        if (func_220198(&r58->table, (int)o, 0x16) == 0) {
            func_2201E8(&r58->table, e, 0x16);
            e->vt->fn20(e, 2, 1, 0, 0, o, 1.5f);
        }
    }
    if (o->state != 3) {
        o->state = 1;
        hit = func_1FA3F0(r54->navigation, o, o->sub30, 0, 0,
                          25.0f, 1.0e30f, -1.0f, 0.8660254f);
        target = 0;
        if (hit != 0)
            target = hit->target;
        if (target != 0) {
            f = 60.0f;
            r58->target = target;
        } else {
            f = 90.0f;
        }
        o->f70 = f;
    }
}
