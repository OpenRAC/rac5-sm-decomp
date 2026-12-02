/* USA LEVEL_01:148AB8 under pinned / gnu-ee-trial (-quiet -O2 -G0).
 * 1104 of 1188 bytes, 288 differing words from +0x0.
 * Reopen after reconciling the collision helper's live float argument and
 * recovering the two normalization temporaries.
 */

/* Blaster shot update. Contact shortens the step and may trigger a secondary shot. */
typedef struct Obj Obj;
typedef struct Owner Owner;
typedef struct Voice Voice;
typedef struct Sound Sound;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    int kind;
    float strength;
    int element;
    int hit_class;
} DamageInfo;

typedef int (*HitCallback)(Obj *, int, int, Vec4 *, Vec3 *, Obj *, float);

typedef struct {
    char pad_00[0x20];
    HitCallback hit;
} ObjClass;

typedef struct {
    Owner *owner;
    int attack;
    char pad_08[4];
    Obj *previous;
    Vec3 velocity;
    char pad_1C[0x9C - 0x1C];
    float travel_limit;
    char pad_A0[4];
    unsigned int flags;
} Shot;

struct Obj {
    char pad_00[0x30];
    Vec4 position;
    ObjClass *type;
    char pad_44[0x58 - 0x44];
    Shot *shot;
    char pad_5C[0x70 - 0x5C];
    float age;
};

struct Owner {
    char pad_00[0xF8];
    int variant;
    char pad_FC[0x59C - 0xFC];
    Obj *body;
    char pad_5A0[0x9E4 - 0x5A0];
    float lifetime;
};

typedef struct {
    char pad_00[0x10];
    Obj *object;
    int kind;
    char pad_18[8];
} Hit;

extern const DamageInfo D_00218D58[];
extern Sound *D_00207214;
extern unsigned int D_001F3FB8;
extern void func_07C670(Obj *obj, int notify);
extern void func_08CD10(Vec4 *position, unsigned int color, float scale);
extern int func_021F00(float *travel, Hit *hit, Vec4 *origin, Vec3 *direction,
                       int mask, int option, int mode, float distance);
extern int func_015D88(char *owner, int slot, char *obj, int hit);
extern int func_0252D8(int slot, int variant);
extern Obj *func_148588(int unused, Owner *owner);
extern void func_146EC0(char *object, int value);
extern void func_14B048(Obj *obj, Vec4 *origin);
extern void SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(
    Sound *sound, const Vec4 *position, float ratio, Voice **out, unsigned int priority);
extern float sqrtf(float x);

static __inline__ float length_squared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void scale(Vec3 *out, const Vec3 *in, float factor)
{
    out->x = in->x * factor;
    out->y = in->y * factor;
    out->z = in->z * factor;
}

void func_148AB8(Obj *obj)
{
    Shot *shot = obj->shot;
    Owner *owner = shot->owner;
    Vec4 origin;
    Vec4 effect_position;
    Vec3 direction;
    Hit hit;
    float travel;
    float distance;
    float squared;

    obj->age += 1.0f;
    if (obj->age >= owner->lifetime * 5.0000996589660645f) {
        func_07C670(obj, 1);
        return;
    }

    origin = obj->position;
    obj->position.x += shot->velocity.x;
    obj->position.y += shot->velocity.y;
    obj->position.z += shot->velocity.z;
    effect_position = obj->position;
    func_08CD10(&effect_position, 0xFF3FCCFF, 10.0f);

    squared = length_squared(&shot->velocity);
    if (squared < 0x1p-22f) {
        direction = shot->velocity;
        distance = 0.0f;
    } else {
        distance = sqrtf(squared);
        scale(&direction, &shot->velocity, 1.0f / distance);
    }

    if ((unsigned char)func_021F00(&travel, &hit, &origin, &direction, 0x28, 0, 0,
                                    distance) && hit.object != owner->body) {
        float fraction = travel * 0.85000002384185791f;

        scale(&shot->velocity, &direction, fraction);
        obj->position.x = origin.x + shot->velocity.x;
        obj->position.y = origin.y + shot->velocity.y;
        obj->position.z = origin.z + shot->velocity.z;
        shot->travel_limit = travel * 0.85000002384185791f;

        if (hit.kind == 2 && hit.object != shot->previous && hit.object->type->hit != 0) {
            Vec3 delta;
            const DamageInfo *entry;
            float strength;
            int damage;

            delta.x = obj->position.x - origin.x;
            delta.y = obj->position.y - origin.y;
            delta.z = obj->position.z - origin.z;
            squared = length_squared(&delta);
            if (!(squared < 0x1p-22f))
                scale(&delta, &delta, 1.0f / sqrtf(squared));

            damage = -1;
            if (hit.object->type->hit != 0) {
                entry = &D_00218D58[shot->attack];
                strength = entry->strength;
                if (entry->kind == 2)
                    strength *= 0.5f;
                damage = hit.object->type->hit(hit.object, entry->element, entry->hit_class,
                                               &origin, &delta, obj, strength);
            }
            if (func_015D88((char *)shot->owner, 2, (char *)hit.object, damage) != 0 &&
                func_0252D8(2, shot->owner->variant) == 3) {
                Obj *spawn = func_148588((int)obj, shot->owner);

                if (spawn != 0) {
                    func_146EC0((char *)shot->previous, (int)spawn);
                    spawn->shot->owner = shot->owner;
                }
            }
        }

        shot->flags |= 1;
        if (D_00207214 != 0)
            SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(
                D_00207214, &obj->position, 0.0f, 0, D_001F3FB8);
    }
    func_14B048(obj, &origin);
}
