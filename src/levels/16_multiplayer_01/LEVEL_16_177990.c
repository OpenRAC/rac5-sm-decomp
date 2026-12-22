/* RAC5 role
 * Symbol: func_177990
 * Name: UpdatePathCamera
 * Kind: descriptive
 * Subsystem: Camera / Key paths
 * Confidence: medium
 * Behavior: Samples two key paths between the previous and the current key
 *   with a smoothstep curve: one gives the object's position, the other the
 *   point it looks at. It rebuilds the object's three axes from that direction
 *   and a fixed up vector, advances the segment time by one sixtieth of a
 *   second and returns 1 when the time passes 1.
 * Evidence: Both paths are arrays of 16-byte points indexed by the byte at
 *   offset 0x25 of the state, and the interpolation is 3t^2 - 2t^3 with end
 *   clamps. LEVEL_02 0x1A2EB0 and 0x166620 contain the same path sampling
 *   code. The up vector is the data at D_001CCD48; that the object is a camera
 *   is inferred from the look-at computation.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x177990; one complete USA placement
 */

/* LEVEL_16.REL:0x177990 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 pos_00;
    float pad_0C;
} Key;

typedef struct {
    int count_00;
    Key *keys_04;
} Path;

typedef struct {
    char pad_00[0x10];
    Path *eye_10;
    Path *target_14;
    char pad_18[0xD];
    unsigned char index_25;
    char pad_26[2];
    float time_28;
} State;

typedef struct {
    Vec3 right_00;
    float pad_0C;
    Vec3 up_10;
    float pad_1C;
    Vec3 dir_20;
    float pad_2C;
    Vec3 pos_30;
    char pad_3C[0x18];
    State *state_54;
} Obj;

extern float sqrtf(float x);
extern Vec3 D_001CCD48;

static __inline__ float SmoothStep(float *a, float *b, float t)
{
    float s;

    if (t <= 0.0001f) {
        return *a;
    }
    if (t >= 0.99900001f) {
        return *b;
    }
    s = t * t;
    return (*b - *a) * (s * -2.0f * t + s * 3.0f) + *a;
}

static __inline__ void Interpolate(Vec3 *d, Vec3 *a, Vec3 *b, float t)
{
    d->x = SmoothStep(&a->x, &b->x, t);
    d->y = SmoothStep(&a->y, &b->y, t);
    d->z = SmoothStep(&a->z, &b->z, t);
}

static __inline__ void Sample(Vec3 *d, Path *path, int index, float t)
{
    Interpolate(d, &path->keys_04[index - 1].pos_00, &path->keys_04[index].pos_00, t);
}

static __inline__ void Sub(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Copy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float s = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(s < 2.3841858e-07f)) {
        float length = sqrtf(s);
        float k = 1.0f / length;

        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

static __inline__ void Cross(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

int func_177990(Obj *o)
{
    State *state = o->state_54;
    Vec3 target;
    Vec3 d;
    Path *path = state->target_14;
    int index = state->index_25;
    Path *eye = state->eye_10;

    Sample(&target, path, index, state->time_28);
    Sample(&o->pos_30, eye, index, state->time_28);
    Sub(&d, &target, &o->pos_30);
    Normalize(&d);
    Copy(&o->dir_20, &d);
    Cross(&o->right_00, &D_001CCD48, &o->dir_20);
    Normalize(&o->right_00);
    Cross(&o->up_10, &o->dir_20, &o->right_00);
    state->time_28 += 0.016666668f;
    return state->time_28 > 1.0f;
}
