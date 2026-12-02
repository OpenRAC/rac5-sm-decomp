/* USA LEVEL_06.REL:0x19ABB0. Updates the trigger's moving box and
 * advances its fade in response to the player entering the box.
 * Measured pinned at 864 of 880 bytes, with 172 differing words from +0x24.
 * Revisit the position update and the shared player-test branch.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 x_00;
    Vec4 y_10;
    Vec4 z_20;
    Vec4 pos_30;
} Matrix;

typedef struct {
    char pad_00[4];
    Matrix local_04;
    Matrix inverse_44;
} TriggerBox;

typedef struct {
    char pad_00[4];
    Vec4 *points_04;
    char pad_08[0x0C];
    unsigned short count_14;
} Path;

typedef struct Object Object;

typedef struct {
    Path *path_00;
    TriggerBox *box_04;
    float step_08;
    float fade_start_0C;
    float fade_end_10;
    Object *targets_14[3];
    float scale_x_20;
    float scale_y_24;
    float scale_z_28;
    unsigned char to_2C;
    unsigned char from_2D;
    unsigned char initial_2E;
    unsigned char armed_2F;
    char pad_30[0x0C];
    unsigned char initial_mode_3C;
    unsigned char fade_count_3D;
} Params;

struct Object {
    Matrix matrix_00;
    char pad_40[5];
    unsigned char mode_45;
    unsigned char fade_state_46;
    char pad_47[0x0D];
    Params *params_54;
    char pad_58[0x18];
    float progress_70;
};

extern int func_11A8C0(Matrix *out, Matrix *in);
extern void func_018B30(Vec4 *position);
extern int func_07D818(TriggerBox *box, Vec4 *position);
extern void func_199BF8(Object *target);
extern void func_19AF20(Object *object, unsigned char mode);
extern void func_19B0E8(Object *object, float start, float rate, float end);

static __inline__ void Scale(Vec4 *out, const Vec4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Fire(Params *params)
{
    unsigned int i;

    for (i = 0; i < 3; ++i) {
        if (params->targets_14[i] != 0) {
            func_199BF8(params->targets_14[i]);
        }
    }
}

void func_19ABB0(Object *object, float step)
{
    Params *params = object->params_54;
    Path *path;
    TriggerBox *box;
    Vec4 player;
    Vec4 *from;
    Vec4 *to;
    float t;

    switch (object->mode_45) {
    case 0:
        object->progress_70 += params->step_08;
        path = params->path_00;
        if (object->progress_70 > 1.0f) {
            ++params->to_2C;
            if (params->to_2C == path->count_14) {
                params->to_2C = 0;
            }
            ++params->from_2D;
            if (params->from_2D == path->count_14) {
                params->from_2D = 0;
            }
            object->progress_70 = 0.0f;
        }
        to = &path->points_04[params->to_2C];
        from = &path->points_04[params->from_2D];
        t = object->progress_70;
        object->matrix_00.pos_30.x = (to->x - from->x) * t + from->x;
        object->matrix_00.pos_30.y = (to->y - from->y) * t + from->y;
        object->matrix_00.pos_30.z = (to->z - from->z) * t + from->z;
        box = params->box_04;
        Scale(&box->local_04.x_00, &object->matrix_00.x_00, params->scale_x_20);
        Scale(&box->local_04.y_10, &object->matrix_00.y_10, params->scale_y_24);
        Scale(&box->local_04.z_20, &object->matrix_00.z_20, params->scale_z_28);
        box->local_04.pos_30.x = object->matrix_00.pos_30.x;
        box->local_04.pos_30.y = object->matrix_00.pos_30.y;
        box->local_04.pos_30.z = object->matrix_00.pos_30.z;
        box->local_04.pos_30.w = object->matrix_00.pos_30.w;
        func_11A8C0(&box->inverse_44, &box->local_04);
        func_018B30(&player);
        if (func_07D818(params->box_04, &player)) {
            Fire(params);
            func_19AF20(object, 3);
        }
        break;
    case 1:
        if (params->armed_2F == 0) {
            func_018B30(&player);
            if (func_07D818(params->box_04, &player)) {
                Fire(params);
                func_19AF20(object, 3);
            }
        } else {
            if (object->fade_state_46 == 0) {
                func_018B30(&player);
                if (func_07D818(params->box_04, &player)) {
                    Fire(params);
                    func_19AF20(object, 3);
                }
            }
            func_19B0E8(object, params->fade_start_0C, 0.06666667f, params->fade_end_10);
        }
        break;
    case 3:
        func_19B0E8(object, 0.1f, 0.2777778f, 0.1f);
        if (params->fade_count_3D >= 6) {
            object->mode_45 = params->initial_mode_3C;
        }
        break;
    }
}
