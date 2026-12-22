/* RAC5 role
 * Symbol: func_16B2F0
 * Name: SelectNextObjectState
 * Kind: descriptive
 * Subsystem: Moby / State machine
 * Confidence: high
 * Behavior: Chooses the next state of an object. Some states have a fixed
 *   successor and a flag can hold the current state. Otherwise it measures the
 *   distance and the facing between the object and a tracked position, updates
 *   the state byte of the current route slot, and reduces both to a choice of
 *   zero, one or two. The three groups of states then map that choice to a
 *   follow-up state, partly after asking whether all slots up to the target
 *   are set.
 * Evidence: func_01AC80 returns a position vector, func_16BE48 updates and
 *   returns the slot state, and func_16B230 reports whether the table slots
 *   between the current and the target index are set. LEVEL_02_169C78 uses the
 *   result as the next state. The class of the object is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16B2F0; one complete USA placement
 */

/* LEVEL_02.REL:0x16B2F0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad0[0x10];
    void *p10;
    char pad1[0x1C - 0x14];
    int v1C;
    char pad2[0x58 - 0x20];
    unsigned char b58;
    unsigned char b59;
} Sub_t;

typedef struct {
    char pad0[0x20];
    Vec3 dir;
    float padw;
    Vec3 pos;
    char pad1[0x45 - 0x3C];
    unsigned char kind;
    char pad2[0x54 - 0x46];
    Sub_t *sub;
} Obj;

extern float sqrtf(float x);
extern void func_01AC80(Vec4 *out);
extern int func_16BE48(void *p, int b);
extern int func_16B230(Obj *o);
extern int func_16BAF0(void *p);

static __inline__ void Sub(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(Vec3 *v, float k)
{
    v->x = v->x * k;
    v->y = v->y * k;
    v->z = v->z * k;
}

int func_16B2F0(Obj *o)
{
    Sub_t *s = o->sub;
    Vec4 c;
    Vec3 d;
    float len;
    int near;
    int r;
    int a;

    if (o->kind == 0x16)
        return 3;
    if (o->kind == 0x14)
        return 0x15;
    if (o->kind == 0x10)
        return s->v1C == 0 ? 6 : 0x11;
    if (o->kind == 0xB)
        return s->v1C == 0 ? 6 : 0xC;
    if (o->kind == 6)
        return 7;
    if (o->kind == 0x17)
        return 0x18;
    if (s->b59 & 4)
        return o->kind;
    func_01AC80(&c);
    Sub(&d, (Vec3 *)&c, &o->pos);
    len = Length(&d);
    Scale(&d, 1.0f / len);
    near = 0.8f <= Dot(&d, &o->dir);
    r = func_16BE48(s->p10, s->b58);
    a = 0;
    if (r != 1 && near) {
        if (len <= 1.5f)
            a = 2;
        else
            a = r != 2;
    }
    if (o->kind >= 6 && o->kind <= 8) {
        if (a == 1 || a == 2)
            return 8;
        if (a != 0)
            return 0;
        return func_16B230(o) == 0 ? 8 : 7;
    }
    if (o->kind >= 0xB && o->kind <= 0xD) {
        if (a == 2)
            return 0xD;
        if (a != 0 && a != 1)
            return 0;
        return func_16B230(o) == 0 ? 6 : 0xC;
    }
    if (o->kind >= 0x10 && o->kind <= 0x12) {
        if (a == 2)
            return 0x12;
        if (a != 0 && a != 1)
            return 0;
        return func_16B230(o) == 0 ? 6 : 0x11;
    }
    if (o->kind != 1)
        return 0;
    return func_16BAF0(s->p10);
}
