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

extern void func_11C6E8(float *orientation, float angle, float *axis);

void func_028278(Rec *record)
{
    func_11C6E8(record->joints[0].orientation, record->angle_58, record->axes[0]);
    func_11C6E8(record->joints[1].orientation, -record->angle_58, record->axes[2]);
    func_11C6E8(record->joints[2].orientation, record->angle_84, record->axes[1]);
}
