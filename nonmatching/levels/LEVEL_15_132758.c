/* USA LEVEL_15.REL and LEVEL_21.REL at 0x132758.
 * Linked with pinned, 488 of 552 bytes.
 * 136 differing words by offset, first difference at +0x0.
 * Trace original double temporaries and the zero store/reload in the filter
 * from the neighboring filter-state users.
 */
typedef struct {
    double x, y, z;
} Position;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float value;
    float rate;
    float target;
} AxisFilter;

typedef struct {
    Position current;
    Position reference;
    Vec3 current_float;
    char pad3C[0x60];
    Vec3 view;
    char padA8[0xC];
    Vec3 offset;
    Vec3 saved_offset;
    Vec3 published_offset;
    char padD8[0x70];
    AxisFilter filter[3];
    unsigned char flag;
} CameraRig;

extern CameraRig D_002F3D20;
extern float D_002F3D18;
extern double func_13F5D8(double left, double right);
extern double func_13F580(double left, double right);
extern float func_13FD48(double value);
extern double func_140038(float value);
extern void func_131CB0(Vec3 *offset);
extern void func_013B30(unsigned int index, float *src);

void func_132758(void)
{
    CameraRig *rig = &D_002F3D20;
    Position difference;
    float component[3];
    AxisFilter *axis;
    float *value;
    float decay;
    float zero = 0.0f;
    int i;

    difference.x = func_13F5D8(rig->current.x, rig->reference.x);
    difference.y = func_13F5D8(rig->current.y, rig->reference.y);
    difference.z = func_13F5D8(rig->current.z, rig->reference.z);
    component[0] = func_13FD48(difference.x);
    component[1] = func_13FD48(difference.y);
    component[2] = func_13FD48(difference.z);

    decay = D_002F3D18;
    axis = rig->filter;
    value = component;
    i = 2;
    do {
        float error;
        float rate;
        float step;

        axis->value = zero;
        axis->target = *value;
        error = axis->value - *value;
        rate = (axis->rate + error * 0.5f) * decay;
        step = rate + error * decay;
        axis->value = *value += step;
        axis->rate = rate - step * 0.5f;
        ++value;
        ++axis;
    } while (--i >= 0);

    difference.x = func_140038(component[0]);
    difference.y = func_140038(component[1]);
    difference.z = func_140038(component[2]);

    if (rig->flag) {
        rig->offset.x = zero;
        rig->offset.y = zero;
        rig->offset.z = zero;
    } else {
        rig->offset.x = -component[0];
        rig->offset.y = -component[1];
        rig->offset.z = -component[2];
        rig->saved_offset = rig->offset;
    }
    rig->published_offset = rig->saved_offset;
    rig->current.x = func_13F580(rig->reference.x, difference.x);
    rig->current.y = func_13F580(rig->reference.y, difference.y);
    rig->current.z = func_13F580(rig->reference.z, difference.z);
    rig->current_float.x = func_13FD48(rig->current.x);
    rig->current_float.y = func_13FD48(rig->current.y);
    rig->current_float.z = func_13FD48(rig->current.z);
    func_131CB0(&rig->offset);
    func_013B30(0, &rig->view.x);
}
