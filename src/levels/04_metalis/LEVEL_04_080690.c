/* RAC5 role
 * Symbol: func_080690
 * Name: UpdateObjectPools
 * Kind: descriptive
 * Subsystem: Objects / Pool update
 * Confidence: high
 * Behavior: Runs one frame of the object pool. It calls the optional
 *   pre-update callback of every class and recounts its instances, resets four
 *   counters, recounts the live instances and then updates each active
 *   instance that is not marked for removal. An instance whose update callback
 *   does not return 1 is marked free and leaves the counts. An instance whose
 *   largest squared axis length leaves the range 0.8 to 1.2 gets the scaled
 *   flag. Finally the optional post-update callbacks run.
 * Evidence: D_002201B0 is the pool with its class table and instance table,
 *   func_080628 recounts the instances of one class, func_0191D8 tests the
 *   removal bitmap, func_0805C0 tests the owner handle and func_0840E8 resets
 *   the animation state. D_0020F61C is the live instance count; the other
 *   three counters are not identified.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x080690; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x080690 */
typedef struct Item Item;

typedef struct {
    char pad_00[0x14];
    int (*update)(Item *it);
    char pad_18[0x58 - 0x18];
    void (*pre)(void *o);
    void (*post)(void *o);
    char pad_60[0x20];
} Type;

typedef struct {
    char pad_00[0x10];
    Type *type;
    char pad_14[0x44 - 0x14];
} Obj;

struct Item {
    float m[12];
    char pad_30[0x10];
    struct TypeI *type;
    char pad_44[0x5C - 0x44];
    int w5C;
    char pad_60[4];
    int flags;
    char pad_68[0x80 - 0x68];
};

typedef struct TypeI {
    char pad_00[0x14];
    int (*update)(Item *it);
    char pad_18[0x40 - 0x18];
    short s40;
} TypeI;

typedef struct {
    char pad_00[0x34];
    Obj *objs;
    int nobjs;
    char pad_3C[8];
    Item *items;
    int nitems;
} Pool;

extern Pool *D_002201B0;
extern int D_0025509C[1];
extern int D_002553A0[1];
extern int D_00255528[1];
extern int D_0020F61C[1];

extern void func_080628(char *o);
extern int func_0191D8(int item);
extern int func_0805C0(Item *it);
extern void func_0840E8(Item *it);

static inline float *MaxRef(float *a, float *b)
{
    return *a > *b ? a : b;
}

void func_080690(void)
{
    Obj *o;
    Obj *oend;
    Item *it;
    Item *iend;
    float len[4];
    float *m;
    float *pick;

    o = D_002201B0->objs;
    oend = o + D_002201B0->nobjs;
    for (; o != oend; o++) {
        if (o->type->pre != 0)
            o->type->pre(o);
        func_080628((char *)o);
    }
    D_0025509C[0] = 0;
    D_002553A0[0] = 0;
    D_00255528[0] = 0;
    D_0020F61C[0] = 0;
    it = D_002201B0->items;
    iend = it + D_002201B0->nitems;
    for (; it < iend; it++) {
        if (it->flags & 1) {
            if (it->type != 0)
                D_0020F61C[0]++;
            else
                it->flags &= ~1;
        }
    }
    it = D_002201B0->items;
    iend = it + D_002201B0->nitems;
    for (; it < iend; it++) {
        if (it->w5C == 0 || it->type == 0)
            continue;
        if (func_0191D8((int)it) == 0) {
            if (func_0805C0(it) != 0) {
                func_0840E8(it);
                if (it->type->update(it) == 1) {
                    m = it->m;
                    len[0] = m[4] * m[4] + m[5] * m[5] + m[6] * m[6];
                    len[1] = m[8] * m[8] + m[9] * m[9] + m[10] * m[10];
                    len[2] = m[0] * m[0] + m[1] * m[1] + m[2] * m[2];
                    pick = MaxRef(MaxRef(&len[0], &len[1]), &len[2]);
                    if (*pick > 1.2f || *pick < 0.8f)
                        it->flags |= 0x800000;
                    continue;
                }
            }
        }
        if (it->flags & 1) {
            if (it->type != 0)
                it->type->s40--;
        }
        it->flags &= ~1;
        D_0020F61C[0]--;
    }
    o = D_002201B0->objs;
    oend = o + D_002201B0->nobjs;
    for (; o != oend; o++) {
        if (o->type->post != 0)
            o->type->post(o);
    }
}
