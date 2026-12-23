/* RAC5 role
 * Symbol: func_107050
 * Name: StartStraightLaunch
 * Kind: descriptive
 * Subsystem: Moby / Launcher state
 * Confidence: high
 * Behavior: Starts a launch along the line between two stored points. It
 *   computes the direction, with a fallback axis for a zero length, asks
 *   func_0E5AD8 for the timing of the distance and stores the rates and easing
 *   terms, builds the start matrix, copies the start position, aims the
 *   object, starts the particle ring and plays animation range 0x3C.
 * Evidence: Speed and acceleration are the floats at +0x0C and +0x10 of the
 *   config record, as in the accepted beam setup next to it; func_104608 is
 *   the accepted aim function and func_104B30 receives a range mask with two
 *   bounds. Installed through a pointer table; the state name is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x107050, LEVEL_21.REL + 0x107050; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x107050 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} Mat3;

typedef struct {
    char pad_00[0xC];
    float speed_0C;
    float acceleration_10;
    float pitch_14;
    char pad_18[0x110 - 0x18];
    char preset_110[4];
} Config;

typedef struct {
    char pad_00[0xC];
    float progress_0C;
    float step_10;
    float ease_14;
    float inverse_ease_18;
    float inverse_rest_1C;
    Vec3 path_20;
    unsigned char done_2C;
    char pad_2D[3];
    float offset_30;
    float scale_34;
    char pad_38[4];
    Mat3 rotation_3C;
    Vec3 position_60;
    char pad_6C[0x12C - 0x6C];
    char ring_12C[0x23C - 0x12C];
    Vec3 start_23C;
    Vec3 end_248;
    char pad_254[0x430 - 0x254];
    Config *config_430;
    char pad_434[0x57C - 0x434];
    float spin_57C;
} Launch;

extern Mat3 D_002F3D68;

extern float sqrtf(float x);
extern void func_0E5AD8(float *ramp, float *time, float *ease, float distance, float speed, float acceleration);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);
extern void func_0E96C8(Mat3 *dst, Mat3 *src);
extern void func_104608(float yaw, float yaw_limit, float pitch_limit, Launch *o, Vec3 *dir);
extern void func_1048B0(Launch *o);
extern int *func_0FCE60(char *ring, void (*callback)(void *out, void *entry, float scale));
extern void func_0FD520(int *entry, char *preset);
extern void func_0FD598(void *out, void *entry, float scale);
extern void func_104B30(Launch *o, int mask, float start, float end);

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

static __inline__ void Scale(Vec3 *d, float s, Vec3 *v)
{
    d->x = s * v->x;
    d->y = s * v->y;
    d->z = s * v->z;
}

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Normalize(Vec3 *d, Vec3 *v, Vec3 *fallback)
{
    float sq;
    float inv;

    sq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (sq < 2.3841858e-07f) {
        Copy(d, fallback);
    } else {
        inv = 1.0f / sqrtf(sq);
        Scale(d, inv, v);
    }
}

static __inline__ void MakeRotation(Mat3 *m, Vec3 *dir, Mat3 *axes)
{
    func_0EB9C8(&m->right, &m->up, dir, &axes->up, &axes->right);
}

void func_107050(Launch *o)
{
    Config *config;
    Vec3 path;
    Vec3 dir;
    Mat3 m;
    float ramp;
    float time;
    float ease;
    float step;
    float part;
    float scale;
    float offset;
    float speed;
    float acceleration;
    float distance;
    Mat3 *axes = &D_002F3D68;

    config = o->config_430;
    Sub(&path, &o->end_248, &o->start_23C);
    Normalize(&dir, &path, &axes->forward);
    speed = config->speed_0C;
    acceleration = config->acceleration_10;
    distance = Length(&path);
    func_0E5AD8(&ramp, &time, &ease, distance, speed, acceleration);
    step = 1.0f / time;
    part = ramp * step;
    scale = 1.0f / (1.0f - part);
    offset = -part * scale;
    MakeRotation(&m, &dir, axes);
    Copy(&m.forward, &dir);
    o->inverse_ease_18 = 1.0f / ease;
    o->step_10 = step;
    o->progress_0C = 0.0f;
    o->ease_14 = ease;
    o->inverse_rest_1C = 1.0f / (2.0f - ease);
    o->path_20 = path;
    o->offset_30 = offset;
    o->scale_34 = scale;
    o->done_2C = 0;
    func_0E96C8(&o->rotation_3C, &m);
    Copy(&o->position_60, &o->start_23C);
    func_104608(0.0f, 3.1415927f, config->pitch_14, o, &dir);
    func_1048B0(o);
    func_0FD520(func_0FCE60(o->ring_12C, func_0FD598), config->preset_110);
    func_104B30(o, 0x3C, 0.0f, 1.0f);
    o->spin_57C = 1.0f;
}
