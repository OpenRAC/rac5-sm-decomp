/* USA LEVEL_01.REL:0x16D9A8. Pair separation and contact samples.
 * Pinned GNU EE links 1456 of 1584 bytes. The first difference is the
 * saved-argument layout at +0xC. Reopen with a source shape that retains
 * the incoming indices and matches the named sqrtf call sites.
 */
typedef struct Actor Actor;
typedef struct Obj Obj;

typedef struct {
    unsigned char unknown[0x28];
    void (*position_changed)(Actor *actor);
} ActorMethods;

typedef struct {
    unsigned char unknown[0x10];
    ActorMethods *methods;
} ActorClass;

typedef struct {
    float x, y, z, w;
} Vec4;

struct Actor {
    unsigned char unknown[0x20];
    Vec4 fallback_direction;
    Vec4 position;
    ActorClass *class_data;
};

typedef struct {
    Actor *actor;
    Obj *object;
} PairRecord;

typedef struct {
    PairRecord *record;
    unsigned char unknown[0x14];
    unsigned int sample_count;
    unsigned char trailing[4];
} PairEntry;

extern float sqrtf(float value);
extern int func_030AB8(Obj *object, float *position, int check);
extern void func_16F1C8(PairEntry *entry, float x, float z);

static inline void Normalize(Vec4 *direction)
{
    float length_squared = direction->x * direction->x +
                           direction->y * direction->y +
                           direction->z * direction->z;

    if (!(length_squared < 2.384185791015625e-7f)) {
        float inverse = 1.0f / sqrtf(length_squared);
        direction->x *= inverse;
        direction->z *= inverse;
        direction->y *= inverse;
    }
}

static inline float Dot(const Vec4 *a, const Vec4 *b)
{
    return (a->x * b->x + a->y * b->y) + a->z * b->z;
}

static inline void MoveActor(PairRecord *record, Actor *actor,
                             const Vec4 *direction, float distance)
{
    void (*callback)(Actor *);

    actor->position.x += direction->x * distance;
    actor->position.z += direction->z * distance;
    func_030AB8(record->object, &actor->position.x, 1);
    callback = actor->class_data->methods->position_changed;
    if (callback != 0)
        callback(actor);
}

void func_16D9A8(PairEntry *entries, unsigned int first,
              unsigned int second, Vec4 *first_direction,
              Vec4 *second_direction, float minimum_distance)
{
    PairRecord *first_record = entries[first].record;
    PairRecord *second_record = entries[second].record;
    Actor *a = first_record->actor;
    Actor *b = second_record->actor;
    Vec4 direction;
    float length_squared;
    float distance = 0.0f;
    int use_fallback = 1;

    first_direction->y = 0.0f;
    second_direction->y = 0.0f;
    Normalize(first_direction);
    Normalize(second_direction);

    direction.x = b->position.x - a->position.x;
    direction.y = 0.0f;
    direction.z = b->position.z - a->position.z;
    length_squared = direction.x * direction.x + direction.z * direction.z;
    if (!(length_squared < 2.384185791015625e-7f)) {
        float inverse;

        distance = sqrtf(length_squared);
        inverse = 1.0f / distance;
        direction.x *= inverse;
        direction.z *= inverse;
    }
    minimum_distance -= distance;
    if (distance == 0.0f)
        direction = a->fallback_direction;

    if (first_record->object != 0 && second_record->object == 0) {
        MoveActor(first_record, a, &direction, -minimum_distance);
        return;
    }
    if (first_record->object == 0 && second_record->object != 0) {
        MoveActor(second_record, b, &direction, minimum_distance);
        return;
    }

    /* Retail also enters this path if both object pointers are null. */
    MoveActor(first_record, a, &direction, minimum_distance * -0.5f);
    MoveActor(second_record, b, &direction, minimum_distance * 0.5f);

    if (Dot(first_direction, &direction) > 0.0f) {
        func_16F1C8(&entries[first], -direction.x, -direction.z);
        use_fallback = 0;
    }
    if (Dot(second_direction, &direction) < 0.0f) {
        func_16F1C8(&entries[second], direction.x, direction.z);
        use_fallback = 0;
    }
    if (use_fallback) {
        unsigned int sample_index;
        float sample_x, sample_z;

        if (__builtin_fabsf(first_direction->x) <= 0.00001f &&
            __builtin_fabsf(first_direction->z) <= 0.00001f) {
            sample_index = second;
            sample_x = direction.x;
            sample_z = direction.z;
        } else if (__builtin_fabsf(second_direction->x) <= 0.00001f &&
                   __builtin_fabsf(second_direction->z) <= 0.00001f) {
            sample_index = first;
            sample_x = -direction.x;
            sample_z = -direction.z;
        } else {
            func_16F1C8(&entries[first], -direction.x, -direction.z);
            func_16F1C8(&entries[second], direction.x, direction.z);
            return;
        }
        func_16F1C8(&entries[sample_index], sample_x, sample_z);
    }
}
