/* USA LEVEL_01.REL, gnu-ee-trial-divpad / gnu-ee-trial, -O2 -G0.
 * 1652/1676 linked bytes, 399 differing words, first difference +0x4.
 * Reopening condition: Recover the clamp slot lifetimes and scheduling around the sparse-slot member traversal.
 */

/* TieManipulator initializer. Resolve member offsets, set each member's
 * initial position and derive the per-frame rotation and scale steps. */
typedef struct TieMember {
    char pad_00[0x30];
    float x;
    float y;
    float z;
} TieMember;

typedef struct TieScaleState {
    float start;
    char pad_04[0x10];
} TieScaleState;

typedef struct TieData {
    unsigned int member_offset[8];
    float degrees[3];
    float radians_per_frame[3];
    float amplitude[3];
    float phase[3];
    float translation_time;
    float translation_step;
    float profile;
    float bounded_profile;
    float scale_time;
    float scale_step;
    float scale_end;
    char pad_6C[4];
    float percent_x[8];
    float percent_y[8];
    float percent_z[8];
    float phase_x[8];
    float phase_y[8];
    float phase_z[8];
    float start_x[8];
    float start_y[8];
    float start_z[8];
    TieMember *member[8];
    TieScaleState scale_x;
    TieScaleState scale_y;
    TieScaleState scale_z;
    char pad_1EC[4];
    float setting_a;
    float setting_b;
    float scale_inverse;
    unsigned int count;
} TieData;

typedef struct TieManipulator {
    char pad_00[0x54];
    TieData *data;
    char pad_58[0x1E];
    unsigned char setting_b;
    unsigned char setting_a;
} TieManipulator;

extern char *D_00206D94;
extern void func_084630(TieMember *member);
extern float func_1B7EF8(float scale, float phase, float profile);

static __inline__ float wrap_phase(float value)
{
    if (value > 1.0f)
        value -= 1.0f;
    else if (value < -1.0f)
        value += 1.0f;
    return value;
}

int func_1B7F80(TieManipulator *object)
{
    TieData *data = object->data;
    int has_member = 0;
    unsigned int i;
    float profile_low = 0.0f;
    float profile_high = 1.0f;
    float x_low, x_high, x;
    float y_low, y_high, y;
    float z_low, z_high, z;
    float maximum_xy, abs_x, abs_y, abs_z;
    float min_translation = 0.01f, min_scale = 0.0001f;
    const float *selected;
    float step;
    const float frames = 1.0f / 30.0f;

    selected = &data->profile;
    if (data->profile < profile_low)
        selected = &profile_low;
    else if (profile_high < data->profile)
        selected = &profile_high;
    data->bounded_profile = *selected;
    for (i = 0; i < 8; ++i) {
        TieMember *member;

        if (data->member_offset[i])
            data->member_offset[i] = (unsigned int)(D_00206D94 + data->member_offset[i]);
        member = (TieMember *)data->member_offset[i];
        if (member) {
            float value;

            has_member = 1;
            func_084630(member);
            if (data->percent_x[i] != 0.0f) {
                x_low = 0.0f;
                x = data->percent_x[i] * 0.01f;
                x_high = 1.0f;
                selected = &x;
                if (x < x_low)
                    selected = &x_low;
                else if (x_high < x)
                    selected = &x_high;
                data->phase_x[data->count] = *selected;
            }
            if (data->percent_y[i] != 0.0f) {
                y_low = 0.0f;
                y = data->percent_y[i] * 0.01f;
                y_high = 1.0f;
                selected = &y;
                if (y < y_low)
                    selected = &y_low;
                else if (y_high < y)
                    selected = &y_high;
                data->phase_y[data->count] = *selected;
            }
            if (data->percent_z[i] != 0.0f) {
                z_low = 0.0f;
                z = data->percent_z[i] * 0.01f;
                z_high = 1.0f;
                selected = &z;
                if (z < z_low)
                    selected = &z_low;
                else if (z_high < z)
                    selected = &z_high;
                data->phase_z[data->count] = *selected;
            }
            data->member[data->count] = member;
            data->start_x[data->count] = data->member[data->count]->x;
            data->start_y[data->count] = data->member[data->count]->y;
            data->start_z[data->count] = data->member[data->count]->z;

            value = wrap_phase(data->phase[0] + data->phase_x[i]);
            value = func_1B7EF8(data->amplitude[0], value, data->bounded_profile);
            data->member[data->count]->x = data->start_x[i] + value;

            value = wrap_phase(data->phase[1] + data->phase_y[i]);
            value = func_1B7EF8(data->amplitude[1], value, data->bounded_profile);
            data->member[data->count]->y = data->start_y[i] + value;

            value = wrap_phase(data->phase[2] + data->phase_z[i]);
            value = func_1B7EF8(data->amplitude[2], value, data->bounded_profile);
            data->member[data->count]->z = data->start_z[i] + value;

            ++data->count;
        }
    }
    if (!has_member)
        return 0;

    data->radians_per_frame[0] = data->degrees[0] * frames * 3.1415927f / 180.0f;
    data->radians_per_frame[1] = data->degrees[1] * frames * 3.1415927f / 180.0f;
    data->radians_per_frame[2] = data->degrees[2] * frames * 3.1415927f / 180.0f;

    abs_x = __builtin_fabsf(data->amplitude[0]);
    abs_y = __builtin_fabsf(data->amplitude[1]);
    selected = abs_y < abs_x ? &abs_x : &abs_y;
    maximum_xy = *selected;
    abs_z = __builtin_fabsf(data->amplitude[2]);
    selected = abs_z < maximum_xy ? &maximum_xy : &abs_z;
    maximum_xy = *selected;
    selected = data->translation_time < min_translation ? &min_translation :
               &data->translation_time;
    step = maximum_xy / (*selected * frames);
    if (step != 0.0f)
        data->translation_step = 0.5f / step;

    selected = data->scale_time < min_scale ? &min_scale : &data->scale_time;
    step = (data->scale_end - 1.0f) / (*selected * frames);
    if (step != 0.0f)
        data->scale_step = 0.5f / step;
    step = data->scale_step + 1.0f;
    data->scale_x.start = step;
    data->scale_y.start = step;
    data->scale_z.start = step;
    data->scale_inverse = 1.0f / step;
    object->setting_a = (unsigned char)(int)data->setting_a;
    object->setting_b = (unsigned char)(int)data->setting_b;
    return 1;
}
