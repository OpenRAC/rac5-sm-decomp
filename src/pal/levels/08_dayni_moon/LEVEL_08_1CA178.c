/* RAC5 role
 * Symbol: func_1CA178
 * Name: RotateObjectAndCarryNearbyTargets
 * Kind: descriptive
 * Subsystem: Moving object / Carried targets
 * Confidence: high
 * Behavior: Turns the object by 0.2094 radians while keeping its position.
 *   Every listed target within 0.8 units on the ground plane is moved from the
 *   old transform of the object to the new one.
 * Evidence: func_137BB8 writes the inverse of the old rigid matrix before
 *   the rotation. Each target is then multiplied by that inverse and by the
 *   new matrix. The squared XZ distance is compared with 0.64.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1CB670
 */

/* LEVEL_08.REL:0x1CB670 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Mat {
    float m[16];
} Mat;

struct Rec58 {
    char pad00[8];
    float f08;
};

struct Obj {
    char pad00[0x30];
    float pos[3];
    char pad3C[0x1C];
    struct Rec58 *f58;
};

struct Tgt {
    char pad00[0x30];
    float x;
    float y;
    float z;
};

struct Slot {
    struct Tgt *t;
    int w04;
};

struct List {
    struct Slot slots[8];
    char pad40[4];
    unsigned char b44;
};

struct Other {
    char pad00[0x58];
    struct List *f58;
};

extern void func_137BB8(Mat *a0, struct Obj *a1, int a2);
extern void func_135110(struct Obj *matrix, float angle);
extern void func_1363B8(void *a, void *b, void *c);

static __inline__ void Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

void func_1CA178(struct Obj *o, struct Other *other)
{
    Mat a;
    float saved[3];
    Mat b;
    struct Rec58 *r = o->f58;
    float *pp;
    struct Tgt *t;
    float dx;
    float dz;
    unsigned int i;
    unsigned int n;

    func_137BB8(&a, o, 0);
    a.m[3] = 0.0f;
    a.m[15] = 1.0f;
    a.m[7] = 0.0f;
    a.m[11] = 0.0f;
    r->f08 = r->f08 + (0.20943953f * STEP);
    Copy3(saved, o->pos);
    func_135110(o, r->f08);
    Copy3(o->pos, saved);
    pp = o->pos;
    n = other->f58->b44;
    for (i = 0; i < n; i++) {
        t = other->f58->slots[i].t;
        dx = t->x - pp[0];
        dz = t->z - pp[2];
        if (dx * dx + dz * dz <= 0.64000005f) {
            func_1363B8(&b, t, &a);
            func_1363B8(t, &b, o);
        }
    }
}
