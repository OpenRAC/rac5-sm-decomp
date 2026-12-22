/* RAC5 role
 * Symbol: func_03A200
 * Name: ComputeStickDirection
 * Kind: descriptive
 * Subsystem: Player / Movement input
 * Confidence: high
 * Behavior: Turns two stick axes into a movement direction. It returns 0
 *   when both axes are zero or the stick length is under a dead zone of 0.1 to
 *   0.2 that depends on the actor's state. Otherwise it combines the actor's
 *   right and forward rows, removes the part along the up row, writes the unit
 *   vector and returns the stick length, limited to 1.
 * Evidence: The caller converts the pad axes and passes them here. In mode 3
 *   a stick length above the global D_001492E8 minus 0.5 counts as 1. The
 *   callers ignore the returned length; the meaning of the mode values is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x03A200, LEVEL_21.REL + 0x03A200; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x03A200 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 v;
    float w;
} Row;

typedef struct {
    char pad_000[0x80];
    Row right;
    Row up;
    Row forward;
    char pad_0B0[0x50];
    short state;
    char pad_102[0x36C - 0x102];
    int mode;
} Actor;

extern float D_001492E8;
extern float sqrtf(float x);

static __inline__ void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void SetScaled(Vec3 *out, const Vec3 *v, float s)
{
    Set(out, s * v->x, s * v->y, s * v->z);
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (length < 2.3841858e-07f)
        return;
    length = sqrtf(length);
    scale = 1.0f / length;
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void Flatten(Vec3 *v, const Vec3 *normal)
{
    Vec3 part;

    Scale(&part, normal, Dot(v, normal));
    Sub(v, v, &part);
}

float func_03A200(Actor *actor, Vec3 *out, float x, float y)
{
    Vec3 side;
    Vec3 ahead;
    float strength;
    float threshold;

    strength = 0.0f;
    if (x == 0.0f && y == 0.0f)
        return strength;
    strength = sqrtf(x * x + y * y);
    if (strength > 1.0f)
        strength = 1.0f;
    threshold = 0.15f;
    if (actor->state == 0)
        threshold = 0.2f;
    else if (actor->mode == 1 || actor->mode == 2)
        threshold = 0.1f;
    if (strength < threshold)
        return 0.0f;
    if (actor->mode == 3 && strength > D_001492E8 - 0.5f)
        strength = 1.0f;
    SetScaled(&side, &actor->right.v, x);
    Scale(&ahead, &actor->forward.v, y);
    Add(out, &side, &ahead);
    Flatten(out, &actor->up.v);
    Normalize(out);
    return strength;
}
