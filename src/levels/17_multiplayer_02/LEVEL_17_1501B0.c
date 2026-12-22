/* RAC5 role
 * Symbol: func_1501B0
 * Name: FindContactTarget
 * Kind: inferred
 * Subsystem: Multiplayer level 02 / Targeting
 * Confidence: medium
 * Behavior: Collects up to 16 objects within 1.4 units and walks them in
 *   order. It skips objects without a contact method, one class id, two
 *   classes unless their kind is 1, and objects with flag 8. It calls the
 *   object's contact method with the offset and a value of 25. If the object's
 *   class allows it, or its id is one of four, it stores the object as target
 *   with a mark byte, runs func_1505B8 and returns 1; otherwise it returns 0.
 * Evidence: func_01A3D8 fills the object list and returns the count;
 *   func_1505B8 reads the mark byte, sets a flag and changes the state. The
 *   classes behind the ids and the meaning of the value 25 are unknown.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1501B0; one complete USA placement
 */

/* LEVEL_17.REL:0x1501B0 */
typedef struct VT {
    char pad0[0x20];
    int (*test)(void *o, int a, int b, float *pos, float *delta, void *self, float r);
    unsigned int id;
    char pad1[0x3F - 0x28];
    unsigned char ret;
} VT;

typedef struct Obj {
    char pad0[0x30];
    float pos[3];
    char pad1[4];
    VT *vt;
    char pad2[0x45 - 0x44];
    unsigned char kind;
    char pad3[0x64 - 0x46];
    unsigned int flags;
} Obj;

typedef struct Rec {
    Obj *target;
    char pad[0x64 - 4];
    unsigned char mark;
} Rec;

typedef struct Self {
    char pad0[0x30];
    float pos[3];
    char pad1[0x58 - 0x3C];
    Rec *rec;
} Self;

extern unsigned int func_01A3D8(Obj **list, int n, float *pos, int a, int b, int c, int d, float range);
extern void func_1505B8(Self *s);

static __inline__ void Sub3(float *d, float *a, float *b)
{
    d[0] = a[0] - b[0];
    d[1] = a[1] - b[1];
    d[2] = a[2] - b[2];
}

int func_1501B0(Self *self)
{
    Obj *list[16];
    float delta[4];
    Rec *rec;
    unsigned int id;
    int n;
    int i;
    Obj *o;

    n = func_01A3D8(list, 16, self->pos, 0x129, 0x101, 0x32, 1, 1.4f);
    rec = self->rec;
    for (i = 0; i < n; i++) {
        o = list[i];
        if (o != 0 && o->vt->test != 0) {
            id = o->vt->id;
            if (id == 0x50C45F32)
                continue;
            if ((id == 0x699AA1EF || id == 0xD944E7D7) && o->kind != 1)
                continue;
            if (o->flags & 8)
                continue;
            Sub3(delta, o->pos, self->pos);
            delta[3] = 1.0f;
            o->vt->test(o, 2, 2, self->pos, delta, self, 25.0f);
            if (o->vt->ret == 1) {
                rec->target = o;
                rec->mark = 1;
                func_1505B8(self);
                return 1;
            }
            if (id == 0x699AA1EF || id == 0xD8C94F14 || id == 0x9F6FE64B || id == 0xD944E7D7) {
                rec->target = o;
                rec->mark = 0;
                func_1505B8(self);
                return 1;
            }
        }
    }
    return 0;
}
