/* Retained reconstruction for LEVEL_01.REL [0x1DD0A8, 0x1DD2D0).
 *
 * The pinned SN link emitted 496 of 552 bytes. 106 words differ. First difference +0x8.
 *
 * Six GPR arguments. Angle occupies f12 at 124208 and two zero floats occupy f12/f13 at
 * 1DFEC0. The filter requires the masked object flags to equal one.
 *
 * Reconcile the f12 passthrough declaration at 124208 and recover the byte-local transform
 * predicate. Resolve the moved data and local targets independently.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char pad00[0x3c];
    unsigned int flags;
} Filter;

typedef struct {
    unsigned char pad00[0x10];
    Filter *filter;
} Model;

typedef struct {
    unsigned char pad00[0x40];
    Model *model;
    unsigned char pad44[0x20];
    unsigned int flags;
} Object;

typedef struct {
    Vec3 axis;
    unsigned char pad0c[4];
    Object *object;
    int mode;
} Space;

typedef struct {
    unsigned char bytes[0x20];
} Style;

typedef struct {
    const Style *style;
    const void *geometry;
    Vec3 *position, *normal, *direction;
    Object *inverse_object;
} SpawnParams;

extern Style D_002097A0[];
extern unsigned char D_00209860[];
extern int rand(void);
extern void func_124208(Vec3 *, const Vec3 *, const Vec3 *, float);
extern void func_126A00(float *, const Object *);
extern void func_125FE0(Vec3 *, const float *, const Vec3 *);
extern void func_125C08(Vec3 *, const float *, const Vec3 *);
extern void func_1DFEC0(void *, SpawnParams *, int, float, float);

void func_1DD0A8(void *emitter, const Vec3 *input_position,
                 const Vec3 *input_vector, Space *space, int style, int variant)
{
    Vec3 position, normal, direction;
    SpawnParams params;
    float inverse[12];
    float angle;

    position.x = input_position->x;
    position.y = input_position->y;
    position.z = input_position->z;
    angle = (((float)rand() * 4.656612873077393e-10f) * 6.28318548f) + -3.14159274f;
    func_124208(&direction, input_vector, &space->axis, angle);

    normal.x = space->axis.y * direction.z - space->axis.z * direction.y;
    normal.y = space->axis.z * direction.x - space->axis.x * direction.z;
    normal.z = space->axis.x * direction.y - space->axis.y * direction.x;
    params.inverse_object = 0;
    if (space->mode == 2) {
        Object *object = space->object;
        unsigned int filter = object->model->filter->flags;
        if ((filter & 0x10) && (object->flags & 0x2f) == 1 && !(filter & 0x22)) {
            func_126A00(inverse, space->object);
            func_125FE0(&position, inverse, &position);
            func_125C08(&normal, inverse, &normal);
            func_125C08(&direction, inverse, &direction);
            params.inverse_object = space->object;
        }
    }

    params.style = D_002097A0 + 3 * variant + style;
    params.geometry = D_00209860;
    params.position = &position;
    params.normal = &normal;
    params.direction = &direction;
    func_1DFEC0(emitter, &params, 1, 0.0f, 0.0f);
}
