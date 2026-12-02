/* LEVEL_15/21:0x1350C0 chooses an impulse point, emits effects, and updates a sound timer. */

/* USA LEVEL_15 and LEVEL_21, pinned with -mno-check-zero-division.
 * 836 of 808 linked bytes in length, 150 differing words.
 * First differing word at body offset 0x0.
 * Reopen when further source evidence is available. Recover the point-list and effect-parameter lifetimes around random sampling and list compaction.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axes[3], position;
} Transform;

typedef struct {
    char pad00[0x78];
    Transform world;
    char padA8[0xD4];
    Vec3 **points;
} PointPool;

typedef struct {
    char pad00[4];
    unsigned int particleId;
    char pad08[0x18];
    float spread;
} Settings;

typedef struct {
    char pad00[0x200];
    int soundTimer;
} Ship;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Listener;

typedef struct {
    char pad00[0x10];
    float distanceSquared;
} SoundObject;

typedef struct {
    char pad00[8];
    float factor, pitch, volume;
    char pad14[0x14];
    float range;
} SoundPreset;

typedef struct Voice Voice;
typedef struct Impulse Impulse;

extern Transform D_002F5024;
extern Impulse D_002F5124;
extern Settings D_00171C00;
extern PointPool D_002F3D20;
extern Ship D_002F4F88;
extern Listener D_00177D78;
extern SoundObject D_002F2FE0[];
extern SoundPreset D_0015D5C8[];

extern int rand(void);
extern void func_0E6738(float *, float, float, float, float);
extern void func_0EA938(Vec3 *, Transform *, Vec3 *);
extern int func_133658(Vec3 *, Vec3 *, int, int, float, float);
extern void func_080C30(int, float, float, float);
extern void func_114BB0(unsigned int, float *);
extern void func_121568(Impulse *, Vec3 *, Vec3 *, Vec3 *);
extern Voice *func_12B2C0(int, SoundObject *, void *, void **, float, float, float, float);

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void func_1350C0(Vec3 *point)
{
    float sample = (float)rand();
    float part = (float)(int)(sample * 0.000007826379260222893f);
    float directionSample = __builtin_fabsf((sample - part * 127773.0f) * 16807.0f - part * 2836.0f);
    Vec3 local, direction, chosen;
    Vec3 **points, **next, **end;
    int count, timer;
    float cut;

    func_0E6738(&local.x, 0.97f, 1.0f, sample, directionSample);
    func_0EA938(&direction, &D_002F5024, &local);
    count = func_133658(&D_002F5024.position, &D_002F5024.axes[2], 12, 12,
                        300.0f, D_00171C00.spread);
    points = D_002F3D20.points;
    if (count > 0) {
        const Vec3 *axis = &D_002F3D20.world.axes[2];
        cut = Dot(point, axis);
        next = points;
        end = points + count;
        do {
            if (Dot(*next, axis) < cut)
                ++next;
            else
                *next = *--end;
        } while (next != end);
        count = end - points;
    }
    if (count > 0) {
        Vec3 *src = points[(unsigned int)(rand() >> 17) % (unsigned int)count];
        chosen.x = src->x;
        chosen.y = src->y;
        chosen.z = src->z;
    } else {
        chosen.x = point->x;
        chosen.y = point->y;
        chosen.z = point->z;
    }
    func_080C30(0, 2.8f, 0.0f, 0.1f);
    func_114BB0(D_00171C00.particleId, &point->x);
    func_121568(&D_002F5124, point, &direction, &chosen);

    timer = D_002F4F88.soundTimer - 1;
    if (timer < 0) {
        float dx = D_00177D78.position.x - point->x;
        float dy = D_00177D78.position.y - point->y;
        float dz = D_00177D78.position.z - point->z;
        float distance = dx * dx + dy * dy + dz * dz;
        SoundObject *sound = &D_002F2FE0[4];
        if (!(sound->distanceSquared < distance)) {
            SoundPreset *preset = &D_0015D5C8[4];
            func_12B2C0(4, sound, point, 0, preset->pitch, preset->volume,
                        preset->range, preset->factor);
        }
        timer = 2;
    }
    D_002F4F88.soundTimer = timer;
}
