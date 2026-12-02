/* USA REL comparison using pinned / gnu-ee-trial.
 * LEVEL_18.REL:15DD60 820/812 B, 190 different words, first +0x14.
 * Retry when the following can be checked against retail.
 * Check the two unordered comparison branches and the named sqrtf fallback sites against the register lifetimes.
 */

typedef struct Object Object;
typedef struct Client Client;
typedef struct Voice Voice;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    char pad00[0x1C];
    float cooldown;
    char pad20[8];
    Object *spawned;
} State;

typedef struct {
    Object *owner;
} Settings;

struct Object {
    Matrix transform;
    char pad40[0x14];
    Settings *settings;
    State *state;
};

typedef struct {
    char pad00[0x14];
    float ratio0, ratio1, ratio2, ratio3;
} Sound;

extern Vec4 D_001D65E8;
extern Vec3 D_001CE2C8;
extern Sound *D_001BF264;
extern float sqrtf(float);
extern void func_103040(Vec4 *, Matrix *, Vec4 *);
extern Object *func_15F2A8(Object *, Client *, Matrix *);
extern void func_072BC8(Object *, int, Voice **, int, int, int, unsigned char, int,
                       float, float, float, float);
extern void func_159D50(Object *);

static __inline__ void copyVector(Vec4 *dst, const Vec4 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
}

static __inline__ void normalize(Vec4 *vector)
{
    float lengthSquared = vector->x * vector->x + vector->y * vector->y + vector->z * vector->z;
    if (!(lengthSquared < 2.3841858e-7f)) {
        float inverse = 1.0f / sqrtf(lengthSquared);
        vector->x *= inverse;
        vector->z *= inverse;
        vector->y *= inverse;
    }
}

void func_15DD60(Object *object, const Vec3 *target, Client *client)
{
    Matrix transform;
    State *state = object->state;
    Settings *settings = object->settings;
    Object *spawned;
    Sound *sound;

    copyVector(&transform.forward, &object->transform.forward);
    copyVector(&transform.right, &object->transform.right);
    copyVector(&transform.up, &object->transform.up);
    copyVector(&transform.position, &object->transform.position);
    func_103040(&transform.position, &object->transform, &D_001D65E8);
    if (target) {
        transform.forward.x = target->x - transform.position.x;
        transform.forward.y = target->y - transform.position.y;
        transform.forward.z = target->z - transform.position.z;
        normalize(&transform.forward);
        transform.right.x = D_001CE2C8.y * transform.forward.z - D_001CE2C8.z * transform.forward.y;
        transform.right.y = D_001CE2C8.z * transform.forward.x - D_001CE2C8.x * transform.forward.z;
        transform.right.z = D_001CE2C8.x * transform.forward.y - D_001CE2C8.y * transform.forward.x;
        normalize(&transform.right);
        transform.up.x = transform.forward.y * transform.right.z - transform.forward.z * transform.right.y;
        transform.up.z = transform.forward.x * transform.right.y - transform.forward.y * transform.right.x;
        transform.up.y = transform.forward.z * transform.right.x - transform.forward.x * transform.right.z;
    }
    spawned = func_15F2A8(object, client, &transform);
    if (spawned) {
        state->cooldown = 0.33f;
        sound = D_001BF264;
        if (sound)
            func_072BC8(object, (int)sound, 0, 0, 0, 0, 0, 1,
                        sound->ratio0, sound->ratio1, sound->ratio2, sound->ratio3);
        func_159D50(settings->owner);
        state->spawned = spawned;
    }
}
