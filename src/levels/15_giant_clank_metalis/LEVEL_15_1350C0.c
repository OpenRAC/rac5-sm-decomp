/* RAC5 role
 * Symbol: func_1350C0
 * Name: FireGunShot
 * Kind: inferred
 * Subsystem: Giant Clank / Weapon
 * Confidence: medium
 * Behavior: Fires one shot from a muzzle position. It chooses a random
 *   direction in a narrow cone and turns it into world space, collects the
 *   items within 300 units along the aim line and drops those behind the plane
 *   through the muzzle. One of the rest, picked at random, becomes the target;
 *   without one the muzzle position is used. It then starts the camera and
 *   spark effects, draws the shot and, on every third call, plays a sound if
 *   the listener is in range.
 * Evidence: The caller LEVEL_15_1348C8 passes the two muzzle points at timed
 *   animation frames. func_133658 lists items along a swept sphere into
 *   D_002F3D20, func_12B2C0 starts a positional sound and D_00177D78 is the
 *   listener. That func_080C30 is a camera effect and the meaning of the plane
 *   record are not certain.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x1350C0, LEVEL_21.REL + 0x1350C0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x1350C0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 pos;
    Vec3 dir;
} Frame;

typedef struct {
    char pad_00[0x18];
    Vec3 normal;
    char pad_24[0x78 - 0x24];
} Hit;

typedef struct {
    Hit hits[2];
    char pad_F0[0x17C - 0xF0];
    Vec3 **items_17C;
} Collision;

typedef struct {
    char pad_00[0x9C];
    Frame frame_9C;
    char pad_CC[0x19C - 0xCC];
    char beam_19C[0x64];
    int delay_200;
} Shot;

typedef struct {
    char pad_00[4];
    int spark_04;
    char pad_08[0x20 - 8];
    float radius_20;
} Setup;

typedef struct {
    char pad_00[0x10];
    float range_10;
} Group;

typedef struct {
    char pad_00[8];
    float f_08;
    float f_0C;
    float f_10;
    char pad_14[0x28 - 0x14];
    float f_28;
} Sound;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
} Listener;

extern Setup D_00171C00;
extern Listener D_00177D78;
extern Shot D_002F4F88;
extern Collision D_002F3D20;
extern Group D_002F2FE0[];
extern Sound D_0015D5C8[];

extern float fabsf(float x);
extern int rand(void);
extern void func_0E6738(Vec3 *out, float a, float b, float c, float d);
extern void func_0EA938(Vec3 *out, Frame *frame, Vec3 *v);
extern int func_133658(Vec3 *start, Vec3 *dir, float length, float radius, unsigned int mask, unsigned int value);
extern void func_080C30(int a, float x, float y, float w);
extern void func_114BB0(unsigned int index, Vec3 *pos);
extern void func_121568(char *beam, Vec3 *from, Vec3 *dir, Vec3 *to);
extern void *func_12B2C0(int index, Group *group, Vec3 *pos, void **out, float f0, float f1, float f2, float f3);

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void RandomCone(Vec3 *out, float a, float b)
{
    float seed = (float)rand();
    float quotient = (float)(int)(seed * 7.826379e-06f);

    func_0E6738(out, a, b, seed, fabsf((seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f));
}

static __inline__ float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ void PlayNear(int index, Vec3 *pos)
{
    Listener *listener = &D_00177D78;
    Group *group = &D_002F2FE0[index];
    Sound *sound;

    if (group->range_10 < DistanceSquared(&listener->pos_30, pos))
        return;
    sound = &D_0015D5C8[index];
    func_12B2C0(index, group, pos, 0, sound->f_0C, sound->f_10, sound->f_28, sound->f_08);
}

void func_1350C0(Vec3 *pos)
{
    Vec3 cone;
    Vec3 dir;
    Vec3 target;
    Vec3 **points;
    Vec3 **it;
    Vec3 **end;
    int count;
    int delay;

    RandomCone(&cone, 0.97f, 1.0f);
    func_0EA938(&dir, &D_002F4F88.frame_9C, &cone);
    count = func_133658(&D_002F4F88.frame_9C.dir, &D_002F4F88.frame_9C.pos, 300.0f, D_00171C00.radius_20, 12, 12);
    points = D_002F3D20.items_17C;
    if (count > 0) {
        Hit *hit = &D_002F3D20.hits[1];
        float nx = hit->normal.x;
        float ny = hit->normal.y;
        float nz = hit->normal.z;
        float depth = pos->x * nx + pos->y * ny + pos->z * nz;

        end = points + count;
        it = points;
        do {
            if ((*it)->x * nx + (*it)->y * ny + (*it)->z * nz < depth) {
                end--;
                *it = *end;
            } else {
                it++;
            }
        } while (it != end);
        count = end - points;
    }
    if (count > 0)
        Copy(&target, points[(unsigned int)(rand() >> 17) % count]);
    else
        Copy(&target, pos);
    func_080C30(0, 2.8f, 0.0f, 0.1f);
    func_114BB0(D_00171C00.spark_04, pos);
    func_121568(D_002F4F88.beam_19C, pos, &dir, &target);
    delay = D_002F4F88.delay_200 - 1;
    if (delay >= 0) {
        D_002F4F88.delay_200 = delay;
    } else {
        PlayNear(4, pos);
        D_002F4F88.delay_200 = 2;
    }
}
