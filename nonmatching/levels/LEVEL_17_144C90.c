/* USA LEVEL_17.REL at 0x144C90. Retained collision response.
 * GNU EE divpad links 1480 bytes. Retail has 1584 bytes. The first differing word is at
 * +0x14 in the saved-register sequence. Revisit the live ranges of the
 * two entries and actor pointers, then check the three sqrtf relocations.
 */
typedef struct {
    float x, y, z, w;
} Vector;

typedef struct CollisionVolume CollisionVolume;
typedef struct CollisionActor CollisionActor;

typedef struct {
    char reserved[0x28];
    void (*position_changed)(CollisionActor *);
} PositionMethods;

typedef struct {
    char reserved[0x10];
    PositionMethods *methods;
} PositionController;

struct CollisionActor {
    char reserved[0x20];
    Vector velocity;
    Vector position;
    PositionController *controller;
};

typedef struct {
    CollisionActor *actor;
    CollisionVolume *volume;
    float average_x, average_z;
    char reserved[9];
    unsigned char has_average;
} CollisionObject;

typedef struct {
    CollisionObject *object;
    char reserved[0x14];
    unsigned int count;
} Average;

typedef struct {
    Average average;
    char reserved[4];
} CollisionEntry;

extern int func_02E1D8(CollisionVolume *volume, float *pos, int flag);
extern void func_1469A0(Average *average, float x, float z);
extern float sqrtf(float x);
extern float fabsf(float x);

static __inline__ void normalize_horizontal(Vector *v)
{
    float len2;
    float inverse;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (!(len2 < 2.384185791015625e-7f)) {
        inverse = 1.0f / sqrtf(len2);
        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

static __inline__ void adjust_horizontal(Vector *position, Vector *delta, float amount)
{
    position->x += delta->x * amount;
    position->z += delta->z * amount;
}

static __inline__ void position_changed(CollisionActor *actor)
{
    void (*callback)(CollisionActor *) = actor->controller->methods->position_changed;
    if (callback != 0)
        callback(actor);
}

static __inline__ float dot(Vector *a, Vector *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void func_144C90(CollisionEntry *entries, unsigned int first, unsigned int second,
             Vector *first_normal, Vector *second_normal, float overlap)
{
    CollisionObject *a = entries[first].average.object;
    CollisionObject *b = entries[second].average.object;
    CollisionActor *actor_a = a->actor;
    CollisionActor *actor_b = b->actor;
    Vector *position_a;
    Vector *position_b;
    Vector delta;
    float distance;
    float length_squared;
    float inverse;
    int combined = 1;

    first_normal->y = 0.0f;
    second_normal->y = 0.0f;
    normalize_horizontal(first_normal);
    normalize_horizontal(second_normal);

    position_a = &actor_a->position;
    position_b = &actor_b->position;
    delta.x = position_b->x - position_a->x;
    delta.y = 0.0f;
    delta.z = position_b->z - position_a->z;
    length_squared = delta.x * delta.x + delta.z * delta.z;
    if (length_squared < 2.384185791015625e-7f) {
        distance = 0.0f;
    } else {
        distance = sqrtf(length_squared);
        inverse = 1.0f / distance;
        delta.x *= inverse;
        delta.z *= inverse;
    }
    overlap -= distance;
    if (distance == 0.0f)
        delta = actor_a->velocity;

    if (a->volume != 0 && b->volume == 0) {
        adjust_horizontal(position_a, &delta, -overlap);
        func_02E1D8(a->volume, &position_a->x, 1);
        position_changed(actor_a);
        return;
    }
    if (a->volume == 0 && b->volume != 0) {
        adjust_horizontal(position_b, &delta, overlap);
        func_02E1D8(b->volume, &position_b->x, 1);
        position_changed(actor_b);
        return;
    }

    adjust_horizontal(position_a, &delta, overlap * -0.5f);
    func_02E1D8(a->volume, &position_a->x, 1);
    position_changed(actor_a);
    adjust_horizontal(position_b, &delta, overlap * 0.5f);
    func_02E1D8(b->volume, &position_b->x, 1);
    position_changed(actor_b);

    if (dot(first_normal, &delta) > 0.0f) {
        combined = 0;
        func_1469A0(&entries[first].average, -delta.x, -delta.z);
    }
    if (dot(second_normal, &delta) < 0.0f) {
        func_1469A0(&entries[second].average, delta.x, delta.z);
        combined = 0;
    }
    if (combined) {
        if (fabsf(first_normal->x) <= 1.0e-5f || fabsf(first_normal->z) <= 1.0e-5f) {
            if (fabsf(second_normal->x) <= 1.0e-5f || fabsf(second_normal->z) <= 1.0e-5f) {
                func_1469A0(&entries[first].average, -delta.x, -delta.z);
                func_1469A0(&entries[second].average, delta.x, delta.z);
            } else {
                func_1469A0(&entries[first].average, -delta.x, -delta.z);
            }
        } else {
            func_1469A0(&entries[second].average, delta.x, delta.z);
        }
    }
}
