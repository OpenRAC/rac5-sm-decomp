/* RAC5 role
 * Symbol: func_03B208
 * Name: PushObjectFromContact
 * Kind: descriptive
 * Subsystem: Player / Collision response
 * Confidence: medium
 * Behavior: When bit 63 of the object flags is set and func_0030F0 allows
 *   it, asks func_002B98 for a contact point near the object position. The
 *   vector to that point is stripped of its part along the motion since the
 *   previous position, then shortened so that its length does not exceed the
 *   distance moved, with an upper limit of 0.2. The result is added to the
 *   position. The second parameter is not read.
 * Evidence: func_002B98 receives the radius, an output point and the
 *   position, and its result gates the correction. The limit is the smaller of
 *   the squared motion and 0.04. The caller passes 0.75 and 0.9. What the flag
 *   bit and func_0030F0 stand for is unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x03B208, LEVEL_21.REL + 0x03B208; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x03B208 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad0[0x30];
    Vec3 pos;
    char pad1[0x278 - 0x3C];
    Vec3 prev;
    char pad2[0x960 - 0x284];
    long flags;
} Obj;

extern float fabsf(float);
extern float sqrtf(float);
extern void func_02F6D8(Obj *o);
extern unsigned long func_0030F0(void);
extern int func_002B98(float radius, Vec3 *out, Vec3 *point);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Sub3(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Add3(Vec3 *d, Vec3 *a)
{
    d->x += a->x;
    d->y += a->y;
    d->z += a->z;
}

static __inline__ void Scale3(Vec3 *d, Vec3 *s, float k)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static __inline__ void ScaleBy(Vec3 *d, float k)
{
    d->x *= k;
    d->y *= k;
    d->z *= k;
}

static __inline__ float Dot3(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Reject(Vec3 *d, Vec3 *n, float k)
{
    d->x -= n->x * k;
    d->y -= n->y * k;
    d->z -= n->z * k;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

void func_03B208(Obj *o, float unused, float radius)
{
    Vec3 hit;
    Vec3 d;
    Vec3 move;
    Vec3 n;
    float len;
    float dot;
    float limit;
    float ratio;

    func_02F6D8(o);
    if (o->flags < 0 && func_0030F0() && func_002B98(radius, &hit, &o->pos)) {
        Sub3(&d, &hit, &o->pos);
        Sub3(&move, &o->pos, &o->prev);
        len = Dot3(&d, &d);
        if (len > 2.3841858e-7f) {
            Scale3(&n, &d, 1.0f / Sqrt(len));
            dot = Dot3(&move, &n);
            if (dot > 0.0f) {
                Reject(&d, &n, dot);
                len = Dot3(&d, &d);
            }
            limit = Min(Dot3(&move, &move), 0.2f * 0.2f);
            if (len > limit && len > 2.3841858e-7f) {
                ratio = limit / len;
                ScaleBy(&d, Sqrt(ratio));
            }
        }
        Add3(&o->pos, &d);
    }
}
