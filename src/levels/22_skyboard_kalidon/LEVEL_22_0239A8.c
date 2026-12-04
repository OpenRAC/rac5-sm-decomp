typedef struct {
    float orientation[4];
    unsigned char reserved_10[0x34];
} JointPose;

typedef struct Rec {
    unsigned char reserved_00[0x10];
    float axes[3][3];
    unsigned char reserved_34[0x24];
    float angle_58;
    unsigned char reserved_5c[0x28];
    float angle_84;
    unsigned char reserved_88[0x68];
    JointPose joints[3];
} Rec;

extern void func_0FC458(float *orientation, float *axis, float angle);
extern void pose3(float *orientation, float angle, float *axis) __asm__("func_0FC458");

void f(Rec *record)
{
    func_0FC458(record->joints[0].orientation, record->axes[0], record->angle_58);
    func_0FC458(record->joints[1].orientation, record->axes[2], -record->angle_58);
    pose3(record->joints[2].orientation, record->angle_84, record->axes[1]);
}
