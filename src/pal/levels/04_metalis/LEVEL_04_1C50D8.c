/* RAC5 role
 * Symbol: func_1C50D8
 * Name: AdvanceOrStartInteraction
 * Kind: inferred
 * Subsystem: Actors / Movement
 * Confidence: medium
 * Behavior: Does nothing and returns 0 while the byte at state + 0xBE is
 *   set. When func_1C5888 reports something ahead within 0.5, it looks for a
 *   partner object with a fixed key within radius 1; a partner at nearly the
 *   same height has a counter lowered and mode 29 is started, otherwise mode 2
 *   is started, and 0 is returned. With a free path the object moves 0.025
 *   along its facing vector, func_1C6240 runs and 1 is returned.
 * Evidence: func_1C5888 casts along the object's direction and returns a
 *   distance or zero, func_1C5BA0 searches nearby objects for a matching key,
 *   and the position at 0x30 gains the scaled vector from 0x20. The meaning of
 *   modes 2 and 29 is still unknown.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1C6560
 */

/* LEVEL_04.REL:0x1C6560 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Cnt {
    char pad00[4];
    int n_04;
} Cnt;

typedef struct Part {
    char pad00[0x34];
    float y_34;
    char pad38[0x1C];
    Cnt *cnt_54;
} Part;

typedef struct Rec {
    char pad00[0xBE];
    unsigned char busy_BE;
} Rec;

typedef struct Obj {
    char pad00[0x20];
    Vec3 dir_20;
    float pad2C;
    Vec3 pos_30;
    char pad3C[0x1C];
    Rec *rec_58;
} Obj;

extern float func_1C5888(Obj *o, float distance);
extern Part *func_1C5BA0(Obj *o, unsigned int key, float radius, int nearest);
extern void func_1C5238(Obj *o, int a);
extern void func_1C6240(Obj *o);

static __inline__ void ScaleVec(Vec3 *out, Vec3 *in, float k)
{
    out->x = in->x * k;
    out->y = in->y * k;
    out->z = in->z * k;
}

static __inline__ void AddVec(Vec3 *a, Vec3 *b)
{
    a->x = a->x + b->x;
    a->y = a->y + b->y;
    a->z = a->z + b->z;
}

static __inline__ unsigned char IsNear(float a, float b, float limit)
{
    if (!(__builtin_fabsf(a - b) <= limit)) return 0;
    return 1;
}

int func_1C50D8(Obj *o)
{
    Vec3 d;
    Part *p;
    Cnt *c;

    if (o->rec_58->busy_BE == 0) {
        if (func_1C5888(o, 0.5f) != 0.0f) {
            p = func_1C5BA0(o, 0x4B929E8Fu, 1.0f, 0);
            if (p != 0 && IsNear(p->y_34, o->pos_30.y, 0.15f)) {
                c = p->cnt_54;
                if (c->n_04 != 0) {
                    c->n_04 = c->n_04 - 1;
                }
                func_1C5238(o, 0x1D);
            } else {
                func_1C5238(o, 2);
            }
            return 0;
        }
        ScaleVec(&d, &o->dir_20, (0.02500000223517418f * STEP));
        AddVec(&o->pos_30, &d);
        func_1C6240(o);
        return 1;
    }
    return 0;
}
