/* RAC5 role
 * Symbol: func_15B0A0
 * Name: CreatePlacedPart
 * Kind: descriptive
 * Subsystem: Medical Outpost / Composite object
 * Confidence: medium
 * Behavior: Creates one part of a composite object. It copies the transform
 *   of the configuration, normalizes the forward axis and rebuilds the other
 *   two axes at right angles. The position is moved half a unit forward and by
 *   two offsets of the placement along the base axes, and the right and up
 *   axes are scaled. The new object is created there with three values of the
 *   configuration and appended to the list in the parent's state.
 * Evidence: func_16A4F8 looks up class 0x6DE6BC38 and creates an object from
 *   its first argument. LEVEL_05 0x15AD38 calls this function either seven
 *   times with consecutive 16-byte placements from one table or once with a
 *   single placement. What the parts represent is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x15B0A0; one complete USA placement
 */

/* LEVEL_05.REL:0x15B0A0 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Matrix;

typedef struct Object Object;

typedef struct {
    Matrix *transform;
    int key;
    int variant;
    char pad0C[8];
    int slot;
} Config;

typedef struct {
    Object *parts[7];
    int count;
} State;

typedef struct {
    char pad00[0x54];
    Config *config;
    State *state;
} Parent;

typedef struct {
    float offset_right;
    float offset_up;
    float scale_right;
    float scale_up;
} Placement;

extern float sqrtf(float x);
extern Object *func_16A4F8(Matrix *transform, int key, int variant, int slot);

static __inline__ void CopyMatrix(Matrix *out, Matrix *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ float LengthSquared3(Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Scale3(Vec4 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void Normalize3(Vec4 *v)
{
    float squared = LengthSquared3(v);

    if (!(squared < 2.384185791015625e-7f))
        Scale3(v, 1.0f / sqrtf(squared));
}

static __inline__ void Cross3(Vec4 *out, Vec4 *a, Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void AddScaled3(Vec4 *v, Vec4 *d, float s)
{
    v->x += d->x * s;
    v->y += d->y * s;
    v->z += d->z * s;
}

static __inline__ void Orthonormalize(Matrix *m)
{
    Normalize3(&m->forward);
    Cross3(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    Normalize3(&m->right);
    Cross3(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

void func_15B0A0(Parent *parent, Placement *placement)
{
    Config *config = parent->config;
    State *state = parent->state;
    Matrix *base = config->transform;
    Matrix m;

    CopyMatrix(&m, base);
    Orthonormalize(&m);
    AddScaled3(&m.pos, &m.forward, 0.5f);
    AddScaled3(&m.pos, &base->right, placement->offset_right);
    AddScaled3(&m.pos, &base->up, placement->offset_up);
    Scale3(&m.right, placement->scale_right);
    Scale3(&m.up, placement->scale_up);
    state->parts[state->count] = func_16A4F8(&m, config->key, config->variant, config->slot);
    state->count++;
}
