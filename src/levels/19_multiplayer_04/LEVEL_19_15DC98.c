/* RAC5 role
 * Symbol: func_15DC98
 * Name: UpdateDroneMotionAndBeam
 * Kind: inferred
 * Subsystem: Multiplayer objects / Beam drone
 * Confidence: medium
 * Behavior: Moves a flying drone for one frame and updates its beam. In
 *   state 0 it turns toward the current path point and advances to the next
 *   one after passing it, in state 1 it turns toward a point above the chosen
 *   follower and slows down when it faces away, and in states 2 and 3 it eases
 *   to that point. It fades a glow value in and out, adds a light below the
 *   drone, and when a target is set it swings the aim point toward it, traces
 *   a ray, damages the object that was hit, starts the hit effect and sound,
 *   or stops them. Without a target the beam is released.
 * Evidence: The caller LEVEL_19:0x15D7E0 owns the same state, path and
 *   follower fields. func_07E3D0 adds a light, func_01F500 returns the
 *   distance and the object of a ray hit, func_0EC378 and func_0EC530 start
 *   and release the beam, and func_073660 and func_0737C8 start and stop a
 *   sound. That the object is a drone and that the callback of the hit object
 *   means damage is inferred.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x15DC98; one complete USA placement
 */

/* LEVEL_19.REL:0x15DC98 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[4];
    Vec4 *points;
    char pad08[0x14 - 8];
    unsigned short count;
} Path;

typedef struct {
    Vec4 position;
    char pad10[0x30];
} Follower;

typedef struct Object Object;

typedef struct {
    char pad00[0x20];
    void (*damage)(Object *object, int kind, int count, Vec4 *position, Vec4 *direction, Object *source, float amount);
} Class;

typedef struct {
    Path *path;
    Object *slots[11];
} Config;

typedef struct {
    char pad00[0x5C];
    Follower followers[10];
    char pad2DC[0x2EC - 0x2DC];
    char beam[0x348 - 0x2EC];
    Vec3 direction;
    Vec3 aim;
    Vec3 muzzle;
    Vec3 end;
    Object *target;
    void *sound;
    void *start_sound;
    char pad384[0x388 - 0x384];
    unsigned char firing;
    unsigned char point;
    unsigned char chosen;
    char pad38B;
    Vec3 hit_position;
    char pad398[0x3B0 - 0x398];
    float glow;
    float time;
} State;

struct Object {
    char pad00[0x30];
    Vec3 position;
    char pad3C[4];
    Class *type;
    char pad44;
    unsigned char state;
    unsigned char phase;
    char pad47[0x54 - 0x47];
    Config *config;
    State *data;
};

typedef struct {
    char pad00[0x10];
    Object *object;
    int kind;
    char pad18[8];
} Hit;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

typedef struct {
    float width;
    unsigned int color;
    float density;
    float f0C;
    float f10;
} BeamParams;

extern struct {
    void *type;
} D_001BF040;
extern struct {
    void *system;
} D_001BF044;
extern Sound *D_001BF04C;
extern Vec3 D_001D65E8;
extern BeamParams D_001D65F8;

extern float sqrtf(float x);
extern int func_01F500(float *distance, Hit *hit, const Vec3 *from, const Vec3 *direction, int mask, int a, int b, float length);
extern int func_0738D8(void *argument, void (*callback)(void *), unsigned int key);
extern void func_073660(Object *object, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0,
                        float volume, float pitch, float near_distance, float far_distance);
extern void func_0737C8(void *handle);
extern void func_07E3D0(const Vec3 *position, unsigned int color, float size);
extern void func_0E8B80(void *system, Vec3 *position, int count, float a, float b);
extern void func_0EC378(void *beam, void *type, Vec3 *from, Vec3 *to, BeamParams *params);
extern void func_0EC530(void *beam);
extern void func_104C00(Vec3 *result, Object *object, Vec3 *offset);
extern void func_15EDE8(void *object);

static __inline__ void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void MulAdd(Vec3 *d, const Vec3 *a, const Vec3 *b, float t)
{
    d->x = a->x + b->x * t;
    d->y = a->y + b->y * t;
    d->z = a->z + b->z * t;
}

static __inline__ void Copy(Vec3 *d, const Vec3 *a)
{
    d->x = a->x;
    d->y = a->y;
    d->z = a->z;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Normalize(Vec3 *v)
{
    float square = Dot(v, v);
    float length;
    float scale;

    if (square < 2.3841858e-07f)
        return 0.0f;

    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ unsigned char NormalizeSafe(Vec3 *v)
{
    float square = Dot(v, v);
    float length;
    float scale;

    if (square < 2.3841858e-07f)
        return 0;

    length = Sqrt(square);
    scale = 1.0f / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
    return 1;
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

static __inline__ float ClampValue(float value, float low, float high)
{
    return *Clamp(&value, &low, &high);
}

static __inline__ float ClampAt(const float *value, float low, float high)
{
    return *Clamp(value, &low, &high);
}

static __inline__ unsigned char Trace(float *distance, Hit *hit, const Vec3 *from, const Vec3 *direction, float length)
{
    return func_01F500(distance, hit, from, direction, 0x28, 0, 0, length);
}

static __inline__ int IsWaiting(const Object *o)
{
    return (unsigned int)(o->state - 2) < 2;
}

void func_15DC98(Object *o, float dt)
{
    Config *config = o->config;
    State *data = o->data;
    Vec3 offset;

    switch (o->state) {
    case 0:
        Sub(&offset, (Vec3 *)&config->path->points[data->point], &o->position);
        if (Dot(&offset, &data->direction) < 1.0f) {
            data->point++;
            if (data->point >= config->path->count)
                data->point = 0;
            Sub(&offset, (Vec3 *)&config->path->points[data->point], &o->position);
        }
        Normalize(&offset);
        Sub(&offset, &offset, &data->direction);
        MulAdd(&data->direction, &data->direction, &offset, dt * 3.0f);
        Normalize(&data->direction);
        MulAdd(&o->position, &o->position, &data->direction, dt * 10.0f);
        break;
    case 1: {
        float speed = 10.0f;

        Copy(&offset, (Vec3 *)&data->followers[data->chosen].position);
        offset.y += 8.0f;
        Sub(&offset, &offset, &o->position);
        if (o->phase == 0) {
            float cosine;

            Normalize(&offset);
            cosine = Dot(&offset, &data->direction);
            if (cosine > 0.7f)
                o->phase = 1;
            speed = ClampValue(speed * cosine, 0.0f, 10.0f);
        } else {
            if (Dot(&offset, &data->direction) < 1.0f)
                o->phase = 2;
            Normalize(&offset);
        }
        Sub(&offset, &offset, &data->direction);
        MulAdd(&data->direction, &data->direction, &offset, dt * 3.0f);
        Normalize(&data->direction);
        MulAdd(&o->position, &o->position, &data->direction, speed * dt);
        break;
    }
    case 2:
    case 3:
        Copy(&offset, (Vec3 *)&data->followers[data->chosen].position);
        offset.y += 8.0f;
        Sub(&offset, &offset, &o->position);
        MulAdd(&o->position, &o->position, &offset, dt * 0.1f);
        break;
    }
    if (IsWaiting(o))
        data->glow += dt;
    else
        data->glow -= dt;
    data->glow = ClampAt(&data->glow, 0.0f, 0.5f);
    Copy(&offset, &o->position);
    offset.y -= 5.0f;
    func_07E3D0(&offset, 0xFF45BB8D, 8.0f);
    func_0738D8(o, func_15EDE8, 1);
    if (data->target != 0) {
        Vec3 direction;
        Vec3 toward;
        Hit hit;
        float distance;

        func_104C00(&data->muzzle, o, &D_001D65E8);
        if (data->firing == 0) {
            func_104C00(&data->muzzle, o, &D_001D65E8);
            Copy(&data->aim, &data->target->position);
            Sub(&toward, &data->aim, &data->muzzle);
            toward.y = 0.0f;
            if (NormalizeSafe(&toward))
                MulAdd(&data->aim, &data->aim, &toward, -5.0f);
            Sub(&toward, &data->aim, &data->muzzle);
            MulAdd(&data->end, &data->muzzle, &toward, 1.25f);
            func_0EC378(data->beam, D_001BF040.type, &data->muzzle, &data->end, &D_001D65F8);
            data->firing = 1;
        } else {
            Sub(&direction, &data->target->position, &data->aim);
            MulAdd(&data->aim, &data->aim, &direction, dt * 3.5f);
        }
        Sub(&direction, &data->aim, &data->muzzle);
        Normalize(&direction);
        if (Trace(&distance, &hit, &data->muzzle, &direction, 30.0f)) {
            MulAdd(&data->end, &data->muzzle, &direction, distance);
            if (hit.kind == 2) {
                Object *object = hit.object;

                if (object->type->damage != 0) {
                    Vec4 position;
                    Vec4 force;

                    Copy((Vec3 *)&position, &data->end);
                    position.w = 1.0f;
                    Copy((Vec3 *)&force, &direction);
                    force.w = 1.0f;
                    object->type->damage(object, 1, 1, &position, &force, o, dt * 50.0f);
                }
            }
            Copy(&data->hit_position, &data->end);
            func_0E8B80(D_001BF044.system, &data->hit_position, 5, 0.0f, 0.0f);
            if (data->sound == 0) {
                Sound *sound = D_001BF04C;

                if (sound != 0)
                    func_073660(o, sound, &data->sound, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near_distance, sound->far_distance);
            }
        } else {
            MulAdd(&data->end, &data->muzzle, &direction, 30.0f);
            if (data->sound != 0) {
                func_0737C8(data->sound);
                data->sound = 0;
            }
        }
    } else if (data->firing != 0) {
        func_0EC530(data->beam);
        data->firing = 0;
    }
}
