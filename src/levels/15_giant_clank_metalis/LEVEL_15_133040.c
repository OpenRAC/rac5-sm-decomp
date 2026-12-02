/* Update the camera rig's double-precision position and float-space delta. */
typedef struct {
    double x, y, z;
} Position;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Position current;
    Position reference;
    Vec3 current_float;
    char pad_3C[0xD8 - 0x3C];
    Vec3 delta;
    char pad_E4[0x16C - 0xE4];
    unsigned char flag;
} CameraRig;

extern CameraRig D_002F3D20;
extern float func_13FD48(double value);
extern double func_13F5D8(double left, double right);

void func_133040(Position *position, int flag)
{
    CameraRig *rig = &D_002F3D20;
    Position *reference = &rig->reference;
    Vec3 *current = &rig->current_float;
    Vec3 *delta = &rig->delta;
    Position difference;

    rig->current = *position;
    current->x = func_13FD48(rig->current.x);
    current->y = func_13FD48(rig->current.y);
    current->z = func_13FD48(rig->current.z);

    difference.x = func_13F5D8(position->x, reference->x);
    difference.y = func_13F5D8(position->y, reference->y);
    difference.z = func_13F5D8(position->z, reference->z);
    delta->x = func_13FD48(difference.x);
    delta->y = func_13FD48(difference.y);
    delta->z = func_13FD48(difference.z);
    rig->flag = flag;
}
