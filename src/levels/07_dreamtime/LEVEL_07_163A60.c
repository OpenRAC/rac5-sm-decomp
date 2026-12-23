/* RAC5 role
 * Symbol: func_163A60
 * Name: CutCamera::update
 * Kind: inferred
 * Subsystem: Camera / Cutscene
 * Confidence: high
 * Behavior: Updates a cutscene camera. While idle it starts when the player
 *   enters its volume. While running it first blends from the current view to
 *   its own, then moves behind a lead point that runs along the path at the
 *   speed stored in the points, and turns to look at its target. It ends after
 *   its time, or at the end of the path when the whole path is wanted.
 * Evidence: The class table gives the name CutCamera::update. func_086800
 *   tests the volume with the position from func_01AA20, func_164590 starts
 *   the camera and func_1649A0 ends it, func_001088 installs func_001370 as
 *   the camera update, and func_003450 returns the current view. The axes are
 *   rebuilt from the forward vector and the up vector D_0022CB88.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x163A60; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x163A60 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Matrix;

typedef struct TriggerVolume TriggerVolume;

typedef struct PathPoint {
    Vec3 pos;
    float *speed;
} PathPoint;

typedef struct Path {
    char pad00[4];
    PathPoint *points;
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct Config {
    float duration;
    TriggerVolume *volume;
    Path *path;
    Matrix *target;
    Vec3 lead;
    char pad1C;
    unsigned char whole_path;
    char pad1E;
    unsigned char point;
} Config;

typedef struct State {
    Vec3 forward;
    Vec3 pos;
    float blend_step;
    unsigned char pending;
} State;

typedef struct Camera {
    Matrix matrix;
    char pad40[5];
    unsigned char active;
    unsigned char blending;
    char pad47[0xD];
    Config *config;
    State *state;
    char pad5C[0x14];
    float timer;
} Camera;

extern const Vec4 D_0022CB88;

extern float sqrtf(float x);
extern void func_001088(int slot, void *(*update)(float *scale, float *angle, int system, void *data), Camera *camera);
extern void *func_001370(float *scale, float *angle, int system, void *data);
extern Matrix *func_003450(void);
extern void *func_01AA20(void);
extern int func_086800(const TriggerVolume *volume, const float *point);
extern void func_164590(Camera *camera);
extern void func_1649A0(Camera *camera);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Sub(Vec3 *o, const Vec3 *a, const Vec4 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static inline void Sub4(Vec4 *o, const Vec4 *a, const Vec4 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static inline void Move(Vec4 *o, const Vec3 *step)
{
    o->x += step->x;
    o->y += step->y;
    o->z += step->z;
}

static inline void Move3(Vec3 *o, const Vec3 *step)
{
    o->x += step->x;
    o->y += step->y;
    o->z += step->z;
}

static inline void Scale(Vec3 *o, float k, const Vec3 *v)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void SetLength(Vec3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (!(square < 2.3841858e-7f)) {
        k = length / Sqrt(square);
        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

static inline void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (!(square < 2.3841858e-7f)) {
        k = 1.0f / Sqrt(square);
        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

static inline void Cross(Vec4 *o, const Vec4 *a, const Vec4 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static inline float Smooth(const float *a, const float *b, float t)
{
    if (t <= 0.0001f)
        return *a;
    if (t >= 0.999f)
        return *b;
    return (*b - *a) * (t * t * -2.0f * t + t * t * 3.0f) + *a;
}

static inline void SmoothVector(Vec4 *o, const Vec4 *a, const Vec3 *b, float t)
{
    o->x = Smooth(&a->x, &b->x, t);
    o->y = Smooth(&a->y, &b->y, t);
    o->z = Smooth(&a->z, &b->z, t);
}

static inline void SetAxes(Matrix *m, const Vec4 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

static inline void LookAt(Matrix *m, const Vec4 *target, const Vec4 *up)
{
    Sub4(&m->forward, target, &m->pos);
    Normalize(&m->forward);
    m->forward.w = 0.0f;
    SetAxes(m, up);
}

void func_163A60(Camera *o)
{
    Config *config = o->config;
    State *state = o->state;

    if (o->active == 0) {
        TriggerVolume *volume = config->volume;

        if (volume != 0 && func_086800(volume, func_01AA20()))
            func_164590(o);
    } else if (o->active == 1) {
        if (state->pending) {
            func_001088(0, func_001370, o);
            state->pending = 0;
        }
        if (o->blending == 1) {
            Matrix *view;

            o->timer += state->blend_step;
            if (o->timer > 1.0f)
                o->timer = 1.0f;
            view = func_003450();
            SmoothVector(&o->matrix.forward, &view->forward, &state->forward, o->timer);
            Normalize(&o->matrix.forward);
            SmoothVector(&o->matrix.pos, &view->pos, &state->pos, o->timer);
            SetAxes(&o->matrix, &D_0022CB88);
            if (!(o->timer >= 1.0f))
                return;
            o->blending = 0;
        }
        o->timer += 0.033333335f;
        if (!config->whole_path && o->timer >= config->duration) {
            func_1649A0(o);
            return;
        }
        if (config->path != 0) {
            Path *path = config->path;

            if (config->point < path->count - 1) {
                Vec3 delta;
                Vec3 step;
                float speed;
                PathPoint *ahead = &path->points[config->point + 1];
                PathPoint *point;

                Sub(&delta, &ahead->pos, &o->matrix.pos);
                if (Dot(&delta, &delta) <= 0.1f) {
                    config->point++;
                    if (config->point >= path->count)
                        return;
                }
                point = &path->points[config->point];
                speed = 1.0f;
                if (point->speed != 0)
                    speed = *point->speed;
                speed *= 0.033333335f;
                Sub(&step, &config->lead, &o->matrix.pos);
                SetLength(&step, speed);
                Move(&o->matrix.pos, &step);
                speed *= 1.2f;
                Scale(&step, speed / Sqrt(Dot(&delta, &delta)), &delta);
                Move3(&config->lead, &step);
            } else if (config->whole_path) {
                func_1649A0(o);
                return;
            }
        }
        if (config->target != 0) {
            LookAt(&o->matrix, &config->target->pos, &D_0022CB88);
        }
    }
}
