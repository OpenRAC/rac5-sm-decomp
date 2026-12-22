/* RAC5 role
 * Symbol: func_0C7E30
 * Name: DrawPreviewModel
 * Kind: descriptive
 * Subsystem: HUD / Preview model
 * Confidence: high
 * Behavior: Draws the turning model of the current menu page. It sets up the
 *   drawing state, clears a screen area when asked, builds the matrix from the
 *   angle and the placement of the page, looks at it from four units away,
 *   scales it for the screen shape and draws the mesh either in full or as a
 *   skinned mesh with some parts left out.
 * Evidence: D_002FDEE0 holds the loaded model and func_0C5E70 the placement
 *   record of the page. D_001D79C4 grows by D_001D79C0 on each call and is
 *   passed to func_114C88 as an angle, func_114D18 gets a quarter turn, and
 *   func_115DD8 multiplies the matrices. The factor 4/3 for wide screens in
 *   D_001C73AC and the meaning of func_0219E0, which fills the mask given to
 *   func_07E210, are inferred.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0C7E30; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0C7E30 */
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

extern Model *D_002FDEE0;
extern int D_001D79B4;
extern int D_001D79B8;
extern unsigned char D_001D79BC;
extern unsigned char D_001D79BD;
extern float D_001D79C0;
extern struct {
    float value;
} D_001D79C4;
extern float D_001D79C8;
extern float D_001D79CC;
extern float D_001D79D0;
extern Mat D_002FDEA0;
extern Mat D_001EAF40;
extern unsigned char D_002FDEE8[];
extern Screen *D_001C73AC;
extern int D_0020CC60;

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

extern Item *func_0C5E70(void);
extern void func_07EE20(unsigned char *, int, int, float);
extern void func_081A98(void);
extern void func_07FEE8(int);
extern void func_081AE8(void);
extern void func_097900(int);
extern void func_097750(unsigned);
extern void func_097768(unsigned);
extern void func_097670(int);
extern void func_0977C0(int, int);
extern void func_0977C8(int, int);
extern void func_0977D0(int, int);
extern void func_0977D8(void);
extern void func_097650(int);
extern void func_0978E8(int, int, int);
extern void func_097908(int, int, int, int, int);
extern void func_098D30(int, int, int);
extern void func_098E50(int, int);
extern void func_0991A8(int);
extern void func_099358(int);
extern void func_09C100(int, int, int, int, int, int);
extern void func_114C88(Mat *, float);
extern void func_114D18(Mat *, float);
extern void func_115DD8(Mat *, Mat *, Mat *);
extern void func_0825C0(void);
extern void func_07B9B0(Mat *, Mesh *, int, int, int, int, int);
extern void func_0977E0(float, float);
extern void func_0219E0(unsigned short *skipped, int id, int kind, int mode);
extern void func_07E210(Mesh *mesh, int matrices, int detail, unsigned int skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit);
extern void func_0A0170(void);

static inline float Length(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void func_0C7E30(void)
{
    Mat model;
    Item *item;
    float size;

    if (D_002FDEE0 == 0)
        return;
    if (D_001D79B4 == 0 && D_001D79B8 == 0)
        return;
    item = func_0C5E70();
    if (!D_001D79BC) {
        func_07EE20(D_002FDEE8, 0, 0, 0.033333335f);
        func_081A98();
        func_07FEE8(D_002FDEE0->mesh->skeleton);
        func_081AE8();
    }
    func_097900(0);
    func_097750(0xFF7F7F7Fu);
    func_097768(0xFFFFFFFFu);
    func_097670(7);
    func_0977C0(1, 1);
    func_0977C8(0, 1);
    func_0977D0(0, 0);
    ((void (*)(int, int, int, int))func_0977D8)(0, 0, 1, 0);
    func_097650(9);
    func_097650(4);
    func_097650(0);
    func_0978E8(6, 0, 0xFF);
    func_097908(0, 2, 3, 0, 0);
    if (D_001D79BD) {
        func_098D30(1, 0, 1);
        func_098E50(1, 1);
        func_0991A8(1);
        func_099358(1);
        func_09C100(0, 0, 0x1E0, 0x110, 0xFF0000, 0);
        func_098E50(1, 2);
    }
    MatrixMode(2);
    PushMatrix();
    model = D_002FDEA0;
    {
        {
            Mat center;
            Mat move;
            Mat spin;
            Mat tilt;

            D_001D79C4.value += D_001D79C0;
            center = D_001EAF40;
            move = D_001EAF40;
            model = D_001EAF40;
            center.m[12] = D_001D79C8;
            center.m[13] = item->center;
            center.m[14] = D_001D79CC;
            move.m[12] = item->x;
            move.m[13] = item->y;
            move.m[14] = D_001D79D0;
            if (item->upright) {
                func_114C88(&spin, D_001D79C4.value);
                func_114D18(&tilt, 1.5707964f);
                func_115DD8(&model, &model, &center);
                if (!D_001D79BC)
                    func_115DD8(&model, &model, &tilt);
                func_115DD8(&model, &model, &spin);
            } else {
                func_114C88(&spin, D_001D79C4.value);
                func_115DD8(&model, &model, &center);
                func_115DD8(&model, &model, &spin);
            }
            func_115DD8(&model, &model, &move);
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
    func_0825C0();
    size = 1.0f;
    if (item->scale != 0.0f)
        size = item->scale;
    {
        Vec3 scale;

        memset(&scale, 0, sizeof(scale));
        scale.x = size;
        scale.y = size;
        scale.z = size;
        if (D_001C73AC->wide)
            scale.x = size * 1.3333332f;
        Scale(&scale);
    }
    if (D_001D79BC) {
        func_07B9B0(&model, D_002FDEE0->mesh, 0, 0xFFFF, 1, 0, 0);
    } else {
        struct {
            unsigned short bits;
        } skipped;
        float length;

        func_0977E0(D_002FDEE0->mesh->texture->scale_u, -D_002FDEE0->mesh->texture->scale_v);
        skipped.bits = 0;
        if (item->parts)
            func_0219E0(&skipped.bits, item->parts, -1, -1);
        length = Length(&model.m[8]);
        func_07E210(D_002FDEE0->mesh, D_0020CC60, 0, skipped.bits, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    }
    func_09C100(0, 0, 1, 1, 0xFF0000, 0);
    MatrixMode(1);
    PopMatrix();
    UpdateMatrix();
    MatrixMode(2);
    PopMatrix();
    UpdateMatrix();
    func_0A0170();
}
