/* RAC5 role
 * Symbol: func_0CE2B0
 * Name: DrawPreviewModel
 * Kind: descriptive
 * Subsystem: HUD / Preview model
 * Confidence: high
 * Behavior: Draws the turning model of the current menu page. It sets up the
 *   drawing state, clears a screen area when asked, builds the matrix from the
 *   angle and the placement of the page, looks at it from four units away,
 *   scales it for the screen shape and draws the mesh either in full or as a
 *   skinned mesh with some parts left out.
 * Evidence: D_00314220 holds the loaded model and func_0CC2E8 the placement
 *   record of the page. D_001EE3C4 grows by D_001EE3C0 on each call and is
 *   passed to func_11D2C0 as an angle, func_11D350 gets a quarter turn, and
 *   func_11E410 multiplies the matrices. The factor 4/3 for wide screens in
 *   D_001DDDAC and the meaning of func_0229C8, which fills the mask given to
 *   func_084D08, are inferred.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0CE2B0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0CE2B0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Mat;

typedef struct {
    unsigned char pad00[8];
    float scale_u;
    float scale_v;
} Texture;

typedef struct {
    unsigned char pad00[0x1C];
    Texture *texture;
    int skeleton;
} Mesh;

typedef struct {
    unsigned char pad00[4];
    Mesh *mesh;
} Model;

typedef struct {
    int parts;
    float x;
    float y;
    float scale;
    float center;
    unsigned char upright;
} Item;

typedef struct {
    unsigned char pad00[0x20];
    int wide;
} Screen;

extern Model *D_00314220;
extern int D_001EE3B4;
extern int D_001EE3B8;
extern unsigned char D_001EE3BC;
extern unsigned char D_001EE3BD;
extern float D_001EE3C0;
extern struct {
    float value;
} D_001EE3C4;
extern float D_001EE3C8;
extern float D_001EE3CC;
extern float D_001EE3D0;
extern Mat D_003141E0;
extern Mat D_002019C0;
extern unsigned char D_00314228[];
extern Screen *D_001DDDAC;
extern int D_00222F60;

extern void MatrixMode(int) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void PushMatrix(void) __asm__("PushMatrix__Q34scee3Psp3Gumv");
extern void PopMatrix(void) __asm__("PopMatrix__Q34scee3Psp3Gumv");
extern void LoadIdentity(void) __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void LoadMatrix(Mat *) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void LookAt(Vec3 *, Vec3 *, Vec3 *) __asm__("LookAt__Q34scee3Psp3GumPC14ScePspFVector3N21");
extern void Scale(Vec3 *) __asm__("Scale__Q34scee3Psp3GumPC14ScePspFVector3");
extern float sqrtf(float);
extern void *memset(void *, int, int);

extern Item *func_0CC2E8(void);
extern void func_085918(unsigned char *, int, int, float);
extern void func_088590(void);
extern void func_0869E0(int);
extern void func_0885E0(void);
extern void func_09DE70(int);
extern void func_09DCC0(unsigned);
extern void func_09DCD8(unsigned);
extern void func_09DBE0(int);
extern void func_09DD30(int, int);
extern void func_09DD38(int, int);
extern void func_09DD40(int, int);
extern void func_09DD48(void);
extern void func_09DBC0(int);
extern void func_09DE58(int, int, int);
extern void func_09DE78(int, int, int, int, int);
extern void func_09F2A0(int, int, int);
extern void func_09F3C0(int, int);
extern void func_09F718(int);
extern void func_09F8C8(int);
extern void func_0A2670(int, int, int, int, int, int);
extern void func_11D2C0(Mat *, float);
extern void func_11D350(Mat *, float);
extern void func_11E410(Mat *, Mat *, Mat *);
extern void func_0890B8(void);
extern void func_0824A8(Mat *, Mesh *, int, int, int, int, int);
extern void func_09DD50(float, float);
extern void func_0229C8(unsigned short *skipped, int id, int kind, int mode);
extern void func_084D08(Mesh *mesh, int matrices, int detail, unsigned int skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit);
extern void func_0A66B0(void);

static inline float Length(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void func_0CE2B0(void)
{
    Mat model;
    Item *item;
    float size;

    if (D_00314220 == 0)
        return;
    if (D_001EE3B4 == 0 && D_001EE3B8 == 0)
        return;
    item = func_0CC2E8();
    if (!D_001EE3BC) {
        func_085918(D_00314228, 0, 0, 0.033333335f);
        func_088590();
        func_0869E0(D_00314220->mesh->skeleton);
        func_0885E0();
    }
    func_09DE70(0);
    func_09DCC0(0xFF7F7F7Fu);
    func_09DCD8(0xFFFFFFFFu);
    func_09DBE0(7);
    func_09DD30(1, 1);
    func_09DD38(0, 1);
    func_09DD40(0, 0);
    ((void (*)(int, int, int, int))func_09DD48)(0, 0, 1, 0);
    func_09DBC0(9);
    func_09DBC0(4);
    func_09DBC0(0);
    func_09DE58(6, 0, 0xFF);
    func_09DE78(0, 2, 3, 0, 0);
    if (D_001EE3BD) {
        func_09F2A0(1, 0, 1);
        func_09F3C0(1, 1);
        func_09F718(1);
        func_09F8C8(1);
        func_0A2670(0, 0, 0x1E0, 0x110, 0xFF0000, 0);
        func_09F3C0(1, 2);
    }
    MatrixMode(2);
    PushMatrix();
    model = D_003141E0;
    {
        {
            Mat center;
            Mat move;
            Mat spin;
            Mat tilt;

            D_001EE3C4.value += D_001EE3C0;
            center = D_002019C0;
            move = D_002019C0;
            model = D_002019C0;
            center.m[12] = D_001EE3C8;
            center.m[13] = item->center;
            center.m[14] = D_001EE3CC;
            move.m[12] = item->x;
            move.m[13] = item->y;
            move.m[14] = D_001EE3D0;
            if (item->upright) {
                func_11D2C0(&spin, D_001EE3C4.value);
                func_11D350(&tilt, 1.5707964f);
                func_11E410(&model, &model, &center);
                if (!D_001EE3BC)
                    func_11E410(&model, &model, &tilt);
                func_11E410(&model, &model, &spin);
            } else {
                func_11D2C0(&spin, D_001EE3C4.value);
                func_11E410(&model, &model, &center);
                func_11E410(&model, &model, &spin);
            }
            func_11E410(&model, &model, &move);
        }
    }
    LoadMatrix(&model);
    MatrixMode(1);
    PushMatrix();
    LoadIdentity();
    {
        {
            Vec3 eye;
            Vec3 target;
            Vec3 up;

            eye.x = 0.0f;
            eye.y = 0.0f;
            eye.z = 4.0f;
            target.x = 0.0f;
            target.y = 0.0f;
            target.z = 0.0f;
            up.x = 0.0f;
            up.y = 1.0f;
            up.z = 0.0f;
            LookAt(&eye, &target, &up);
        }
    }
    func_0890B8();
    size = 1.0f;
    if (item->scale != 0.0f)
        size = item->scale;
    {
        Vec3 scale;

        memset(&scale, 0, sizeof(scale));
        scale.x = size;
        scale.y = size;
        scale.z = size;
        if (D_001DDDAC->wide)
            scale.x = size * 1.3333332f;
        Scale(&scale);
    }
    if (D_001EE3BC) {
        func_0824A8(&model, D_00314220->mesh, 0, 0xFFFF, 1, 0, 0);
    } else {
        struct {
            unsigned short bits;
        } skipped;
        float length;

        func_09DD50(D_00314220->mesh->texture->scale_u, -D_00314220->mesh->texture->scale_v);
        skipped.bits = 0;
        if (item->parts)
            func_0229C8(&skipped.bits, item->parts, -1, -1);
        length = Length(&model.m[8]);
        func_084D08(D_00314220->mesh, D_00222F60, 0, skipped.bits, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    }
    func_0A2670(0, 0, 1, 1, 0xFF0000, 0);
    MatrixMode(1);
    PopMatrix();
    UpdateMatrix();
    MatrixMode(2);
    PopMatrix();
    UpdateMatrix();
    func_0A66B0();
}
