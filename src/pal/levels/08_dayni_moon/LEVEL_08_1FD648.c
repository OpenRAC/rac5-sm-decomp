/* RAC5 role
 * Symbol: func_1FD648
 * Name: VehicleMissile_Update
 * Kind: descriptive
 * Subsystem: Moby / VehicleMissile
 * Confidence: high
 * Behavior: Runs one frame of a missile fired by a vehicle. The missile is
 *   removed when its owner is no longer active. It turns its heading in the
 *   ground plane toward its target, tests the path of this frame against the
 *   world, emits a flame and a smoke trail at fixed rates, and moves forward
 *   by its speed. It explodes when the path is blocked, when a member of the
 *   vehicle group is within reach, or when its timer runs out: the blast
 *   effect, the area damage and a sound are started and the missile is
 *   removed.
 * Evidence: The module names this callback VehicleMissile::update;
 *   func_0138E0 steps the two swing rates of the heading, func_021658 is the
 *   mesh contact query, func_111698 and func_0EC588 emit particles for the two
 *   handles, func_1FA090 tests the group members, and func_1FA180 applies the
 *   area damage. The meaning of the fourth word of the missile record is
 *   unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1FEBA0
 */

/* LEVEL_08.REL:0x1FEBA0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Object Object;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    Object *owner;
    Object *target;
    Object *excluded;
    char pad0C[4];
    float swing_x;
    float swing_z;
    float flame_phase;
    float smoke_phase;
    float speed;
} Missile;

struct Object {
    Matrix matrix;
    char pad40[6];
    unsigned char active;
    char pad47[0x11];
    void *data;
    char pad5C[0x14];
    float timer;
};

typedef struct {
    float f[8];
} Contact;

typedef struct {
    Vec3 axis[3];
    Vec3 position;
    float spread;
    float offset;
    float scale;
    char *preset;
    Vec3 acceleration;
} Spray;

typedef struct {
    Matrix *matrix;
    float angle;
    char *colors;
} Smoke;

typedef struct {
    int list;
    int flags;
} System;

typedef struct {
    char pad00[0x14];
    float volume;
    float min;
    float max;
    float pitch;
} Sound;

extern int D_00252864;
extern int D_00252868;
extern float D_00277F08[];
extern char D_003EAD10[];
extern char D_003EAD48[];

extern float floorf(float x);
extern float sqrtf(float x);
extern void func_0138E0(Object *object, float *swing_x, float *swing_z, Vec3 *direction, float *settings);
extern int func_021658(float distance, float *output, Contact *contact, const Vec4 *origin, const Vec4 *direction,
                       unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);
extern Sound *func_024AB8(int index);
extern void func_0845F8(Object *object, int notify);
extern void func_088940(Object *object, Sound *sound, void **handle, int loop, int a, int b, int priority, int c,
                        float f0, float f1, float f2, float f3);
extern void func_0EC588(System *system, Smoke *smoke, int count, float first, float interval);
extern void func_0FB378(unsigned int index, Vec4 *position);
extern void func_111698(int effect, Spray *spray, int count, float first, float interval);
extern int func_1FA090(Object *owner, Object *excluded, Vec4 *position, float radius);
extern int func_1FA180(Object *owner, Object *excluded, Vec4 *center, Object *source, float radius, float strength, float amount, Vec4 *direction);

static __inline__ void Copy3(Vec3 *out, Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Copy4(Vec4 *out, Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void SetPosition(Vec4 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(Vec3 *out, Vec4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Scale(Vec3 *out, Vec4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void AddScaled(Vec3 *out, Vec4 *a, Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ float Normalize2(Vec3 *v)
{
    float sq = v->x * v->x + v->z * v->z;
    float one = 1.0f;
    float s;
    float r;

    if (sq < 2.3841858e-07f) {
        r = 0.0f;
    } else {
        s = sqrtf(sq);
        sq = one / s;
        v->x = sq * v->x;
        v->z = sq * v->z;
        r = s;
    }
    return r;
}

static __inline__ void Turn(Object *object, Missile *missile)
{
    Vec4 *position = &object->matrix.position;
    Vec3 direction;
    Object *target;

    direction.y = 0.0f;
    target = missile->target;
    direction.x = target->matrix.position.x - position->x;
    direction.z = target->matrix.position.z - position->z;
    Normalize2(&direction);
    func_0138E0(object, &missile->swing_x, &missile->swing_z, &direction, D_00277F08);
}

static __inline__ void StreamFlame(int effect, Spray *spray, float *phase, float rate)
{
    float interval = rate == 0.0f ? 0.0f : 1.0f / rate;
    float before = *phase;
    float total = before + rate;
    float whole = floorf(total);

    if (whole > 0.0f) {
        func_111698(effect, spray, (int)whole, (1.0f - before) * interval, interval);
        *phase = total - whole;
    } else {
        *phase = total;
    }
}

static __inline__ void StreamSmoke(int list, Smoke *smoke, float *phase, float rate)
{
    float interval = rate == 0.0f ? 0.0f : 1.0f / rate;
    float before = *phase;
    float total = before + rate;
    float whole = floorf(total);

    if (whole > 0.0f) {
        System system;

        system.list = list;
        system.flags = 0;
        func_0EC588(&system, smoke, (int)whole, (1.0f - before) * interval, interval);
        *phase = total - whole;
    } else {
        *phase = total;
    }
}

static __inline__ void StartSound(Object *object, Sound *sound)
{
    if (sound != 0)
        func_088940(object, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->min, sound->max, sound->pitch);
}

static __inline__ void Explode(Object *object)
{
    Missile *missile;

    func_0FB378(4, &object->matrix.position);
    missile = object->data;
    func_1FA180(missile->owner, missile->excluded, &object->matrix.position, object, 1.5f, 2.0f, (0.6666667f * STEP), &object->matrix.forward);
    StartSound(object, func_024AB8(0));
    func_0845F8(object, 1);
}

void func_1FD648(Object *object)
{
    Missile *missile = object->data;

    if (!((Object *)missile->owner->data)->active) {
        func_0845F8(object, 1);
        return;
    }
    if (missile->target)
        Turn(object, missile);
    {
        Contact contact;
        float distance;
        Spray spray;
        Matrix matrix;
        Smoke smoke;

        if (func_021658(missile->speed, &distance, &contact, &object->matrix.position, &object->matrix.forward, 0x28, 0, 0)) {
            Explode(object);
            return;
        }
        Scale(&spray.acceleration, &object->matrix.forward, missile->speed);
        spray.spread = 0.9238795f;
        AddScaled(&spray.position, &object->matrix.position, &object->matrix.forward, -0.5f);
        Negate(&spray.axis[2], &object->matrix.forward);
        Copy3(&spray.axis[0], &object->matrix.right);
        Copy3(&spray.axis[1], &object->matrix.up);
        spray.offset = 0.0f;
        spray.preset = D_003EAD10;
        spray.scale = 0.0f;
        StreamFlame(D_00252864, &spray, &missile->flame_phase, 4.0f);

        Copy4(&matrix.forward, &object->matrix.up);
        Copy4(&matrix.right, &object->matrix.right);
        matrix.up.w = 0.0f;
        matrix.position.w = 1.0f;
        Negate((Vec3 *)&matrix.up, &object->matrix.forward);
        SetPosition(&matrix.position, &spray.position);
        smoke.matrix = &matrix;
        smoke.colors = D_003EAD48;
        smoke.angle = 0.3926991f;
        StreamSmoke(D_00252868, &smoke, &missile->smoke_phase, 4.0f);
    }
    AddScaled((Vec3 *)&object->matrix.position, &object->matrix.position, &object->matrix.forward, missile->speed);
    if (func_1FA090(missile->owner, missile->excluded, &object->matrix.position, 1.0f)) {
        Explode(object);
        return;
    }
    object->timer -= 1.0f;
    if (object->timer <= 0.0f)
        Explode(object);
}
