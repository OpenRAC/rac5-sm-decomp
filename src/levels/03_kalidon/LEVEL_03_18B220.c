/* RAC5 role
 * Symbol: func_18B220
 * Name: PickClearPosition
 * Kind: descriptive
 * Subsystem: Actors / Position search
 * Confidence: medium
 * Behavior: Asks for a candidate position up to ten times and stops at the
 *   first one that the query accepts. Each candidate takes the height of the
 *   object, is copied to the output, and is tested with a vertical segment 10
 *   units high and a radius of 10. The last candidate stays in the output even
 *   when none was accepted.
 * Evidence: func_084D48 fills the candidate from the record at 0x54 of the
 *   object, and func_10FA38 returns -1 when nothing blocks the segment. The
 *   meaning of the two zero query fields is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x18B220; one complete USA placement
 */

/* LEVEL_03.REL:0x18B220 */
typedef struct Vec { float x, y, z; } Vec;
typedef struct Q { int a; float b; int c; } Q;
typedef struct T {
    Vec p0;
    Vec p1;
    Q q;
} T;
typedef struct In { char pad[4]; void *f4; } In;
typedef struct Obj { char pad0[0x34]; float f34; char pad1[0x54 - 0x38]; In *p54; } Obj;
extern void func_084D48(void *a, Vec *out);
extern int func_10FA38(T *t, int x);
static __inline__ void CopyVec(Vec *d, Vec *a)
{
    d->x = a->x;
    d->y = a->y;
    d->z = a->z;
}

static __inline__ void InitQ(Q *q, float b)
{
    q->a = 0;
    q->b = b;
    q->c = 0;
}

void func_18B220(Obj *self, Vec *out)
{
    T t;
    In *in = self->p54;
    unsigned i;

    for (i = 0; i < 10; i++) {
        func_084D48(in->f4, &t.p0);
        t.p0.y = self->f34;
        t.p1.x = t.p0.x;
        t.p1.y = t.p0.y + 10.0f;
        t.p1.z = t.p0.z;
        InitQ(&t.q, 10.0f);
        CopyVec(out, &t.p0);
        if (func_10FA38(&t, 0) == -1)
            return;
    }
}
