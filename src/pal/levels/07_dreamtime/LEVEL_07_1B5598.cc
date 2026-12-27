/* RAC5 role
 * Symbol: func_1B5598
 * Name: UpdateRiotCar
 * Kind: descriptive
 * Subsystem: Moby classes / RiotCar
 * Confidence: high
 * Behavior: Runs one frame of a riot car according to its mode. Mode 0 puts
 *   it at the first path point and mode 1 turns it to its leader object and
 *   hides it. In mode 5 it waits for a volume, drives along the path with
 *   springs for heading and drift, then slides out while its animation plays
 *   and sets its attached objects free. In mode 6 it follows the leader
 *   object, sets the attached objects free when it arrives, and then follows
 *   its own path to the end. Two timers start an effect under the car while it
 *   is visible.
 * Evidence: The class table names this address the update slot of RiotCar,
 *   and the accepted activate function at 0x1B5260 sets up the same settings
 *   and state. func_1B7048 changes the mode, func_1B7348 places the car and
 *   its collision proxy, func_0166E0 and func_013878 turn the basis by
 *   springs, func_0150D8 and func_015568 step along the path. That bit 0x200
 *   of the flags means visible is inferred from its use here.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1B6A70
 */

/* LEVEL_07.REL:0x1B6A70 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

typedef struct {
    int w00;
    Vec4 *points;
} Path;

typedef struct Object Object;

struct TriggerVolume;

typedef struct {
    Object *attached[4];
    struct TriggerVolume *volume;
    Path *path;
    Object *leader;
    void *group;
    unsigned char counted;
} Setup;

typedef struct {
    char pad_00[0x18];
    Vec3 anchor;
    Vec3 offset;
    Vec3 goal;
    Vec3 turn_speed;
    Vec2 spin;
    Vec2 drift;
    Vec2 drift_speed;
    float speed;
    float first_timer;
    float second_timer;
    char *voice;
    unsigned char point;
    unsigned char group_index;
    unsigned char attached;
} State;

struct Object {
    Matrix matrix;
    char pad_40[5];
    unsigned char mode;
    unsigned char step;
    char pad_47[0x0D];
    Setup *setup;
    State *state;
    char pad_5C[8];
    int flags;
    char pad_68[8];
    float time;
};

typedef struct {
    char pad_000[0x334];
    Object *ride;
    char pad_338[0x960 - 0x338];
    unsigned long flags;
} Player;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

extern "C" {
extern float D_0020359C;
extern Sound *D_0021D8A0[2];
extern Vec3 D_0022CB78;
extern Vec3 D_0022CB88;
extern const SpringSettings D_0023C7F0;
extern const SpringSettings D_0023C800;
extern const SpringSettings D_0023C810;
extern char D_0023C840[];
extern char D_0023C860[];
extern char D_0023C870[];
extern Player D_0024AA40;
extern const float D_003ACBD0;
extern const float D_003ACBD4;

extern float fabsf(float x);
extern int rand(void);
extern float sqrtf(float x);
extern void func_013878(Matrix *matrix, float *speed_x, float *speed_z, Vec3 *target, const SpringSettings *setting);
extern int func_0150D8(Vec3 *goal, Path *path, unsigned char *point, int forward, int loop, int flag, float distance);
extern int func_015568(Vec3 *position, Vec3 *goal, Path *path, unsigned char *point, int forward, float *progress, float step, float reach);
extern void func_0166E0(Matrix *matrix, Vec3 *direction, Vec3 *speed, float *bank, float *bank_speed, const SpringSettings *setting, float scale);
extern void func_019C98(Object *object);
extern float *func_01AA20(void);
extern void func_07E7F0(Object *object, int notify);
extern float func_07EBE0(Object *object);
extern float func_07EC10(Object *object);
extern void func_07EE90(Object *object, unsigned int animation, float blend, int a, int b, float start);
extern void func_082B38(Object *object, Sound *sound, char **voice, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near_distance, float far_distance);
extern int func_086800(const struct TriggerVolume *volume, const float *point);
extern void func_108310(void *effect, Vec3 *direction, void *offset, Object *object);
extern void func_127588(Vec3 *out, Vec3 *in, Vec3 *axis, float angle);
extern void func_177AE0(void *group, int index);
extern void func_1B7048(Object *object, unsigned char mode);
extern void func_1B7348(Object *object);

static __inline__ const int &Min(const int &x, const int &y)
{
    return x < y ? x : y;
}

static __inline__ const float &MinFloat(const float &x, const float &y)
{
    return x < y ? x : y;
}

/* Moves a value towards a target by at most the given step. */
static __inline__ void Approach(float *value, const float *target, float step)
{
    *value += MinFloat(step, fabsf(*target - *value));
}

static __inline__ float Mix(float from, float to, float t)
{
    return t * (to - from) + from;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyPoint(Vec4 *out, const Vec4 *in)
{
    out->xyz.x = in->xyz.x;
    out->xyz.y = in->xyz.y;
    out->xyz.z = in->xyz.z;
    out->w = in->w;
}

static __inline__ void Negate(Vec3 *out, const Vec3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void Scale(Vec3 *out, float scale, const Vec3 *in)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ void Limit(Vec3 *v, float limit)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square > limit * limit) {
        scale = limit / Sqrt(square);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

/* Gives a vector the wanted length on the ground plane and returns the old one. */
static __inline__ float SetLengthFlat(Vec3 *v, float wanted)
{
    float scale = v->x * v->x + v->z * v->z;
    float length;

    if (scale < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(scale);
    scale = wanted / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return length;
}

static __inline__ void SubtractFlat(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ float DistanceSquaredFlat(const Vec3 *a, const Vec3 *b)
{
    float x = b->x - a->x;
    float z = b->z - a->z;

    return x * x + z * z;
}

static __inline__ void Flatten(Vec2 *out, const Vec3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void AddScaledFlat(Vec3 *out, const Vec2 *v, float scale)
{
    out->x += v->x * scale;
    out->z += v->z * scale;
}

static __inline__ void AddScaledPlane(Vec3 *out, const Vec3 *v, float scale)
{
    out->x += v->x * scale;
    out->z += v->z * scale;
}

/* Moves a point along a direction, but not past the goal. */
static __inline__ void Advance(Vec3 *position, const Vec3 *direction, const Vec3 *goal, float distance, float step, float climb)
{
    if (distance < step)
        step = distance;
    AddScaledPlane(position, direction, step);
    Approach(&position->y, &goal->y, direction->y * climb);
}

static __inline__ void Spring(float *value, float target, float *speed, float stiffness, float damping, float limit)
{
    int count = Min((int)(D_0020359C * 59.998802f), 2);

    if (count > 0) {
        do {
            *speed = (target - *value) * stiffness - *speed * damping;
            if (*speed > limit)
                *speed = limit;
            else if (*speed < -limit)
                *speed = -limit;
            *value += *speed;
        } while (--count);
    }
}

static __inline__ void SpringFlat(Vec2 *value, const Vec2 *target, Vec2 *speed, const SpringSettings *setting)
{
    Spring(&value->x, target->x, &speed->x, setting->stiffness, setting->damping, setting->limit);
    Spring(&value->z, target->z, &speed->z, setting->stiffness, setting->damping, setting->limit);
}

static __inline__ void SpringVector(Vec3 *value, const Vec3 *target, Vec3 *speed, const SpringSettings *setting)
{
    Spring(&value->x, target->x, &speed->x, setting->stiffness, setting->damping, setting->limit);
    Spring(&value->y, target->y, &speed->y, setting->stiffness, setting->damping, setting->limit);
    Spring(&value->z, target->z, &speed->z, setting->stiffness, setting->damping, setting->limit);
}

/* Builds the right and up axes for a unit forward axis. */
static __inline__ void BuildBasis(Matrix *matrix, const Vec3 *up)
{
    Cross(&matrix->right.xyz, up, &matrix->forward.xyz);
    matrix->right.w = 0.0f;
    Normalize(&matrix->right.xyz);
    Cross(&matrix->up.xyz, &matrix->forward.xyz, &matrix->right.xyz);
    matrix->up.w = 0.0f;
}

/* Turns a matrix so that its forward axis points at the target. */
static __inline__ void LookAt(Matrix *matrix, const Vec3 *target, const Vec3 *up)
{
    Subtract(&matrix->forward.xyz, target, &matrix->position.xyz);
    Normalize(&matrix->forward.xyz);
    matrix->forward.w = 0.0f;
    BuildBasis(matrix, up);
}

static __inline__ void Play(Object *object, Sound *sound, char **voice)
{
    if (sound != 0)
        func_082B38(object, sound, voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near_distance, sound->far_distance);
}

static __inline__ float RandomRange(float low, float high)
{
    return (float)rand() * 4.656612873077393e-10f * (high - low) + low;
}

/* Makes an attached object stand upright again. */
static __inline__ void Release(Object *object)
{
    object->flags &= ~0x10;
    Copy(&object->matrix.up.xyz, &D_0022CB88);
    Normalize(&object->matrix.forward.xyz);
    BuildBasis(&object->matrix, &object->matrix.up.xyz);
}

void func_1B5598(Object *object)
{
    State *state = object->state;
    Setup *setup = object->setup;

    if (object->mode == 0) {
        Copy(&state->goal, &setup->path->points[1].xyz);
        Copy(&state->anchor, &setup->path->points[0].xyz);
        Copy(&object->matrix.position.xyz, &state->anchor);
        LookAt(&object->matrix, &setup->path->points[1].xyz, &D_0022CB88);
        func_1B7048(object, 5);
    } else if (object->mode == 1) {
        Vec4 target;

        CopyPoint(&target, &setup->leader->matrix.position);
        target.xyz.y = object->matrix.position.xyz.y;
        LookAt(&object->matrix, &target.xyz, &D_0022CB88);
        func_1B7048(object, 6);
        object->flags |= 0x40020;
        for (unsigned int i = 0; i < 4; i++) {
            Object *attached = setup->attached[i];

            if (attached != 0)
                attached->flags |= 0x20;
        }
        if (setup->group == 0 && setup->volume == 0)
            object->flags |= 0x10;
    } else if (object->mode == 2) {
        func_1B7048(object, 4);
    } else if (object->mode == 4) {
        Player *player = &D_0024AA40;

        if (player->ride == object)
            player->flags |= 0x80000000000000UL;
        func_1B7348(object);
    } else if (object->mode == 5) {
        if (object->step == 0) {
            if (!func_086800(setup->volume, func_01AA20()))
                return;
            object->step = 1;
            Play(object, D_0021D8A0[0], &state->voice);
        } else if (object->step == 1) {
            Vec3 direction;
            Vec2 ahead;
            Vec3 step;

            if (DistanceSquaredFlat(&state->goal, &state->anchor) <= 100.0f
                && func_0150D8(&state->goal, setup->path, &state->point, 1, 0, 0, state->speed * 3.0f)) {
                state->spin.x = state->speed;
                object->step = 2;
                object->time = 0.0f;
                Copy(&state->turn_speed, &D_0022CB78);
                func_07EE90(object, 2, 0.125f, 0, 1, 0.0f);
                return;
            }
            SubtractFlat(&direction, &state->goal, &object->matrix.position.xyz);
            SetLengthFlat(&direction, 1.0f);
            direction.y = 0.0f;
            func_0166E0(&object->matrix, &direction, &state->turn_speed, &state->spin.x, &state->spin.z, &D_0023C7F0, 1.0f);
            Flatten(&ahead, &object->matrix.forward.xyz);
            SpringFlat(&state->drift, &ahead, &state->drift_speed, &D_0023C800);
            state->speed += (0.011111112311482429f * STEP * STEP);
            if (state->speed > STEP)
                state->speed = STEP;
            Scale(&step, state->speed, &object->matrix.forward.xyz);
            AddScaledFlat(&step, &state->drift, state->speed * 3.0f);
            Limit(&step, STEP);
            Add(&state->anchor, &step);
            func_1B7348(object);
        } else if (object->step == 2) {
            if (func_07EC10(object) >= func_07EBE0(object)) {
                for (unsigned int i = 0; i < 4; i++) {
                    Object *attached = setup->attached[i];

                    if (attached != 0) {
                        Release(attached);
                        setup->attached[i] = 0;
                    }
                }
                object->time += (1.0f / 25.0f);
                if (object->time >= 0.3499999940395355f) {
                    Play(object, D_0021D8A0[1], 0);
                    if (setup->counted != 0)
                        func_019C98(object);
                    func_1B7048(object, 4);
                }
                return;
            } else {
                Vec3 step;

                SpringVector(&object->matrix.up.xyz, &D_0022CB88, &state->turn_speed, &D_0023C7F0);
                state->speed *= D_003ACBD0;
                Scale(&step, state->speed, &object->matrix.forward.xyz);
                AddScaledFlat(&step, &state->drift, state->speed * 3.0f);
                Add(&state->anchor, &step);
                state->spin.x *= D_003ACBD4;
                func_127588(&object->matrix.forward.xyz, &object->matrix.forward.xyz, &D_0022CB88, state->spin.x * 0.20000000298023224f);
                Cross(&object->matrix.right.xyz, &object->matrix.up.xyz, &object->matrix.forward.xyz);
                Normalize(&object->matrix.right.xyz);
                Cross(&object->matrix.up.xyz, &object->matrix.forward.xyz, &object->matrix.right.xyz);
                func_1B7348(object);
            }
        }
    } else if (object->mode == 6) {
        Object *leader = setup->leader;
        Vec3 way;
        float distance;

        Subtract(&way, &leader->matrix.position.xyz, &state->anchor);
        distance = Normalize(&way);
        if (object->step == 0) {
            if (setup->volume == 0 || func_086800(setup->volume, func_01AA20())) {
                for (unsigned int i = 0; i < 4; i++) {
                    Object *attached = setup->attached[i];

                    if (attached != 0)
                        attached->flags &= ~0x20;
                }
                object->flags &= ~0x20;
                object->step = 1;
                Play(object, D_0021D8A0[0], &state->voice);
            }
        } else if (object->step == 1) {
            func_013878(&object->matrix, &state->spin.x, &state->spin.z, &leader->matrix.forward.xyz, &D_0023C810);
            AddScaled(&state->anchor, &way, (0.5f * STEP));
            if (distance <= 15.0f) {
                Flatten(&state->spin, &D_0022CB78);
                object->step = 2;
                object->time = 0.0f;
            }
        } else if (object->step == 2) {
            func_013878(&object->matrix, &state->spin.x, &state->spin.z, &leader->matrix.forward.xyz, &D_0023C810);
            Advance(&state->anchor, &way, &leader->matrix.position.xyz, distance, Mix((0.1666666716337204f * STEP), (0.5f * STEP), distance / 15.0f), (0.5f * STEP));
            if (distance <= 0.10000000149011612f) {
                for (unsigned int i = 0; i < 4; i++) {
                    Object *attached = setup->attached[i];

                    if (attached != 0)
                        Release(attached);
                }
                object->time = 0.0f;
                object->step = 3;
                state->attached = 0;
            }
        } else if (object->step == 3) {
            object->time += (1.0f / 25.0f);
            if (object->time >= 1.0f) {
                Copy(&state->goal, &setup->path->points[0].xyz);
                state->point = 1;
                object->step = 4;
            }
        } else {
            Vec3 direction;
            float height;

            Subtract(&direction, &state->goal, &object->matrix.position.xyz);
            Normalize(&direction);
            func_013878(&object->matrix, &state->spin.x, &state->spin.z, &direction, &D_0023C810);
            height = object->matrix.position.xyz.y;
            if (func_015568(&state->anchor, &state->goal, setup->path, &state->point, 1, 0, (0.5f * STEP), 1.2000000476837158f)) {
                if (setup->group != 0)
                    func_177AE0(setup->group, state->group_index);
                else
                    func_07E7F0(object, 1);
                return;
            }
            object->matrix.position.xyz.y = height;
        }
        func_1B7348(object);
    }

    state->first_timer -= (1.0f / 25.0f);
    state->second_timer -= (1.0f / 25.0f);
    if (object->flags & 0x200) {
        if (state->first_timer <= 0.0f) {
            Vec3 down;

            Negate(&down, &object->matrix.up.xyz);
            func_108310(D_0023C860, &down, D_0023C840, object);
            state->first_timer = RandomRange(0.0f, 0.0f);
        }
        if (state->second_timer <= 0.0f) {
            Vec3 down;

            Negate(&down, &object->matrix.up.xyz);
            func_108310(D_0023C870, &down, D_0023C840, object);
            state->second_timer = RandomRange(0.0f, 0.0f);
        }
    }
}
}
