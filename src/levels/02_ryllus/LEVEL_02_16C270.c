/* RAC5 role
 * Symbol: func_16C270
 * Name: AdvanceStageAndResetSlots
 * Kind: inferred
 * Subsystem: Scripted stages / Actor slots
 * Confidence: medium
 * Behavior: While the object's stage is 0, waits until the point from
 *   func_01AC80 is inside the trigger volume, then sets the work stage to 2.
 *   In some hero states it also calls func_0D12C8 for slot 1. When func_0D1378
 *   returns a value for slot 1, the work stage becomes that value plus one.
 *   Each active object of type 3 to 18 that is outside the type range of the
 *   new stage and closer than 20 units to the hero is then passed to
 *   func_1698B8, and the stage is marked as done. The work stage is copied
 *   back to the object.
 * Evidence: func_08B060 is the accepted point-in-volume test and func_0D1378
 *   returns the value of a menu slot or -1. The type ranges come from the
 *   tables D_00234D30 and D_00234D48. The effect of func_1698B8 on the slot
 *   objects is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16C270; one complete USA placement
 */

/* LEVEL_02.REL:0x16C270 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

struct TriggerVolume;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[9];
    unsigned char type;
    char pad46[0x1E];
    unsigned int flags;
} Target;

typedef struct {
    Target *obj;
    char pad04[0x18];
} Slot;

typedef struct {
    Slot slots[8];
    char padE0[0x24];
    struct TriggerVolume *volume;
    unsigned char stage;
    char pad109[9];
    unsigned char done[6];
} Work;

typedef struct {
    char pad00[0x24];
    unsigned int id;
} Sub;

typedef struct {
    char pad00[0x40];
    Sub *sub;
} Held;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0xC4];
    short state;
    char pad102[0x49A];
    Held *held;
} Hero;

typedef struct {
    unsigned char value;
    char pad01[3];
} Reset;

typedef struct {
    char pad00[0x45];
    unsigned char stage;
    char pad46[0xE];
    Work *work;
} Obj;

extern Hero D_0024C650;
extern Reset D_00234D18[];
extern unsigned int D_00234D30[];
extern unsigned int D_00234D48[];
extern void func_01AC80(Vec4 *out);
extern int func_08B060(const struct TriggerVolume *volume, const float *point);
extern void func_0D1338(unsigned int index);
extern void func_0D12C8(int a0);
extern int func_0D1378(unsigned int slot);
extern void func_1698B8(Target *t, unsigned int type, int value);
extern void func_0689A0(char *record, unsigned char value);

static __inline__ float DistSq(Vec3 *a, Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

void func_16C270(Obj *o)
{
    Vec4 p;
    Work *w = o->work;
    Target *t;
    Hero *h;
    unsigned int i;
    unsigned int type;
    unsigned char stage;
    int n;
    int skip;

    func_01AC80(&p);
    if (o->stage == 0) {
        if (func_08B060(w->volume, &p.x) == 0) {
            return;
        }
        w->stage = 2;
        func_0D1338(1);
    }
    skip = 0;
    h = &D_0024C650;
    if (h->state == 0x21 || ((h->state == 0x2A || h->state == 0x2F) && h->held->sub->id == 0x9B5CFBD6)) {
        skip = 1;
    }
    if (skip) {
        func_0D12C8(1);
    }
    n = func_0D1378(1);
    if (n != -1) {
        w->stage = n + 1;
        func_0D1338(1);
        stage = w->stage - 1;
        for (i = 0; i < 8; i++) {
            t = w->slots[i].obj;
            if (t != 0 && (t->flags & 1) && t->type >= 3 && t->type < 0x13) {
                type = t->type;
                if (type < D_00234D30[stage] || D_00234D48[stage] < type) {
                    Hero *hero = &D_0024C650;

                    if (DistSq(&t->pos, &hero->pos) < 400.0f) {
                        func_1698B8(t, t->type, D_00234D18[stage].value);
                        func_0689A0((char *)hero, stage);
                    }
                }
            }
        }
        w->done[stage] = 1;
    }
    o->stage = w->stage;
}
