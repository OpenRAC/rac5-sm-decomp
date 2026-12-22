/* RAC5 role
 * Symbol: func_037740
 * Name: MoveThrownObject
 * Kind: inferred
 * Subsystem: Moby / Bouncing motion
 * Confidence: medium
 * Behavior: Moves an object by its velocity for one frame and sweeps the
 *   path through the world. On a nearly level floor it places the object at
 *   the hit point, resets its velocity, turns it upright, plays a sound and
 *   returns 1, unless the hit object refuses the contact, in which case it
 *   reacts to the hit and returns 0. On any other hit against the motion it
 *   bounces and returns 2, otherwise it returns 0; in those cases it applies
 *   gravity and updates the collision proxy.
 * Evidence: func_037ED8 is the segment sweep, func_0380B8 the bounce
 *   response that plays the sound D_0024A5E0, and func_09BC40 inserts the
 *   proxy into the table D_00246BF8 as in the other proxy updates. The floor
 *   test compares the normal with 0.9 and stores the constant vectors
 *   D_0022CDF8 and D_0022CE08 as velocity and up axis. The purpose of
 *   func_038218 is read from its use only.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x037740; one complete USA placement
 */

/* LEVEL_02.REL:0x037740 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Proxy {
    struct Proxy *next;
    char pad_04[0xB];
    unsigned char far;
    struct Actor *owner;
    struct Proxy *prev;
} Proxy;

typedef struct {
    char pad_00[4];
    Proxy proxy;
    char pad_1C[0x10];
    float position[3];
    float velocity[3];
} Motion;

typedef struct {
    Vec4 normal;
    int object;
    int kind;
} Hit;

typedef struct {
    char pad_00[0xC];
    int option0C;
    int option10;
    int option14;
    char pad_18[0x1C];
} ModelEntry;

typedef struct {
    char pad_00[4];
    ModelEntry *entries;
    char pad_08[0x37];
    unsigned char mode;
} Model;

typedef struct Actor {
    float right[3];
    float pad_0C;
    float up[3];
    float pad_1C;
    float forward[3];
    float pad_2C;
    float position[3];
    float pad_3C;
    Model *model;
    unsigned char model_index;
    char pad_45[0x13];
    Motion *motion;
    char pad_5C[8];
    unsigned int flags;
} Actor;

typedef struct {
    char pad_00[0x14];
    float volume_ratio;
    float pitch_ratio;
    float distance_ratio;
    float falloff_ratio;
} Sound;

typedef struct {
    char pad_00[0x68];
} Pool;

extern float D_0022CDF8[3];
extern float D_0022CE08[3];
extern Sound *D_0024A5E0;
extern Pool D_00246BF8[];

extern float sqrtf(float x);
extern void func_037E50(Actor *actor, float *position, float *out);
extern int func_037ED8(Actor *actor, Motion *motion, float *from, float *to, float *point, Hit *hit);
extern int func_038218(int object, void *a, void *b);
extern void func_0380B8(Actor *actor, Motion *motion, Hit *hit, float *point, float *to, float *from, int rest);
extern int func_038330(Actor *actor, Motion *motion);
extern void func_038800(Actor *actor, Motion *motion);
extern void func_0872A0(Actor *actor, Sound *sound, void *handle, int loop, int flags, int position_flags, int priority, int active,
                        float volume_ratio, float pitch_ratio, float distance_ratio, float falloff_ratio);
extern int func_088610(Vec4 *min, Vec4 *max, Actor *actor);
extern void func_09BC40(Pool *pool, Proxy *proxy, Vec4 *min, Vec4 *max, unsigned int flags);

static __inline__ void Copy3(float *d, const float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ void Add3(float *d, const float *a, const float *b)
{
    d[0] = a[0] + b[0];
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
}

static __inline__ float Dot3(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static __inline__ void Cross3(float *d, const float *a, const float *b)
{
    d[0] = a[1] * b[2] - a[2] * b[1];
    d[1] = a[2] * b[0] - a[0] * b[2];
    d[2] = a[0] * b[1] - a[1] * b[0];
}

static __inline__ void Normalize3(float *v)
{
    float square = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];

    if (!(square < 2.384185791015625e-07f)) {
        float length = sqrtf(square);
        float inverse = 1.0f / length;

        v[0] *= inverse;
        v[1] *= inverse;
        v[2] *= inverse;
    }
}

static __inline__ unsigned int ProxyFlags(Actor *o)
{
    Model *model = o->model;
    ModelEntry *entry = &model->entries[o->model_index];
    unsigned int base = o->flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int fl = base | 0x81;

    if (entry->option0C == 0)
        fl = alt;
    if (entry->option10 != 0)
        fl |= 0x100;
    if (entry->option14 != 0)
        fl |= 0x200;
    if (model->mode == 1)
        fl |= 0x800;
    if ((o->flags >> 3) & 1)
        fl |= 0x400;
    return fl;
}

static __inline__ int IsFar(const Vec4 *a, const Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Unlink(Proxy *proxy)
{
    if (proxy->prev != 0) {
        proxy->prev->next = proxy->next;
        if (proxy->next != 0)
            proxy->next->prev = proxy->prev;
        proxy->prev = 0;
    }
}

static __inline__ void InsertProxy(Proxy *proxy, Vec4 *min, Vec4 *max, int far, unsigned int flags)
{
    Unlink(proxy);
    proxy->far = far;
    func_09BC40(&D_00246BF8[far], proxy, min, max, flags);
}

static __inline__ void UpdateProxy(Proxy *proxy, unsigned int flags)
{
    Vec4 min;
    Vec4 max;

    if (func_088610(&min, &max, proxy->owner) != 0)
        InsertProxy(proxy, &min, &max, IsFar(&min, &max), flags);
    else
        Unlink(proxy);
}

int func_037740(Actor *actor, void *a, void *b, int *object)
{
    Motion *motion = actor->motion;
    Hit hit;
    float point[4];
    float to[4];
    float from[4];
    int result = 0;

    func_037E50(actor, motion->position, from);
    Add3(motion->position, motion->position, motion->velocity);
    func_037E50(actor, motion->position, to);
    if (func_037ED8(actor, motion, from, to, point, &hit)) {
        if (object != 0 && hit.kind == 2)
            *object = hit.object;
        if (hit.normal.y >= 0.8999999761581421f) {
            if (hit.kind == 2 && func_038218(hit.object, a, b) == 0) {
                func_0380B8(actor, motion, &hit, point, to, from, 1);
                motion->position[0] = to[0];
                motion->position[2] = to[2];
                func_038330(actor, motion);
                return 0;
            }
            Copy3(actor->position, point);
            Copy3(motion->velocity, D_0022CDF8);
            Copy3(actor->up, D_0022CE08);
            Cross3(actor->forward, actor->right, actor->up);
            Normalize3(actor->forward);
            Cross3(actor->right, actor->up, actor->forward);
            if (D_0024A5E0 != 0) {
                func_0872A0(actor, D_0024A5E0, 0, 0, 0, 0, 0, 1, D_0024A5E0->volume_ratio, D_0024A5E0->pitch_ratio,
                            D_0024A5E0->distance_ratio, D_0024A5E0->falloff_ratio);
            }
            func_038800(actor, motion);
            return 1;
        }
        if (Dot3(&hit.normal.x, motion->velocity) < 0.0f) {
            func_0380B8(actor, motion, &hit, point, to, from, 0);
            result = 2;
        }
    }
    motion->position[0] = to[0];
    motion->position[2] = to[2];
    if (func_038330(actor, motion) == 0)
        Copy3(actor->position, motion->position);
    motion->velocity[1] -= 0.010888890363276005f;
    UpdateProxy(&motion->proxy, ProxyFlags(actor) | 0x10);
    return result;
}
