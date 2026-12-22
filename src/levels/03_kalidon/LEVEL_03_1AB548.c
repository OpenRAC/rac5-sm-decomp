/* RAC5 role
 * Symbol: func_1AB548
 * Name: UpdatePodBomb
 * Kind: descriptive
 * Subsystem: Enemies / Bombs
 * Confidence: high
 * Behavior: Updates a pod bomb through four phases. It first prepares the
 *   timer, then moves smoothly from its start point to a point near the
 *   ground. It then rolls to its target with bounces, a rotation and a bounce
 *   sound. After the elapsed time reaches one it damages the local player and
 *   a second player within two units on the ground plane, places an effect,
 *   plays the explosion sound and removes the object.
 * Evidence: The class table names this function PODBomb::update. func_039E80
 *   is the damage call for the local player and func_01A218 the matching call
 *   for the second position from func_01A088, func_0807B0 starts a positional
 *   sound and func_07C468 tears down the object. The field names of the record
 *   at +0x58 come from their use here.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1AB548; one complete USA placement
 */

/* LEVEL_03.REL:0x1AB548 */
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long u64;

typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct { Vec4 rows[3]; } Matrix3;

typedef struct {
    Vec3 target;
    float *ground;
    Vec3 start;
    float speed;
    float current_speed;
    void *shadow;
    float x;
    float z;
    float spin;
    char effect[4];
} State;

typedef struct {
    Matrix matrix;
    char pad40[5];
    u8 phase;
    u8 bounces;
    char pad47[0x58 - 0x47];
    State *state;
    char pad5C[0x64 - 0x5C];
    u32 flags;
    char pad68[0x70 - 0x68];
    float time;
} Object;

typedef struct {
    char pad00[0x14];
    float ratios[4];
} Sound;

typedef struct {
    Matrix matrix;
    char pad040[0x960 - 0x40];
    u64 abilities;
} Player;

extern Player D_0024FFC0;
extern Sound *D_003B216C;
extern Sound *D_003B2168;
extern Sound *D_003B2160;
extern int D_003B20C0;
extern int D_00228130;

extern float sinf(float);
extern float fabsf(float);
extern void func_1ABFD8(Object *);
extern void func_0807B0(Object *, Sound *, void **, int, int, int, u8, int, float, float, float, float);
extern void func_078120(char *, int, Object *, int);
extern void func_1223D0(Matrix3 *, Matrix *, float);
extern void func_123BD8(Matrix *, Matrix *, Matrix3 *);
extern int func_039E80(float, int, int, const Vec4 *, const Vec4 *, Object *);
extern void func_01A088(Vec3 *);
extern int func_01A218(int, int, Vec4 *, Vec4 *, Object *, float, float);
extern void func_070FA8(Matrix *, int *, int *);
extern void func_193E90(void *, Vec4 *);
extern void func_07C468(Object *, int);

static inline float *MinRef(float *a, float *b)
{
    return *a < *b ? a : b;
}

static inline float Smooth(const float *a, const float *b, float t)
{
    float square;

    if (t <= 0.0001f)
        return *a;
    if (t >= 0.999f)
        return *b;
    square = t * t;
    return (*b - *a) * (square * -2.0f * t + square * 3.0f) + *a;
}

static inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static inline void SmoothVector(Vec4 *out, const Vec3 *a, const Vec3 *b, float t)
{
    out->x = Smooth(&a->x, &b->x, t);
    out->y = Smooth(&a->y, &b->y, t);
    out->z = Smooth(&a->z, &b->z, t);
}

static inline void Copy(Vec3 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void CopyMatrix(Matrix *out, const Matrix *m)
{
    out->forward.x = m->forward.x;
    out->forward.y = m->forward.y;
    out->forward.z = m->forward.z;
    out->forward.w = m->forward.w;
    out->right.x = m->right.x;
    out->right.y = m->right.y;
    out->right.z = m->right.z;
    out->right.w = m->right.w;
    out->up.x = m->up.x;
    out->up.y = m->up.y;
    out->up.z = m->up.z;
    out->up.w = m->up.w;
    out->position.x = m->position.x;
    out->position.y = m->position.y;
    out->position.z = m->position.z;
    out->position.w = m->position.w;
}

static inline void SetDistance(Vec3 *delta, const Vec4 *to)
{
    delta->x = to->x - delta->x;
    delta->z = to->z - delta->z;
}

static inline void Play(Object *object, Sound *sound)
{
    if (sound)
        func_0807B0(object, sound, 0, 0, 0, 0, 0, 1, sound->ratios[0], sound->ratios[1], sound->ratios[2], sound->ratios[3]);
}

void func_1AB548(Object *object, float elapsed)
{
    State *state = object->state;

    switch (object->phase) {
    case 0:
        object->phase = 1;
        object->flags |= 0x30;
        object->time = 0.0f;
        state->current_speed = 0.0f;
        break;
    case 1: {
        Vec3 to;
        float time = object->time + 0.06666667014360428f;
        float limit = 1.0f;
        float height;

        object->time = *MinRef(&time, &limit);
        height = *state->ground + 0.25f;
        func_1ABFD8(object);
        if (object->matrix.position.y <= height) {
            object->time = 0.0f;
            object->phase = 2;
            state->current_speed = state->speed;
        } else {
            to.x = state->x;
            to.z = state->z;
            to.y = Lerp(state->start.y, *state->ground, object->time);
            SmoothVector(&object->matrix.position, &state->start, &to, object->time);
        }
        break;
    }
    case 2:
        func_1ABFD8(object);
        object->time += 0.03333333507180214f;
        if (object->time > 1.0f) {
            Play(object, D_003B216C);
            func_078120(state->effect, 1, object, 1);
            object->time = 0.0f;
            object->phase = 3;
        } else {
            Matrix3 turn;
            float bounce;

            if (object->time >= object->bounces * 0.33f) {
                Play(object, D_003B2168);
                object->bounces++;
            }
            object->matrix.position.x = Smooth(&state->x, &state->target.x, object->time);
            object->matrix.position.z = Smooth(&state->z, &state->target.z, object->time);
            bounce = fabsf(sinf(object->time * 9.42477798461914f) * 0.5f);
            object->matrix.position.y = *state->ground + bounce;
            func_1223D0(&turn, &object->matrix, state->spin);
            func_123BD8(&object->matrix, &object->matrix, &turn);
        }
        break;
    case 3:
        func_1ABFD8(object);
        object->time += elapsed;
        if (object->time >= 1.0f) {
            Player *player = &D_0024FFC0;
            Vec3 delta;
            Matrix place;

            object->phase = 4;
            Copy(&delta, &player->matrix.position);
            SetDistance(&delta, &object->matrix.position);
            if (delta.x * delta.x + delta.z * delta.z <= 4.0f)
                func_039E80(1.0f, 0, 1, &object->matrix.position, &object->matrix.forward, object);
            if (!(player->abilities & 0x40000000000UL)) {
                func_01A088(&delta);
                SetDistance(&delta, &object->matrix.position);
                if (delta.x * delta.x + delta.z * delta.z <= 4.0f)
                    func_01A218(0, 1, &object->matrix.position, &object->matrix.forward, object, 1.0f, 0.0f);
            }
            CopyMatrix(&place, &object->matrix);
            place.position.y += 0.25f;
            func_070FA8(&place, &D_003B20C0, &D_00228130);
            Play(object, D_003B2160);
            func_193E90(state->shadow, &object->matrix.position);
            func_07C468(object, 1);
        }
        object->matrix.position.y = *state->ground + 0.25f;
        break;
    }
}
