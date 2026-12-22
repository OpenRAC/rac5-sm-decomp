/* RAC5 role
 * Symbol: func_1A2EB0
 * Name: StepPathCamera
 * Kind: descriptive
 * Subsystem: Camera / Path playback
 * Confidence: medium
 * Behavior: Samples two key paths between the previous and the current key
 *   with a smooth step on the segment time. One path gives the object position
 *   and the other the point it looks at. The body rebuilds the unit forward,
 *   right and up vectors of the object from the direction between the two
 *   points, advances the time by the rate stored in the state and returns 1
 *   when the time has passed 1.
 * Evidence: D_0022CE08 is the fixed up vector of the first cross product.
 *   The two paths, the key index and the rate come from the state at 0x54.
 *   That the object is a camera is inferred from the look-at construction.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1A2EB0; one complete USA placement
 */

/* LEVEL_02.REL:0x1A2EB0 */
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
    Path *eye_00;
    Path *target_04;
    char pad_08[8];
    float time_10;
    float rate_14;
    char pad_18[4];
    unsigned char index_1C;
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
extern Vec3 D_0022CE08;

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

int func_1A2EB0(Obj *o)
{
    State *state = o->state_54;
    Vec3 target;
    Vec3 d;
    Path *path = state->target_04;
    int index = state->index_1C;
    Path *eye = state->eye_00;

    Sample(&target, path, index, state->time_10);
    Sample(&o->pos_30, eye, index, state->time_10);
    Sub(&d, &target, &o->pos_30);
    Normalize(&d);
    Copy(&o->dir_20, &d);
    Cross(&o->right_00, &D_0022CE08, &o->dir_20);
    Normalize(&o->right_00);
    Cross(&o->up_10, &o->dir_20, &o->right_00);
    Normalize(&o->up_10);
    state->time_10 += state->rate_14;
    return state->time_10 > 1.0f;
}
