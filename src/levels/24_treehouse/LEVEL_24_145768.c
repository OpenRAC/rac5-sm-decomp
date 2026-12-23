/* RAC5 role
 * Symbol: func_145768
 * Name: FireBlitzGunShot
 * Kind: descriptive
 * Subsystem: Gadgets / Blitz Gun
 * Confidence: high
 * Behavior: Applies one shot of the wide gun. The damage comes from the row
 *   of the attack table and a scale. First every target near the player and in
 *   front of the muzzle is hit when nothing solid stands between, and it is
 *   remembered. Then the targets inside the cone given by the range and the
 *   radius are tested by height, angle and line of fire; those not hit before
 *   take damage that falls in four steps with the distance. For the second
 *   group it also creates at most five effects. Each hit is reported to the
 *   player record. Returns the number of effects created.
 * Evidence: BlitzGun::update (LEVEL_01:0x14E0E0) calls this function with
 *   the muzzle position, the direction, the range, the radius and the row
 *   number. D_001E9AD8 is the attack damage table, func_01A9D8 collects
 *   objects in a sphere, func_01ECB8 is the line test, func_119960 returns the
 *   angle of two vectors, func_146638 spawns an oriented object, and
 *   func_014E20 converts the hit result for gadget slot 3.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x145768; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x145768 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Object Object;

typedef int (*HitHandler)(float damage, Object *target, int element, int hit_class, const Vec4 *position, const Vec3 *direction, Object *source);

typedef struct {
    char pad_00[0x20];
    HitHandler hit;
    char pad_24[0x1B];
    unsigned char kind;
} Class;

typedef struct {
    char pad_000[0xF8];
    int gadget;
    char pad_0FC[0x4A0];
    Object *body;
} Player;

typedef struct {
    Player *player;
} Weapon;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Class *class_40;
    char pad_44[0x14];
    Weapon *weapon;
};

typedef struct {
    int kind;
    float damage;
    int element;
    int hit_class;
} DamageInfo;

typedef struct {
    char pad_00[0x10];
    Object *object;
    int kind;
    char pad_18[8];
} Contact;

extern DamageInfo D_001E9AD8[];
extern unsigned char D_001D8288;
extern unsigned char D_001D8289;
extern float D_001D828C;
extern float D_001D8290;

extern float sqrtf(float x);
extern float ceilf(float x);
extern int func_01A9D8(Object **found, int capacity, Vec3 *center, float radius, int a, int b, int classes, int detail);
extern void func_07AE60(Object *object, Vec4 *point, int follow, int drift);
extern int func_01ECB8(float distance, float *reached, Contact *contact, const Vec4 *origin, const Vec3 *direction, unsigned int mask, unsigned int value, unsigned int reject);
extern int func_014E20(Player *player, int gadget, Object *target, int result);
extern float func_119960(const Vec4 *a, const Vec3 *b, int normalized);
extern int func_022C78(int kind, int gadget);
extern Object *func_146638(Object *source, const Vec4 *origin, const Vec3 *direction, int model, float range);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Subtract(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *out, const Vec4 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(Vec3 *out, const Vec4 *a, float scale)
{
    out->x = scale * a->x;
    out->y = scale * a->y;
    out->z = scale * a->z;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float inverse;

    if (square < 2.3841858e-07f)
        return 0.0f;
    length = Sqrt(square);
    inverse = 1.0f / length;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
    return length;
}

static __inline__ float *Max(float *a, float *b)
{
    return *a > *b ? a : b;
}

static __inline__ float GetDamage(const DamageInfo *info)
{
    switch (info->kind) {
    case 0:
    case 1:
        return info->damage;
    case 2:
        return info->damage * 0.5f;
    default:
        return info->damage;
    }
}

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ int HitObject(Object *target, int index, float damage, const Vec4 *position, const Vec3 *direction, Object *source)
{
    const DamageInfo *info = &D_001E9AD8[index];

    if (direction == 0)
        direction = (const Vec3 *)&source->forward;
    return target->class_40->hit(damage, target, info->element, info->hit_class, position, direction, source);
}

int func_145768(Object *object, const Vec4 *origin, const Vec4 *direction, float range, float radius, int index, int apply, float scale)
{
    Object *found[32];
    Object *near[32];
    Vec3 center;
    Vec3 side;
    unsigned int created = 0;
    float damage = GetDamage(&D_001E9AD8[index]) * scale;
    unsigned char near_count = 0;
    Player *player = object->weapon->player;

    if (D_001D8288) {
        float reach;
        unsigned int count;
        unsigned int i;

        Subtract(&center, origin, &player->body->position);
        reach = Length(&center) * D_001D8290;
        Scale(&side, direction, reach * D_001D828C);
        Add(&center, origin, &side);
        count = func_01A9D8(found, 32, &center, reach, 0x129, 0x101, 0x36, 1);
        for (i = 0; i < count; i++) {
            Object *target = found[i];

            if (target != player->body && target->class_40->hit != 0) {
                Vec4 point;
                Vec3 aim;
                Contact contact;
                float reached;
                float distance;

                near[near_count++] = target;
                func_07AE60(target, &point, 0, 0);
                Subtract(&aim, &point, &object->position);
                distance = Normalize(&aim);
                reached = 0.0f;
                if (func_01ECB8(distance, &reached, &contact, origin, &aim, 0x868, 0, 0)) {
                    int kind;

                    if (contact.kind != 2)
                        continue;
                    kind = contact.object->class_40->kind;
                    if (kind != 1 && kind != 5 && kind != 2 && kind != 4)
                        continue;
                }
                if (apply) {
                    int result = HitObject(target, index, damage, &object->position, &aim, object);

                    func_014E20(object->weapon->player, 3, target, result);
                }
            }
        }
    }
    if (D_001D8289) {
        int count;

        center.x = origin->x + direction->x * -1.0f;
        center.y = origin->y + direction->y * -1.0f;
        center.z = origin->z + direction->z * -1.0f;
        count = func_01A9D8(found, 32, &center, range, 0x129, 0x101, 0x36, 1);
        if (count > 0) {
            Vec3 edge;
            Vec3 end; /* end of the beam: stored and never read */
            float limit;
            unsigned int i;
            const Vec4 *up = &player->body->up;

            side.x = direction->y * up->z - direction->z * up->y;
            side.y = direction->z * up->x - direction->x * up->z;
            side.z = direction->x * up->y - direction->y * up->x;
            side.x *= radius;
            side.y *= radius;
            side.z *= radius;
            end.x = direction->x * range + origin->x;
            end.y = direction->y * range + origin->y;
            end.z = direction->z * range + origin->z;
            edge.x = direction->x * range + side.x;
            edge.y = direction->y * range + side.y;
            edge.z = direction->z * range + side.z;
            Normalize(&edge);
            limit = func_119960(direction, &edge, 1);
            for (i = 0; i < count; i++) {
                Object *target = found[i];

                if (target != player->body && target->class_40->hit != 0) {
                    Vec4 position;
                    Vec3 aim;
                    Vec3 line;
                    Vec4 point;
                    Contact contact;
                    float reached;
                    float distance;
                    float length;
                    float steps;
                    float one;
                    float amount;
                    unsigned int j;
                    int listed;

                    if (target->position.y < center.y - radius || target->position.y > center.y + radius)
                        continue;
                    listed = 0;
                    for (j = 0; j < near_count; j++) {
                        if (near[j] == target) {
                            listed = 1;
                            break;
                        }
                    }
                    if (listed)
                        continue;
                    Copy(&position, &target->position);
                    aim.x = position.x - center.x;
                    aim.y = position.y - center.y;
                    aim.z = position.z - center.z;
                    distance = Normalize(&aim);
                    if (__builtin_fabsf(func_119960(direction, &aim, 1)) > __builtin_fabsf(limit))
                        continue;
                    func_07AE60(target, &point, 0, 1);
                    Subtract(&line, &point, origin);
                    length = Normalize(&line);
                    reached = 0.0f;
                    if (func_01ECB8(length, &reached, &contact, origin, &line, 0x868, 0, 0)) {
                        if (contact.kind == 1)
                            continue;
                        if (contact.kind == 2) {
                            int kind = contact.object->class_40->kind;

                            if (kind != 1 && kind != 5 && kind != 2 && kind != 4)
                                continue;
                        }
                    }
                    steps = ceilf((1.0f - distance / range) * 4.0f);
                    one = 1.0f;
                    amount = damage * (*Max(&steps, &one) * 0.25f);
                    if (apply) {
                        int result;

                        if (created < 5) {
                            if (func_146638(object, origin, &line, func_022C78(3, player->gadget), range))
                                created++;
                        }
                        result = HitObject(target, index, amount, &object->position, &line, object);
                        func_014E20(object->weapon->player, 3, target, result);
                    }
                }
            }
        }
    }
    return created;
}
