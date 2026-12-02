/* USA LEVEL_01.REL:0x012240. Retained C candidate.
 * GCC gnu-ee-trial-divpad, GNU EE assembler, -O2 -G0.
 * 568 bytes against 564 retail bytes, 134 differing words from +0x04.
 * Reopen when the separate coefficient reference and original loop schedule are established.
 */
struct Vec {
    float x;
    float y;
    float z;
};

union Components {
    struct Vec vector;
    float axis[3];
};

struct CameraAdjustment {
    union Components first[2];
    union Components second[2];
    float mix[4];
    char pad_40[0x120];
    int count;
    float scale;
};

extern struct CameraAdjustment D_0022F570;
extern void func_011EF0(void);
extern void func_001000(unsigned int camera);
extern void func_001168(struct Vec *displacement);
extern void func_0A01B0(float magnitude, int camera);
extern float sqrtf(float);

void func_012240(void)
{
    struct CameraAdjustment *adjustment = &D_0022F570;
    float first[3];
    float second[3];
    float scale;
    float inverse;
    float m00;
    float m01;
    float m10;
    float x;
    float y;
    int camera;
    int axis;

    func_011EF0();
    scale = adjustment->scale;
    inverse = 1.0f / scale;
    for (camera = 0; camera < 2; camera++) {
        for (axis = 0; axis < 3; axis++) {
            first[axis] = scale * adjustment->first[camera].axis[axis];
            second[axis] = scale * adjustment->second[camera].axis[axis];
        }
        m00 = adjustment->mix[0];
        m01 = adjustment->mix[1];
        m10 = adjustment->mix[2];
        for (axis = 0; axis < 3; axis++) {
            x = first[axis];
            y = second[axis];
            first[axis] = m00 * x + m01 * y;
            second[axis] = m10 * x + adjustment->mix[3] * y;
        }
        for (axis = 0; axis < 3; axis++) {
            adjustment->first[camera].axis[axis] = inverse * first[axis];
            adjustment->second[camera].axis[axis] = inverse * second[axis];
        }

        func_001000(camera);
        func_001168(&adjustment->first[camera].vector);
        x = adjustment->second[camera].axis[0];
        y = adjustment->second[camera].axis[1];
        func_0A01B0(sqrtf(x * x + y * y +
                          adjustment->second[camera].axis[2] * adjustment->second[camera].axis[2]), camera);
    }
    func_001000(0);
    adjustment->scale = 1.0f;
}
