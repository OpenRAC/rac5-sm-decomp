/* RAC5 role
 * Symbol: func_198B60
 * Name: BounceOffSurfaceNormal
 * Kind: descriptive
 * Subsystem: Moby / Physics bounce
 * Confidence: high
 * Behavior: On the first call for a state it runs the contact notification
 *   and, when the shared record D_0024D8E0 is set, starts the animation that
 *   record describes. Every call removes the velocity component along the
 *   surface normal, rescales the remaining velocity to 0.7 of its length but
 *   at least one thirtieth, adds back the normal multiplied by half the
 *   removed component but at least one thirtieth, and marks the state as
 *   handled.
 * Evidence: func_034E50 receives the object and the contact argument, and
 *   func_083E30 receives the object, the record and four floats of that
 *   record. The velocity is read and written at +0x38 of the state and the
 *   handled flag is the byte at +0x50. The owner class is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x198B60; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x198B60 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x14];
    float a_14;
    float b_18;
    float c_1C;
    float d_20;
} Listener;

typedef struct {
    char pad_00[0x38];
    Vec3 vel_38;
    char pad_44[0xC];
    unsigned char done_50;
} State;

extern Listener *D_0024D8E0;

extern float sqrtf(float x);
extern void func_034E50(void *obj, void *arg, void *);
extern void func_083E30(void *obj, Listener *l, float a, float b, float c, float d, int e, int f, int g, int h, int i, int j);

static __inline__ float *MaxP(float *a, float *b)
{
    return (*b < *a) ? a : b;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void AddScaled(Vec3 *d, Vec3 *s, float k)
{
    d->x = d->x + s->x * k;
    d->y = d->y + s->y * k;
    d->z = d->z + s->z * k;
}

static __inline__ void Scale(Vec3 *d, float k)
{
    d->x = d->x * k;
    d->y = d->y * k;
    d->z = d->z * k;
}

static __inline__ float Normalize(Vec3 *v)
{
    float len2 = Dot(v, v);
    float len;

    if (len2 < 2.3841858e-07f)
        return 0.0f;
    len = sqrtf(len2);
    Scale(v, 1.0f / len);
    return len;
}

void func_198B60(void *obj, State *st, Vec3 *n, void *arg, void *to, void *from)
{
    float dot;
    float len;
    float s;

    if (st->done_50 == 0) {
        ((void (*)(void *obj, void *arg))func_034E50)(obj, arg);
        if (D_0024D8E0 != 0) {
            func_083E30(obj, D_0024D8E0, D_0024D8E0->a_14, D_0024D8E0->b_18, D_0024D8E0->c_1C, D_0024D8E0->d_20, 0, 0, 0, 0, 0, 1);
        }
    }
    dot = Dot(n, &st->vel_38);
    AddScaled(&st->vel_38, n, -dot);
    len = Normalize(&st->vel_38);
    {
        float lo, a, lo2, b;
        lo = 0.033333335f;
        a = len * 0.7f;
        s = *MaxP(&lo, &a);
        Scale(&st->vel_38, s);
        lo2 = 0.033333335f;
        b = -dot * 0.5f;
        AddScaled(&st->vel_38, n, *MaxP(&lo2, &b));
    }
    st->done_50 = 1;
}
