/* RAC5 role
 * Symbol: func_1959F8
 * Name: ShapesTouchPlayer
 * Kind: descriptive
 * Subsystem: Actors / Collision
 * Confidence: medium
 * Behavior: Looks up the shape list of the object's current model and
 *   offsets the player position by the global vector D_0023C958. When the
 *   third component of that point in the instance frame lies between -1.8 and
 *   1.8, it tests a sphere of radius 0.5 there against the list. Returns 1 on
 *   a hit and 0 otherwise, also when the model has no shapes.
 * Evidence: func_132058 transforms the point with the matrix at instance +
 *   0x40, and func_01EBA0 walks the listed records by count and fills three
 *   point buffers that are not used here. The meaning of D_0023C958 is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1959F8; one complete USA placement
 */

/* LEVEL_04.REL:0x1959F8 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Shape Shape;

typedef struct ShapeList {
    unsigned char count_00;
    char pad_01[3];
    Shape *shapes_04;
} ShapeList;

typedef struct ModelRecord {
    char pad_00[0xC];
    ShapeList *shapes_0C;
    char pad_10[0x34 - 0x10];
} ModelRecord;

typedef struct ModelSet {
    char pad_00[4];
    ModelRecord *records_04;
} ModelSet;

typedef struct Object {
    char pad_00[0x40];
    ModelSet *models_40;
    unsigned char model_44;
    char pad_45[0x58 - 0x45];
    char *instance_58;
} Object;

extern char D_0024F950[];
extern Vec3 D_0023C958;
extern void func_132058(float *out, float *matrix, float *point);
extern int func_01EBA0(float radius, float *hit, float *from, float *to, float *point, Shape *shapes, int count, Object *self);

static __inline__ Vec3 *PlayerPosition(void)
{
    char *player = D_0024F950;

    return (Vec3 *)(player + 0x30);
}

static __inline__ void Add3(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

int func_1959F8(Object *self)
{
    Vec3 point;
    float local[4];
    float from[4];
    float to[4];
    float hit[4];
    char *instance = self->instance_58;
    ShapeList *list = self->models_40->records_04[self->model_44].shapes_0C;

    if (list != 0 && list->shapes_04 != 0) {
        Add3(&point, PlayerPosition(), &D_0023C958);
        func_132058(local, (float *)(instance + 0x40), (float *)&point);
        if (!(local[2] < 1.8f))
            return 0;
        if (!(-1.8f < local[2]))
            return 0;
        if (func_01EBA0(0.5f, hit, from, to, (float *)&point, list->shapes_04, list->count_00, self) != 0)
            return 1;
    }
    return 0;
}
