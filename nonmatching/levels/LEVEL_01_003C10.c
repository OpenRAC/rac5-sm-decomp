/* LEVEL_01.REL:0x003C10, pinned / gnu-ee-trial.
 * Linked size is 492 bytes. Retail size is 544 bytes. The first differing word is at +0x0.
 * Review the atan2 wrapper return type and the lifetime of the two camera angles.
 */
typedef struct {
    float x, y, z;
} Vec3;

struct CameraState {
    char pad00[0x20];
    Vec3 hint;
    char pad2C[0x40 - 0x2C];
    unsigned long long flags;
    float angle_remainder;
    char pad4C[4];
    Vec3 target;
    Vec3 direction;
    Vec3 up;
    Vec3 alternative;
    char pad78[0x88 - 0x78];
    int phase0;
    char pad8C[0x9C - 0x8C];
    int phase1;
    char padA0[8];
    float input_angle;
    int input_id;
    int phase2;
    char padB4[8];
    int state_bc;
    char padC0[4];
    int phase3;
    char padC8[0x1D8 - 0xC8];
    Vec3 previous;
    char pad1E4[0x1F4 - 0x1E4];
    int phase4;
    char pad1F8[0x264 - 0x1F8];
    unsigned int counter;
};

struct InputRecord {
    char pad00[4];
    unsigned int buttons;
};

extern struct CameraState *D_001EF254;
extern float D_0022BB20;
extern void func_1210A0(float scale, float step, Vec3 *axis, float *remaining,
                         const Vec3 *from, const Vec3 *blend_target);
extern void func_1277C8(Vec3 *out1, Vec3 *out2, Vec3 *dir, Vec3 *up, Vec3 *alt);
extern float func_0024C0(float *first, float *second);
extern void func_003600(int input, int mode, float angle, float scale);
extern char *func_087EB0(int mask);
extern void func_0026E8(void);

#define CAMERA_FLAG(camera, bit) ((unsigned char)((camera)->flags >> (bit)) & 1)

void func_003C10(void)
{
    struct CameraState *camera = D_001EF254;
    float angle;

    func_1210A0(0.333333343f, D_0022BB20, &camera->up,
                 &camera->angle_remainder, &camera->target, &camera->hint);
    camera = D_001EF254;
    func_1277C8(&camera->direction, &camera->alternative, &camera->up,
                 &camera->alternative, &camera->direction);

    camera = D_001EF254;
    if (CAMERA_FLAG(camera, 15) && !CAMERA_FLAG(camera, 16)) {
        angle = func_0024C0(&camera->previous.x, &camera->direction.x);
        func_003600(D_001EF254->input_id, 3, angle, 1.0f);
        D_001EF254->flags &= ~0x4000ULL;
        D_001EF254->flags &= ~0x8000ULL;
        D_001EF254->flags &= ~0x40ULL;
    }

    camera = D_001EF254;
    if (!CAMERA_FLAG(camera, 12) && CAMERA_FLAG(camera, 10)) {
        struct InputRecord *input = (struct InputRecord *)func_087EB0(0x1802);
        if (input->buttons & 0x100) {
            D_001EF254->counter++;
        } else {
            camera = D_001EF254;
            if (camera->counter - 1 < 4) {
                angle = func_0024C0(&camera->previous.x, &camera->direction.x);
                D_001EF254->state_bc = 0;
                D_001EF254->input_angle = angle;
                D_001EF254->flags |= 0x100ULL;
                D_001EF254->counter = 0;
            }
        }
        camera = D_001EF254;
    }

    if (!CAMERA_FLAG(camera, 8) &&
        (camera->phase0 == 3 || camera->phase1 == 3 || camera->phase2 == 3 ||
         camera->phase3 == 3 || camera->phase4 == 3)) {
        func_0026E8();
    }
}
