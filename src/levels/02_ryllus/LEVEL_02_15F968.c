/* Reset the object's direction and motion state. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    void *first;
} ObjectState;

typedef struct {
    unsigned int count;
    char reserved_04[0x3c];
    Vec3 direction;
    char reserved_4c[0x70];
    float scale;
    char reserved_c0;
    unsigned char flag;
} MotionState;

typedef struct {
    char reserved[0x54];
    MotionState *motion;
    ObjectState *data;
} LevelObject;

extern const Vec3 D_0022CDF8;

static __inline__ void copy_direction(Vec3 *dst, const Vec3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void func_15F968(LevelObject *object)
{
    MotionState *motion = object->motion;
    ObjectState *state = object->data;

    motion->flag = 0;
    state->first = 0;
    motion->scale = 2.0f;
    motion->count = 0;
    copy_direction(&motion->direction, &D_0022CDF8);
}
