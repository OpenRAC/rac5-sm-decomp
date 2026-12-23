/* RAC5 role
 * Symbol: func_1A4BF8
 * Name: Level02WallCutscene_UpdateCamera
 * Kind: descriptive
 * Subsystem: Cutscenes / Camera
 * Confidence: medium
 * Behavior: Camera update callback of the wall cutscene. In state 1 it turns
 *   the matrix of the object from the rotation of its path to the fixed
 *   rotation D_0023B4D8 in 5 steps and adds the step of the path to the
 *   position for 12 steps. In state 3 it turns back in 15 steps, keeps moving,
 *   and at the end gives the camera slot 0 back to the callback func_003008
 *   and removes the object. It returns the matrix of the object.
 * Evidence: The address is taken inside the callbacks of the class
 *   Level02WallCutscene, and func_001088 is the function that installs a
 *   camera update callback with the same four parameters. func_129058 is the
 *   quaternion slerp and func_129220 the conversion to a matrix. The first
 *   three parameters are not read.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1A4BF8; one complete USA placement
 */

/* LEVEL_02.REL:0x1A4BF8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Quat;

typedef struct {
    Quat row[3];
    Vec3 position;
    float w;
} Matrix;

typedef struct {
    char pad00[0x20];
    Quat rotation;
    Vec3 step;
} Path;

typedef struct {
    Matrix matrix;
    char pad40[5];
    unsigned char state;
    char pad46[0xE];
    Path *path;
    char pad58[0x18];
    float timer;
} Object;

extern const Quat D_0023B4D8;

extern void func_129058(Quat *out, const Quat *from, const Quat *to, float t);
extern void func_129220(Matrix *matrix, const Quat *rotation);
extern void func_001088(int slot, Matrix *(*update)(float *, float *, int, void *), void *data);
extern Matrix *func_003008(float *scale, float *angle, int slot, void *data);
extern void func_082F58(Object *object, int notify);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

Matrix *func_1A4BF8(float *scale, float *angle, int slot, void *data)
{
    Object *object = data;
    Path *path = object->path;
    Vec3 position;

    if (object->state == 1) {
        object->timer += 1.0f;
        Copy(&position, &object->matrix.position);
        if (object->timer <= 5.0f) {
            Quat rotation;

            func_129058(&rotation, &path->rotation, &D_0023B4D8, object->timer / 5.0f);
            func_129220(&object->matrix, &rotation);
        }
        if (object->timer <= 12.0f)
            Add(&object->matrix.position, &position, &path->step);
    } else if (object->state == 3) {
        Quat rotation;

        object->timer += 1.0f;
        Copy(&position, &object->matrix.position);
        func_129058(&rotation, &D_0023B4D8, &path->rotation, object->timer / 15.0f);
        func_129220(&object->matrix, &rotation);
        Add(&object->matrix.position, &position, &path->step);
        if (object->timer >= 15.0f) {
            func_001088(0, func_003008, 0);
            func_082F58(object, 1);
        }
    }
    return &object->matrix;
}
