/* RAC5 role
 * Symbol: func_1A3720
 * Name: PushTargetAway
 * Kind: inferred
 * Subsystem: Level objects / Contact response
 * Confidence: medium
 * Behavior: Reads the target's horizontal velocity through its host's method
 *   table and the unit direction from this object to the target. The push
 *   strength is twice the approach speed along that direction, limited to
 *   between 0.1333 and 0.6667. Asks the host to move the target by that vector
 *   and starts the shared effect D_00221FF4 on this object. Targets whose type
 *   key is 0x139B87AC are ignored; the result is always 0.
 * Evidence: The approach term is the negated dot product of the unit
 *   velocity and the unit direction, clamped to 0..1 and multiplied by the
 *   speed. func_083E30 receives this object and the effect record with its
 *   four floats. Slot 0x0C as velocity and slot 0x04 as move are inferred from
 *   their arguments.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1A4B80
 */

/* LEVEL_04.REL:0x1A4B80 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern float sqrtf(float x);

typedef struct Info {
    char pad_00[0x24];
    unsigned int key_24;
} Info;

typedef struct Target {
    char pad_00[0x30];
    float x;
    char pad_34[4];
    float z;
    char pad_3C[4];
    Info *info;
} Target;

struct Vec2;
typedef struct Host Host;

typedef struct Vt {
    char pad_00[4];
    void (*move_04)(Target *t, void *self, struct Vec2 *d, int arg, int zero);
    char pad_08[4];
    void (*heading_0C)(Target *t, struct Vec2 *out);
} Vt;

struct Host {
    Target *target;
    Vt *vt;
};

typedef struct Marker {
    char pad_00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Marker;

extern Marker *D_00221FF4;
extern void func_083E30(void *self, Marker *m, int a2, int a3, int t0, int t1, int t2, int t3, float f0, float f1, float f2, float f3);

typedef struct Vec2 {
    float x, z;
} Vec2;

static __inline__ float *ClampP(float *x, float *lo, float *hi)
{
    if (*x < *lo) {
        return lo;
    }
    if (*hi < *x) {
        return hi;
    }
    return x;
}

static __inline__ float Clamp(float x, float lo, float hi)
{
    return *ClampP(&x, &lo, &hi);
}

static __inline__ float Normalize(Vec2 *v)
{
    float one = 1.0f;
    float d = v->x * v->x + v->z * v->z;
    float len;

    if (d < 2.3841858e-07f) {
        return 0.0f;
    }
    len = sqrtf(d);
    d = one / len;
    v->x = d * v->x;
    v->z = d * v->z;
    return len;
}

static __inline__ float Dot(Vec2 *a, Vec2 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ void Scale(Vec2 *v, float k)
{
    v->x = v->x * k;
    v->z = v->z * k;
}

static __inline__ void Spawn(void *a, Marker *rec)
{
    if (rec != 0)
        func_083E30(a, rec, 0, 0, 0, 0, 0, 1, rec->f14, rec->f18, rec->f1C, rec->f20);
}

int func_1A3720(Target *self, Host *host, int unused2, int unused3, int arg)
{
    Target *t;
    Vec2 v;
    Vec2 d;
    float speed;
    float k;

    t = host->target;
    if (t->info->key_24 == 0x139B87ACU) {
        return 0;
    }
    host->vt->heading_0C(t, &v);
    speed = Normalize(&v);
    d.x = t->x - self->x;
    d.z = t->z - self->z;
    Normalize(&d);
    k = Clamp(Clamp(-Dot(&v, &d), 0.0f, 1.0f) * 2.0f * speed, 0.16f, (0.6666667f * STEP));
    Scale(&d, k);
    host->vt->move_04(t, self, &d, arg, 0);
    Spawn(self, D_00221FF4);
    return 0;
}
