/* RAC5 role
 * Symbol: func_174570
 * Name: UpdateSurfaceMover
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: high
 * Behavior: Moves one player along a surface for a frame. When there is
 *   input, the target speed is blended between a low and a high value and the
 *   target heading turns towards the input heading by a limited angle;
 *   otherwise the target speed is zero. Speed and heading follow their targets
 *   as damped springs. The transform is rebuilt from the heading in the
 *   surface basis, the lift value fades, gravity along the surface normal and
 *   sideways drag change the velocity, and the resulting step is added to the
 *   position and copied to the body.
 * Evidence: func_123AF8 and func_124B90 transform a vector by the surface
 *   basis and its inverse, and func_124EF8 builds the axes from the forward
 *   vector. Angles are wrapped to plus or minus pi. D_0039F1F8 is the drag
 *   factor used for the velocity part along the surface. The field names are
 *   derived from these uses.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x1758C0
 */

/* LEVEL_10.REL:0x1758C0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Row {
    Vec3 v;
    float w;
} Row;

typedef struct Transform {
    Row right;
    Row up;
    Row forward;
    Row pos;
} Transform;

typedef struct Matrix3 {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} Matrix3;

typedef struct Body {
    char pad000[0x1B4];
    Vec3 step;
} Body;

typedef struct Spring {
    float value;
    float rate;
    float target;
} Spring;

typedef struct Mover {
    Transform *transform;
    Body *body;
    Matrix3 basis;
    char pad2C[0x50];
    float input;
    char pad80[8];
    float input_heading;
    Spring speed;
    Spring heading;
    float speed_low;
    float speed_high;
    float speed_coupling;
    float speed_damping;
    float turn_limit;
    float heading_coupling;
    float heading_damping;
    Vec3 velocity;
    Vec3 step;
    float lift;
    float slide;
} Mover;

extern float D_0039F1F8;
extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_123AF8(Vec3 *out, Matrix3 *m, Vec3 *v);
extern void func_124B90(Vec3 *out, Matrix3 *m, Vec3 *v, int flag);
extern void func_124EF8(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *hint, Vec3 *other);

static inline float Wrap(float angle)
{
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    return angle;
}

static inline float Clamp(float x, float low, float high)
{
    float a = x + low + fabsf(low - x);
    float b = high + high;

    return (a + b - fabsf(b - a)) * 0.25f;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* Clamps to a range that is symmetric around zero. */
static inline float ClampBoth(float x, float limit)
{
    float a = x - limit + fabsf(limit + x);
    float b = limit + limit;

    return (a + b - fabsf(b - a)) * 0.25f;
}

static inline float Damp(float *rate, float delta, float coupling, float damping)
{
    float impulse = (*rate + delta * coupling) * damping;
    float step = impulse + delta * damping;

    *rate = impulse - step * coupling;
    return step;
}

static inline void DampValue(Spring *spring, float coupling, float damping)
{
    float target = spring->target;

    spring->value = Damp(&spring->rate, spring->value - target, coupling, damping) + target;
}

static inline void DampAngle(Spring *spring, float coupling, float damping)
{
    float target = spring->target;
    float *rate = &spring->rate;

    spring->value = Wrap(Damp(rate, Wrap(spring->value - target), coupling, damping) + target);
}

static inline void SetTargets(Mover *o, float low, float high, float limit)
{
    if (o->input > 0.0001f) {
        o->speed.target = (high - low) * o->input + low;
        o->heading.target = Wrap(o->heading.target + ClampBoth(Wrap(o->input_heading - o->heading.target), limit));
    } else {
        o->speed.target = 0.0f;
    }
}

void func_174570(Mover *o)
{
    Transform *transform;
    Vec3 local;
    Vec3 forward;
    Vec3 slide;
    float angle;
    float c;
    float s;
    float sq;
    float gravity;
    float fall;

    SetTargets(o, o->speed_low, o->speed_high, o->turn_limit);
    DampValue(&o->speed, o->speed_coupling, o->speed_damping);
    DampAngle(&o->heading, o->heading_coupling, o->heading_damping);
    angle = o->heading.value;
    c = cosf(angle);
    sq = 1.0f - c * c;
    s = sqrtf(sq);
    if (angle < 0.0f)
        s = -s;
    local.x = c;
    local.y = 0.0f;
    local.z = s;
    func_123AF8(&forward, &o->basis, &local);
    transform = o->transform;
    func_124EF8(&transform->right.v, &transform->up.v, &forward, &o->basis.up, &o->basis.right);
    Copy(&transform->forward.v, &forward);
    o->lift = Clamp(o->lift - 0.0016f, 0.0f, (0.04444445f * STEP * STEP));
    gravity = o->lift - (0.033333335f * STEP * STEP);
    AddScaled(&o->velocity, &o->velocity, &o->basis.up, gravity);
    fall = Dot(&o->velocity, &o->basis.up);
    if (fall < -2.0f)
        AddScaled(&o->velocity, &o->velocity, &o->basis.up, -fall < -2.0f ? 1.0f : 0.0f);
    func_124B90(&slide, &o->basis, &o->velocity, 0);
    sq = slide.x * slide.x + slide.z * slide.z;
    if (sq > 9.999999e-09f) {
        float length = Sqrt(sq);
        float rate = (o->slide + length * (0.5f * STEP)) * D_0039F1F8;
        float step = rate + length * D_0039F1F8;
        float scale = step / length;

        o->slide = rate - step * (0.5f * STEP);
        slide.x *= scale;
        slide.z *= scale;
    } else {
        slide.x = 0.0f;
        slide.z = 0.0f;
    }
    func_123AF8(&o->velocity, &o->basis, &slide);
    AddScaled(&o->step, &o->step, &o->transform->forward.v, o->speed.value);
    Add(&o->step, &o->step, &o->velocity);
    Add(&o->transform->pos.v, &o->transform->pos.v, &o->step);
    Copy(&o->body->step, &o->step);
}
