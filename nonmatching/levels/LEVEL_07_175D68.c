/* USA horizontal separation of a pair of registered objects. */
typedef struct Object Object;

typedef struct {
    unsigned char unknown[0x28];
    void (*moved)(Object *);
} MovementEvents;

typedef struct {
    unsigned char unknown[0x10];
    MovementEvents *events;
} ObjectClass;

struct Object {
    unsigned char unknown[0x20];
    float direction[4];
    float position[4];
    ObjectClass *object_class;
};

typedef struct {
    unsigned char unknown00[0x10];
    char *volume;
    unsigned char unknown14[4];
    char *context;
} PositionHelper;

typedef struct {
    Object *object;
    PositionHelper *position_helper;
    float average_x;
    float average_z;
    unsigned char unknown10[9];
    unsigned char updated;
} CollisionRecord;

typedef struct {
    CollisionRecord *record;
    unsigned char unknown04[0x14];
    unsigned int count;
} Average;

typedef struct {
    Average average;
    unsigned char unknown1C[4];
} CollisionEntry;

extern float sqrtf(float value);
extern int func_030A18(PositionHelper *helper, float *position, int update);
extern void func_177490(Average *average, float x, float z);

static __inline__ float horizontal_length_squared(const float *v)
{
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

static __inline__ void normalize_horizontal(float *v)
{
    float length_squared = horizontal_length_squared(v);
    if (!(length_squared < 0x1p-22f)) {
        float inverse = 1.0f / sqrtf(length_squared);
        v[0] *= inverse;
        v[2] *= inverse;
        v[1] *= inverse;
    }
}

static __inline__ void move_object(CollisionRecord *record, Object *object,
                                   const float *axis, float amount)
{
    void (*moved)(Object *);
    object->position[0] += axis[0] * amount;
    object->position[2] += axis[2] * amount;
    func_030A18(record->position_helper, object->position, 1);
    moved = object->object_class->events->moved;
    if (moved)
        moved(object);
}

void func_175D68(CollisionEntry *entries, int first_index, int second_index,
                 float *first_motion, float *second_motion, float separation)
{
    CollisionRecord *first = entries[first_index].average.record;
    CollisionRecord *second = entries[second_index].average.record;
    Object *first_object = first->object;
    Object *second_object = second->object;
    float axis[4];
    float length_squared;
    float distance;
    int sample_both = 1;

    first_motion[1] = 0.0f;
    second_motion[1] = 0.0f;
    normalize_horizontal(first_motion);
    normalize_horizontal(second_motion);

    axis[0] = second_object->position[0] - first_object->position[0];
    axis[1] = 0.0f;
    axis[2] = second_object->position[2] - first_object->position[2];
    length_squared = axis[0] * axis[0] + axis[2] * axis[2];
    if (length_squared < 0x1p-22f) {
        distance = 0.0f;
    } else {
        float inverse;
        distance = sqrtf(length_squared);
        inverse = 1.0f / distance;
        axis[0] = inverse * axis[0];
        axis[2] = inverse * axis[2];
    }
    separation -= distance;
    if (distance == 0.0f) {
        axis[0] = first_object->direction[0];
        axis[1] = first_object->direction[1];
        axis[2] = first_object->direction[2];
        axis[3] = first_object->direction[3];
    }

    if (first->position_helper != 0) {
        if (second->position_helper == 0) {
            move_object(first, first_object, axis, -separation);
            return;
        }
    } else {
        if (second->position_helper != 0)
            move_object(second, second_object, axis, separation);
        return;
    }

    move_object(first, first_object, axis, separation * -0.5f);
    move_object(second, second_object, axis, separation * 0.5f);

    if (0.0f < first_motion[0] * axis[0] + first_motion[1] * axis[1] + first_motion[2] * axis[2]) {
        sample_both = 0;
        func_177490(&entries[first_index].average, -axis[0], -axis[2]);
    }
    if (second_motion[0] * axis[0] + second_motion[1] * axis[1] + second_motion[2] * axis[2] < 0.0f) {
        func_177490(&entries[second_index].average, axis[0], axis[2]);
        sample_both = 0;
    }
    if (sample_both) {
        if (__builtin_fabsf(first_motion[0]) <= 0.00001f || __builtin_fabsf(first_motion[2]) <= 0.00001f) {
            if (!(__builtin_fabsf(second_motion[0]) <= 0.00001f) && !(__builtin_fabsf(second_motion[2]) <= 0.00001f)) {
                func_177490(&entries[first_index].average, -axis[0], -axis[2]);
                return;
            }
            func_177490(&entries[first_index].average, -axis[0], -axis[2]);
        }
        func_177490(&entries[second_index].average, axis[0], axis[2]);
    }
}

/* The divpad profile links 1444 of 1584 bytes and first differs at +0xC.
 * Retry with the retail lifetimes of the entry indices and separation distance before the first sqrtf.
 */
