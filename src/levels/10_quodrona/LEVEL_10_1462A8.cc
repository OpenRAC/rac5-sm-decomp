/* RAC5 role
 * Symbol: func_1462A8
 * Name: UpdateBlasterCloneShot
 * Kind: descriptive
 * Subsystem: Weapons / Clone blaster shot
 * Confidence: high
 * Behavior: Per-frame update of a blaster shot fired by a clone. It ages the
 *   shot and removes it after its lifetime, moves it, and casts a ray over the
 *   way it went; on scenery it stops at 85 percent of the hit distance, on an
 *   object it calls the damage handler, and in both cases it shows an impact
 *   facing the shot. It then draws two, six or twelve trail puffs, more when
 *   the shot is new and seen from behind, and a beam from the old to the new
 *   position.
 * Evidence: The class callback table names this slot
 *   BlasterCloneShot::update; LEVEL_10_145E28 creates the shot with the same
 *   velocity and owner record, func_146E28 calls the damage handler of the
 *   target, func_0204E0 is the ray cast and func_01C048 finds an object near
 *   the way, func_0DC668 and func_0E4840 draw the trail and the beam.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1462A8; one complete USA placement
 */

/* LEVEL_10.REL:0x1462A8 */
extern "C" {
struct Vec3 {
    float x, y, z;
};

struct Vec4 {
    float x, y, z, w;
};

struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
};

struct Owner {
    char pad_00[0x64];
    unsigned int flags;
};

struct State {
    Vec3 velocity;
    Owner *owner;
};

struct Shot {
    char pad_00[0x30];
    Vec4 position;
    char pad_40[0x18];
    State *state;
    char pad_5C[0x14];
    float age;
};

struct Target;

struct Contact {
    Vec3 normal;
    float w;
    Target *object;
    int kind;
    char pad_18[8];
};

struct Path {
    Vec3 start;
    Vec3 end;
    Vec3 velocity;
};

struct Beam;

extern const Matrix D_00220D40;
extern const Vec4 D_00220DF8;
extern const Vec4 D_00220E08;
extern const Vec4 D_00225D88;
extern const unsigned int D_00225D98;
extern int D_0039ADF8;

extern int rand(void);
extern float sqrtf(float x);
extern void *memset(void *out, int value, unsigned int size);
extern const Matrix *func_000F68(void);
extern Target *func_01C048(const Vec3 *start, const Vec4 *direction, float length, int a, int b, int filter, int d);
extern int func_0204E0(float *distance, Contact *contact, const Vec3 *start, const Vec4 *direction, float length, unsigned int mask, unsigned int value, unsigned int reject);
extern float func_026708(void);
extern void func_071858(const Matrix *frame, void *kind, const unsigned int *color);
extern void func_07CCA0(Shot *shot, int notify);
extern void func_0DC668(int kind, const Vec4 *position, const Vec4 *drift, float speed, float size, unsigned int color, unsigned int end_color, float life, float delay, float growth, void *matrix, int mode, int tag);
extern Beam *func_0E4840(int group, const Vec4 *from, const Vec4 *to, const Vec4 *drift, float width, unsigned int start_color, unsigned int end_color, float life, int fade_start, int fade_end, int count, int kind, int flag, int first);
extern int func_146E28(Shot *shot, Target *target, const Vec4 *origin);
extern void func_1A8DE8(Owner *owner, int mask, int value);

#define SET_SCALED(out, scale, v) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it the code is 8 bytes longer */ \
        (out)->x = (scale) * (v)->x; \
        (out)->y = (scale) * (v)->y; \
        (out)->z = (scale) * (v)->z; \
    } while (0)

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomSpread(float range)
{
    return (float)rand() * 4.656612873077393e-10f * range - range * 0.5f;
}

static inline void Copy4(Vec4 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
    out->w = a->w;
}

static inline void Copy43(Vec3 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static inline void Copy3(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static inline void Copy34(Vec4 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static inline void Move(Vec4 *out, const Vec3 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

static inline void Move4(Vec4 *out, const Vec4 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

static inline void Add(Vec4 *out, const Vec4 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Scale(Vec4 *out, float scale, const Vec3 *a)
{
    out->x = scale * a->x;
    out->y = scale * a->y;
    out->z = scale * a->z;
}

static inline void Scale43(Vec3 *out, float scale, const Vec4 *a)
{
    out->x = scale * a->x;
    out->y = scale * a->y;
    out->z = scale * a->z;
}

static inline void Scale4(Vec4 *out, float scale, const Vec4 *a)
{
    out->x = scale * a->x;
    out->y = scale * a->y;
    out->z = scale * a->z;
}

static inline void Negate(Vec4 *out, const Vec3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    out->x = x;
    out->y = y;
    out->z = z;
    out->w = 0.0f;
}

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Normalize(Vec4 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (squared < 2.384185791015625e-07f)
        return;
    float inverse = 1.0f / Sqrt(squared);

    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static inline void NormalizeTo(Vec4 *out, const Vec3 *v)
{
    float squared = LengthSquared(v);

    if (squared < 2.384185791015625e-07f)
        return;
    float inverse = 1.0f / Sqrt(squared);

    SET_SCALED(out, inverse, v);
}

static inline const Matrix *GetCamera(void)
{
    return func_000F68() != 0 ? func_000F68() : &D_00220D40;
}

static inline void SetAxes(Matrix *frame)
{
    Cross(&frame->right, &D_00220E08, &frame->forward);
    Normalize(&frame->right);
    Cross(&frame->up, &frame->forward, &frame->right);
}

void func_1462A8(Shot *shot)
{
    State *state = shot->state;

    if (state->owner != 0 && (state->owner->flags & 6))
        state->owner = 0;

    float age = shot->age;

    shot->age = age + 1.0f;
    float lifetime = 30.0f / func_026708();

    if (shot->age >= lifetime) {
        func_07CCA0(shot, 1);
        return;
    }

    Vec4 previous;
    Vec4 next;
    Path path;
    Contact contact;
    Vec4 direction;
    float distance;

    Copy4(&previous, &shot->position);
    Move(&shot->position, &state->velocity);
    Copy4(&next, &shot->position);
    Copy43(&path.start, &previous);
    Copy43(&path.end, &shot->position);
    Copy3(&path.velocity, &state->velocity);
    const Matrix *camera = GetCamera();
    int stopped = 0;
    float length = Sqrt(LengthSquared(&path.velocity));

    Scale(&direction, 1.0f / length, &path.velocity);
    if (state->owner != 0)
        func_1A8DE8(state->owner, -1, 8);
    if (func_0204E0(&distance, &contact, &path.start, &direction, length, 0x28, 0, 0)) {
        Matrix frame;
        int result = -1;

        if (contact.kind != 2) {
            Scale43(&state->velocity, distance * 0.85f, &direction);
            Add(&shot->position, &previous, &state->velocity);
            Copy34(&frame.forward, &contact.normal);
        } else {
            result = func_146E28(shot, contact.object, &previous);
            Negate(&frame.forward, &state->velocity);
            Normalize(&frame.forward);
        }
        SetAxes(&frame);
        Copy4(&frame.position, &shot->position);
        stopped = 1;
        if (result != 4)
            func_071858(&frame, &D_0039ADF8, &D_00225D98);
    } else {
        Target *target = func_01C048(&path.start, &direction, length, 0x129, 0x101, 0xAE3E, 1);

        if (target != 0) {
            Matrix frame;
            int result = func_146E28(shot, target, &previous);

            Negate(&frame.forward, &state->velocity);
            Normalize(&frame.forward);
            SetAxes(&frame);
        Copy4(&frame.position, &shot->position);
            stopped = 1;
            if (result != 4)
                func_071858(&frame, &D_0039ADF8, &D_00225D98);
        }
    }
    if (state->owner != 0)
        func_1A8DE8(state->owner, -9, 0);
    {
        Vec4 heading = D_00225D88;
        Vec4 step;
        Vec4 offset;
        Vec4 drift;
        Vec4 point;
        unsigned int count;
        unsigned int i;

        NormalizeTo(&heading, &state->velocity);
        float facing = Dot(&heading, &camera->forward);

        if (age < 2.0f && facing < 0.7f)
            count = 12;
        else if (facing < 0.5f)
            count = 2;
        else
            count = 6;
        Scale(&step, 1.0f / count, &state->velocity);
        memset(&drift, 0, sizeof(drift));
        Copy4(&point, &previous);
        for (i = 0; i < count; i++) {
            func_0DC668(0, &point, &drift, 0.0f, i % 2 == 0 ? 0.2f : 0.3f, 0xFF4080FF, 0x204080, 0.25f, 0.0f, 0.3f, 0, 1, i % 2 == 0 ? 9 : 11);
            Scale4(&offset, RandomSpread(0.8f) + 1.0f, &step);
            Move4(&point, &offset);
        }
    }
    if (age == 0.0f)
        func_0E4840(0, &previous, &shot->position, &D_00220DF8, 0.1f, 0x4080FF, 0xFF4080FF, 7.0f, 0, 0, 1, 12, 0, 0);
    else
        func_0E4840(0, &previous, &shot->position, &D_00220DF8, 0.1f, 0xFF4080FF, 0xFF4080FF, 7.0f, 0, 0, 1, 12, 0, 0);
    if (stopped)
        func_07CCA0(shot, 1);
}

}
