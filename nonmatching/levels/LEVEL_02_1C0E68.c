/* 444 of 472 bytes at both USA placements, first difference +0x24.
 * Revisit the component loads and lifetime of the trace vectors.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec3 start;
    Vec3 end;
    Vec3 delta;
} Trace;

typedef struct {
    Vec3 velocity;
    char pad_0C[4];
    float distance;
    char pad_14[8];
    unsigned char active;
} Ski;

typedef struct Object Object;

typedef struct {
    void *next;
    char pad_04[10];
    unsigned char kind;
    char pad_0F;
    Object *owner;
    void *previous;
} Node;

struct Object {
    Vec4 x_axis, y_axis, z_axis, position;
    char pad_40[6];
    unsigned char obstructed;
    char pad_47[13];
    Ski *ski;
    Node *node;
};

extern float func_027610(void);
extern int func_117C10(const Trace *trace, float *fraction);

int func_1C0E68(Object *object)
{
    Ski *ski = object->ski;
    Node *node = object->node;
    Vec4 saved;
    Vec4 *y_axis = &object->y_axis;
    Vec4 *z_axis = &object->z_axis;
    Trace trace;
    float fraction;
    float speed;
    float distance;

    saved.x = y_axis->x;
    saved.y = y_axis->y;
    saved.z = y_axis->z;
    saved.w = y_axis->w;
    y_axis->x = z_axis->x;
    y_axis->y = z_axis->y;
    y_axis->z = z_axis->z;
    y_axis->w = z_axis->w;
    z_axis->x = saved.x;
    z_axis->y = saved.y;
    z_axis->z = saved.z;
    z_axis->w = saved.w;

    object->x_axis.x = -object->x_axis.x;
    object->x_axis.y = -object->x_axis.y;
    object->x_axis.z = -object->x_axis.z;
    speed = func_027610() * 0.5f;
    ski->velocity.x = speed * y_axis->x;
    ski->velocity.y = speed * y_axis->y;
    ski->velocity.z = speed * y_axis->z;

    trace.start.x = object->position.x + y_axis->x * 0.1f;
    trace.start.y = object->position.y + y_axis->y * 0.1f;
    trace.start.z = object->position.z + y_axis->z * 0.1f;
    distance = ski->distance;
    trace.delta.x = distance * y_axis->x;
    trace.delta.y = distance * y_axis->y;
    trace.delta.z = distance * y_axis->z;
    trace.end.x = trace.start.x + trace.delta.x;
    trace.end.y = trace.start.y + trace.delta.y;
    trace.end.z = trace.start.z + trace.delta.z;

    if (func_117C10(&trace, &fraction) != -1) {
        ski->distance *= fraction;
        object->obstructed = 1;
    } else {
        object->obstructed = 0;
    }
    ski->active = 1;
    node->owner = object;
    node->kind = 2;
    node->next = 0;
    node->previous = 0;
    return 1;
}
