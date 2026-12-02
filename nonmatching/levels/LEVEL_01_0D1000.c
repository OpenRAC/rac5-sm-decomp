/* USA LEVEL_01.REL:0x0D1000. Retained C hypothesis.
 * GNU EE (pinned, gnu-ee-trial) links 1816 bytes against 1824.
 * First differing word at +0x14 in the linked body.
 * Reopen with the projection and render-loop lifetimes isolated from the setup
 * branch, which diverges at the frame setup.
 */
typedef struct { float v[16]; } Matrix4;
typedef struct Node Node;
typedef struct SkeletonInfo SkeletonInfo;
typedef struct { float x, y, z; } Vec3;
typedef union {
    Matrix4 matrix;
    struct {
        Vec3 eye;
        float unused0;
        Vec3 target;
        float unused1;
        Vec3 up;
    } look;
    Vec3 scale;
} CameraScratch;
typedef struct {
    int part_id;
    float a;
    float b;
    float scale;
    float d;
    unsigned char rotated;
    unsigned char pad[3];
} CameraRecord;
typedef struct {
    int unknown0;
    struct Screen *screen;
} Game;
typedef struct Screen {
    unsigned char pad[0x1c];
    void *camera;
    SkeletonInfo *skeleton;
} Screen;

extern Game *D_0032CAA0;
extern int D_002045B4, D_002045B8;
extern CameraRecord *func_0CF038(void);
extern float D_002045C0, D_002045C4, D_002045C8, D_002045CC, D_002045D0;
extern unsigned char D_002045BC, D_002045BD;
extern void *D_001F3FAC;
extern void *D_0023B7E0;
extern Matrix4 D_0032CA60, D_00217DC0;
extern Node D_0032CAA8;

extern void func_088F98(Node *, void *, void *, float);
extern void func_08BC10(void);
extern void func_08A060(SkeletonInfo *);
extern void func_08BC60(void);
extern void func_0A0BC0(int);
extern void func_0A0A08(int);
extern void func_0A0A20(unsigned int);
extern void func_0A0928(int);
extern void func_0A0A98(int, int, int, int);
extern void func_0A9400(void);
extern void func_085AF0(Matrix4 *, const Screen *, unsigned char, unsigned int, int, int, int);
extern void func_0A0A80(int, int);
extern void func_0A0A88(int, int);
extern void func_0A0A90(int, int);
extern void func_0A0908(int);
extern void func_0A0BA8(int, int, int);
extern void func_0A0BC8(int, int, int, int, int);
extern void func_0A1FF0(int, int, int);
extern void func_0A2110(int, int);
extern void func_0A2468(int);
extern void func_0A2618(int);
extern void func_0A53C0(int, int, int, int, int, int);
extern void func_123E80(Matrix4 *, float);
extern void func_123F10(Matrix4 *, float);
extern void func_125128(Matrix4 *, const Matrix4 *, const Matrix4 *);
extern void func_08C960(void);
extern void func_0A0AA0(float, float);
extern void func_088350(Screen *, void *, int, int, int, int, int, int, float, float, float);
extern void func_023838(unsigned short *, int, int, int);
extern float sqrtf(float);
extern void *memset(void *, int, unsigned int);

extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void PushMatrix__Q34scee3Psp3Gumv(void);
extern void PopMatrix__Q34scee3Psp3Gumv(void);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern void LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(Matrix4 *);
extern void LoadIdentity__Q34scee3Psp3Gumv(void);
extern void LookAt__Q34scee3Psp3GumPC14ScePspFVector3N21(Vec3 *, Vec3 *, Vec3 *);
extern void Scale__Q34scee3Psp3GumPC14ScePspFVector3(Vec3 *);

void func_0D1000(void)
{
    Matrix4 model;
    CameraScratch scratch;
    Matrix4 projection;
    Matrix4 rotation;
    Matrix4 quarter_turn;
    CameraRecord *record;
    void *camera;
    float length;
    float zoom;
    float record_scale;
    unsigned short part_flags = 0;
    float angle;

    if (D_0032CAA0 == 0 || (D_002045B4 == 0 && D_002045B8 == 0))
        return;

    record = func_0CF038();
    if (!D_002045BC) {
        func_088F98(&D_0032CAA8, 0, 0, 0.033333335f);
        func_08BC10();
        func_08A060(D_0032CAA0->screen->skeleton);
        func_08BC60();
    }
    func_0A0BC0(0);
    func_0A0A08(0xff7f7f7f);
    func_0A0A20(0xffffffff);
    func_0A0928(7);
    func_0A0A80(1, 1);
    func_0A0A88(0, 1);
    func_0A0A90(0, 0);
    func_0A0A98(0, 0, 1, 0);
    func_0A0908(9);
    func_0A0908(4);
    func_0A0908(0);
    func_0A0BA8(6, 0, 255);
    func_0A0BC8(0, 2, 3, 0, 0);
    if (D_002045BD) {
        func_0A1FF0(1, 0, 1);
        func_0A2110(1, 1);
        func_0A2468(1);
        func_0A2618(1);
        func_0A53C0(0, 0, 480, 272, 0xFF0000, 0);
        func_0A2110(1, 2);
    }

    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(2);
    PushMatrix__Q34scee3Psp3Gumv();
    model = D_0032CA60;
    scratch.matrix = D_00217DC0;
    projection = D_00217DC0;
    angle = D_002045C4 + D_002045C0;
    D_002045C4 = angle;
    model = D_00217DC0;
    scratch.matrix.v[12] = D_002045C8;
    scratch.matrix.v[13] = record->d;
    scratch.matrix.v[14] = D_002045CC;
    projection.v[12] = record->a;
    projection.v[13] = record->b;
    projection.v[14] = D_002045D0;

    if (record->rotated) {
        func_123E80(&rotation, angle);
        func_123F10(&quarter_turn, 1.57079637f);
        func_125128(&model, &model, &scratch.matrix);
        if (!D_002045BC)
            func_125128(&model, &model, &quarter_turn);
        func_125128(&model, &model, &rotation);
    } else {
        func_123E80(&rotation, angle);
        func_125128(&model, &model, &scratch.matrix);
        func_125128(&model, &model, &rotation);
    }
    func_125128(&model, &model, &projection);
    LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&model);

    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(1);
    PushMatrix__Q34scee3Psp3Gumv();
    LoadIdentity__Q34scee3Psp3Gumv();
    scratch.look.eye.x = 0.0f; scratch.look.eye.y = 0.0f; scratch.look.eye.z = 4.0f;
    scratch.look.target.x = 0.0f; scratch.look.target.y = 0.0f; scratch.look.target.z = 0.0f;
    scratch.look.up.x = 0.0f; scratch.look.up.y = 1.0f; scratch.look.up.z = 0.0f;
    LookAt__Q34scee3Psp3GumPC14ScePspFVector3N21(&scratch.look.eye, &scratch.look.target, &scratch.look.up);

    func_08C960();
    record_scale = record->scale;
    zoom = 1.0f;
    if (record_scale != 0.0f)
        zoom = record_scale;
    memset(&scratch.scale, 0, 12);
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (*(int *)((char *)D_001F3FAC + 0x20))
        scratch.scale.x *= 1.3333333f;
    Scale__Q34scee3Psp3GumPC14ScePspFVector3(&scratch.scale);

    if (D_002045BC) {
        func_085AF0(&model, D_0032CAA0->screen, 0, 0xffff, 1, 0, 0);
    } else {
        camera = D_0032CAA0->screen->camera;
        func_0A0AA0(*(float *)((char *)camera + 8),
                    -*(float *)((char *)camera + 12));
        if (record->part_id)
            func_023838(&part_flags, record->part_id, -1, -1);
        length = sqrtf(model.v[8] * model.v[8] + model.v[9] * model.v[9] + model.v[10] * model.v[10]);
        func_088350(D_0032CAA0->screen, D_0023B7E0, 0, part_flags, 1, 0, 0, 0,
                    0.0f, 0.0f, 1.0f / length);
    }
    func_0A53C0(0, 0, 1, 1, 0xFF0000, 0);
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(1);
    PopMatrix__Q34scee3Psp3Gumv();
    UpdateMatrix__Q34scee3Psp3Gumv();
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(2);
    PopMatrix__Q34scee3Psp3Gumv();
    UpdateMatrix__Q34scee3Psp3Gumv();
    func_0A9400();
}
