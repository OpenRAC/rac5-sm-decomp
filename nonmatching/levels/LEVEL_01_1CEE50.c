/*
 * USA LEVEL_01.REL:0x1CEE50, gnu-ee-trial-divpad -O2 -G0.
 * 380/396 linked bytes, 91 differing words,
 * first difference at +0x14.
 * Reopen when evidence can resolve the shared contact layout and confirm
 * the transform argument at accepted call sites.
 */

typedef struct { float x, y, z; } Vec3;

typedef struct {
    char pad00[0x24];
    char pad24[0x18];
    float velocity;
    int state;
} Object;

typedef struct {
    char pad00[0x20];
    Vec3 up;
    char pad2C[4];
    Vec3 position;
} Transform;

typedef struct {
    char pad00[0x28];
    float radius;
    char pad2C[4];
    float height;
} Config;

typedef struct {
    Vec3 normal;
    unsigned char flags;
    char pad0D[0xB];
} Contact;

extern float D_0022F704;
extern int func_020570(float *distance, Contact *contact, Vec3 *point,
                       unsigned int mask, void *ignore, float limit);
extern float sqrtf(float value);

int func_1CEE50(Object *object, Transform *transform, const Vec3 *displacement,
                const Config *config)
{
    float distance;
    Contact contact;
    Vec3 probe;
    float height = config->height;
    float radius;

    if (height <= 0.00001f)
        return 0;
    radius = config->radius + config->radius;
    probe.x = transform->position.x + transform->up.x * radius;
    probe.y = transform->position.y + transform->up.y * radius;
    probe.y += height;
    probe.z = transform->position.z + transform->up.z * radius;
    if ((unsigned char)func_020570(&distance, &contact, &probe, 0x838, 0,
                                  probe.y - D_0022F704) == 0)
        return 0;
    if (contact.flags & 1)
        return 0;
    if (!(distance <= config->height))
        return 0;

    transform->position.x += displacement->x;
    transform->position.y += displacement->y;
    transform->position.z += displacement->z;
    object->velocity = sqrtf((config->height + config->height) * 0.01111111231148243f);
    object->state = 3;
    return 1;
}
