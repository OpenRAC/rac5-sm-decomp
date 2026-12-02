/* USA LEVEL_10:19FA30, measured with gnu-ee-trial-divpad.
 * Linked 1280/1324 bytes; 326 differing words at fixed offsets, first word at +0x0.
 * Reopen with evidence for the scene pointer and result locals across the random draws and geometry probes.
 */

/* USA LEVEL_10.REL:0x19FA30. Picks a spawn position and initializes the spawned actor. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Matrix;

typedef struct Actor Actor;
struct Actor {
    unsigned char unknown_00[0x30];
    Vec3 position;
};

typedef struct {
    unsigned char unknown_00[0x1B4];
    Vec3 spawn_direction;
    unsigned char unknown_1C0[0x59C - 0x1C0];
    Actor *tracked_actor;
} Player;

typedef struct {
    unsigned char unknown_00[0x24];
    unsigned int key;
    unsigned char unknown_28[0x1C];
} Entry;

typedef struct {
    unsigned char unknown_00[0x34];
    Entry *entries;
    unsigned int count;
} Assets;

typedef struct {
    Vec3 normal;
    unsigned short flags;
    unsigned char unknown_0E[0x12];
} Hit;

extern Player D_0023E540;
extern Assets *D_0020F9F0;
extern Vec3 D_00220E08;
extern int rand(void);
extern float sqrtf(float);
extern int func_01FD70(float distance, float *result, Hit *hit, Vec3 *start, int mask, int flags);
extern Actor *func_07CB88(Entry *entry, unsigned int key, Matrix *matrix, int mask);
extern void func_1A0400(Actor *actor, void *owner, Vec3 *position, Vec3 *direction);

static __inline__ Entry *find_entry(Assets *assets, unsigned int key)
{
    unsigned int i;

    for (i = 0; i < assets->count; ++i) {
        if (assets->entries[i].key == key)
            return &assets->entries[i];
    }
    return 0;
}

static __inline__ void apply_hit(Vec3 *position, Vec3 *direction, Hit *hit, float distance)
{
    float offset = -distance;

    position->x += hit->normal.x * offset;
    position->y += hit->normal.y * offset;
    position->z += hit->normal.z * offset;
    *direction = hit->normal;
}

Actor *func_19FA30(Matrix *matrix, void *owner)
{
    const float random_scale = 4.656612873077393e-10f;
    const unsigned int key = 0x4F2901B6;
    Vec3 position, direction;
    Hit hit;
    float result[4];
    float span, sample, z;
    Actor *spawned;
    Actor *tracked;
    Entry *entry;
    unsigned int i;

    for (i = 0; i < 10; ++i) {
        z = (float)rand() * random_scale * 20.0f - 10.0f;
        span = sqrtf(100.0f - z * z);
        sample = (float)rand() * random_scale;
        tracked = D_0023E540.tracked_actor;
        position.x = -span + (span - -span) * sample;
        position.x += D_0023E540.spawn_direction.x * 60.0f;
        position.x += tracked->position.x;
        position.y = tracked->position.y + 0.5f;
        position.z = z + D_0023E540.spawn_direction.z * 60.0f + tracked->position.z;
        if (func_01FD70(40.0f, result, &hit, &position, 0x828, 0)) {
            apply_hit(&position, &direction, &hit, result[0]);
            entry = find_entry(D_0020F9F0, key);
            goto spawn_on_surface;
        }
    }

    tracked = D_0023E540.tracked_actor;
    position = tracked->position;
    position.y += 0.5f;
    if (func_01FD70(40.0f, result, &hit, &position, 0x828, 0)) {
        apply_hit(&position, &direction, &hit, result[0]);
        entry = find_entry(D_0020F9F0, key);
        goto spawn_on_surface;
    }

    z = (float)rand() * random_scale * 10.0f - 5.0f;
    span = sqrtf(25.0f - z * z);
    sample = (float)rand() * random_scale;
    tracked = D_0023E540.tracked_actor;
    position.x = -span + (span - -span) * sample + tracked->position.x;
    position.y = 9.5f;
    position.z = z + tracked->position.z;
    entry = find_entry(D_0020F9F0, key);
    if (entry != 0) {
        spawned = func_07CB88(entry, key, matrix, 0xFF);
        if (spawned != 0)
            func_1A0400(spawned, owner, &position, &D_00220E08);
    }
    return 0;

spawn_on_surface:
    if (entry == 0)
        return 0;
    spawned = func_07CB88(entry, key, matrix, 0xFF);
    if (spawned != 0)
        func_1A0400(spawned, owner, &position, &direction);
    return spawned;
}
