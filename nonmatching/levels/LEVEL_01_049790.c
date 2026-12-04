/* USA LEVEL_01.REL 0x049790, 756-byte retail body.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * Linked 736 bytes with 185 differing words,
 * first difference +0x0 in LEVEL_01.
 * Recover the aligned ray, normal and distance temporaries on the path through
 * 020CE0 and compare the clipping fallback's sqrtf offset.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad[0x3f];
    unsigned char kind;
} Model;

typedef struct {
    char pad[0x40];
    const Model *model;
} Target;

typedef struct {
    Vec3 normal;
    unsigned short flags, detail;
    Target *object;
    int kind;
} Hit;

typedef struct {
    char pad[8];
    float range, alternate_range;
} ProbeParams;

typedef struct {
    char pad0[0x20];
    Vec3 direction;
    char pad2c[4];
    Vec3 position;
    char pad3c[0xbc];
    int key;
    char pad_fc[0x86c];
    unsigned long flags;
    char pad970[0x30];
    int category;
    char pad9a4[0x44];
    unsigned char has_contact;
    char pad9e9[3];
    Vec3 contact, normal;
} Actor;

extern float sqrtf(float);
extern int func_024628(int, int);
extern int func_024EA0(int, int);
extern int func_020CE0(float, float *, Hit *, Vec3 *, Vec3 *, int, int, int);

void func_049790(Actor *actor, float height, float unused)
{
    const ProbeParams *params = (const ProbeParams *)func_024628(actor->category, actor->key);
    float range, distance, inverse, amount;
    Vec3 origin, direction, normal;
    Hit hit;
    int push;

    if (func_024EA0(actor->category, actor->key) == 0)
        range = params->range;
    else
        range = params->alternate_range;
    if (range == 0.0f)
        return;

    origin = actor->position;
    origin.y += height;
    direction = actor->direction;
    if (!func_020CE0(range, &distance, &hit, &origin, &direction, 0x68, 0, 0) ||
        !(0.0f < distance))
        return;
    if (hit.kind == 2 && hit.object->model->kind != 5)
        return;

    push = (actor->flags >> 4) & 1;
    if (hit.kind == 1 && (hit.flags & 4))
        push = 0;
    if (__builtin_fabsf(hit.normal.y) < 0.7071f) {
        if (push) {
            normal = hit.normal;
            normal.y = 0.0f;
            inverse = 1.0f / sqrtf(normal.x * normal.x + normal.y * normal.y +
                                   normal.z * normal.z);
            normal.x *= inverse;
            normal.y *= inverse;
            normal.z *= inverse;
            amount = __builtin_fabsf((normal.x * direction.x + normal.y * direction.y +
                                      normal.z * direction.z) * (range - distance));
            amount = amount <= 0.1f ? amount : 0.1f;
            actor->position.x += normal.x * amount;
            actor->position.y += normal.y * amount;
            actor->position.z += normal.z * amount;
        }
        actor->contact.x = origin.x + distance * direction.x;
        actor->contact.y = origin.y + distance * direction.y;
        actor->contact.z = origin.z + distance * direction.z;
        actor->normal = hit.normal;
        actor->has_contact = 1;
    }
}
