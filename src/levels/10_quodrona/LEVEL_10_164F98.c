/* RAC5 role
 * Symbol: func_164F98
 * Name: GetModelValueWhenBounded
 * Kind: descriptive
 * Subsystem: Collision / Object bounds
 * Confidence: medium
 * Behavior: Computes the lower and upper corner of the object through
 *   func_031848 without an extra point group. Returns one word of the model
 *   record of the object when that succeeds, otherwise 0.
 * Evidence: func_031848 writes the two corners from the shape at offset 0x54
 *   and returns 0 when the shape has no box. The function is only reached
 *   through a pointer; the meaning of the model word at offset 0x30 is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x164F98; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x164F98 */
typedef struct Shape Shape;
typedef struct PointGroup PointGroup;

typedef struct {
    char pad_00[0x30];
    int value;
} Model;

typedef struct {
    char pad_00[0x40];
    Model *model;
    char pad_44[0x10];
    Shape *shape;
} Obj;

extern int func_031848(float *min, float *max, Obj *object, Shape *shape, PointGroup *group);

int func_164F98(float *min, float *max, Obj *object)
{
    if (func_031848(min, max, object, object->shape, 0) != 0)
        return object->model->value;
    return 0;
}
