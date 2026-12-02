/* USA LEVEL_01:0x064AC8. Collect up to eight nearby objects and notify their callbacks. */
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 xyz; float w; } Vec4;
typedef struct NearbyObject NearbyObject;
typedef struct CollisionShape CollisionShape;
typedef struct NearbyHit NearbyHit;

typedef struct {
    char pad00[0x68];
} NearbyGrid;

typedef struct {
    unsigned char shape_count;
    char pad01[3];
    CollisionShape *shapes;
} NearbyShapeSet;

typedef struct {
    char pad00[0x10];
    NearbyShapeSet *shape_set;
    char pad14[0x20];
} NearbyProfile;

typedef struct {
    char pad00[4];
    NearbyProfile *profiles;
    char pad08[0x18];
    void (*notify)(NearbyObject *, int, int, Vec4 *, Vec3 *, NearbyObject *, float);
    char pad24[0x1B];
    unsigned char group;
} NearbyClass;

struct NearbyObject {
    char pad00[0x20];
    Vec4 forward;
    Vec4 position;
    NearbyClass *class_data;
    unsigned char profile;
};

struct NearbyHit {
    unsigned int unknown;
    NearbyObject *object;
};

typedef struct {
    char pad00[0x59C];
    NearbyObject *owner;
} NearbyActor;

typedef struct {
    char pad00[0x44];
    unsigned char flags;
} NearbyState;

extern NearbyState D_00239158;
extern NearbyGrid D_0022F6F8[2];
extern NearbyHit **D_0022F7C8;
extern int func_095AA0(NearbyHit **list, NearbyGrid *grid, const Vec3 *low,
                       const Vec3 *high, int filter, int category);
extern int func_01F3B0(float radius, Vec4 *center, CollisionShape *shapes,
                       int count, NearbyObject *transform);
extern float sqrtf(float);

void func_064AC8(NearbyActor *actor)
{
    Vec4 probe = *(Vec4 *)((char *)actor + 0x30);
    Vec3 low, high;
    NearbyObject *matched[8];
    int count = 0;
    int i;
    NearbyGrid *grid;
    NearbyHit **it, **end;

    probe.xyz.x += actor->owner->forward.xyz.x * 0.6f;
    probe.xyz.y += actor->owner->forward.xyz.y * 0.6f;
    probe.xyz.z += actor->owner->forward.xyz.z * 0.6f;
    low.x = probe.xyz.x - 0.5f;
    low.y = probe.xyz.y - 0.5f;
    low.z = probe.xyz.z - 0.5f;
    high.x = probe.xyz.x + 0.5f;
    high.y = probe.xyz.y + 0.5f;
    high.z = probe.xyz.z + 0.5f;

    it = D_0022F7C8;
    for (grid = D_0022F6F8; grid < D_0022F6F8 + 2; grid++)
        it += func_095AA0(it, grid, &low, &high, 0x69, 1);
    end = D_0022F7C8 + (it - D_0022F7C8);
    for (it = D_0022F7C8; it != end; it++) {
        NearbyObject *object = (*it)->object;
        NearbyClass *type = object->class_data;
        NearbyShapeSet *shapes;

        if (!type->profiles || !type->notify || (type->group != 1 && type->group != 5))
            continue;
        shapes = type->profiles[object->profile].shape_set;
        if (!shapes || object == actor->owner)
            continue;
        if ((unsigned char)func_01F3B0(0.5f, &probe, shapes->shapes,
                                       shapes->shape_count, object)) {
            matched[count++] = object;
            D_00239158.flags |= 1;
            if (count == 8)
                break;
        }
    }

    for (i = 0; i < count; i++) {
        NearbyObject *object = matched[i];
        Vec3 delta;
        float distance_sq;
        /* This path supplies only X and Z of the callback's direction. */
        delta.x = object->position.xyz.x - actor->owner->position.xyz.x;
        delta.z = object->position.xyz.z - actor->owner->position.xyz.z;
        distance_sq = delta.x * delta.x + delta.z * delta.z;
        if (!(distance_sq < 2.384185791015625e-7f)) {
            float inv = 1.0f / sqrtf(distance_sq);
            delta.x *= inv;
            delta.z *= inv;
        }
        object->class_data->notify(object, 2, 1, &probe, &delta, actor->owner, 1.0f);
    }
}

/*
 * USA LEVEL_01, pinned GCC -O2 -G0 and GNU EE assembler.
 * Isolated link emitted 816 of 808 retail bytes.
 * First differing word at +0x0 (stack frame size).
 * Recover the callbacks that consume the planar vector and verify all stack and FPR arguments before changing the layout.
 */
