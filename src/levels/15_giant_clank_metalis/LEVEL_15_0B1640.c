/* RAC5 role
 * Symbol: func_0B1640
 * Name: DrawPreviewModel
 * Kind: descriptive
 * Subsystem: HUD / Preview model
 * Confidence: high
 * Behavior: Draws the turning model of the current menu page. It sets up the
 *   drawing state, clears a screen area when asked, builds the matrix from the
 *   angle and the placement of the page, looks at it from four units away,
 *   scales it for the screen shape and draws the mesh either in full or as a
 *   skinned mesh with some parts left out.
 * Evidence: D_002442E0 holds the loaded model and func_0AF680 the placement
 *   record of the page. D_00159244 grows by D_00159240 on each call and is
 *   passed to func_0E9A68 as an angle, func_0E9AF8 gets a quarter turn, and
 *   func_0EA288 multiplies the matrices. The factor 4/3 for wide screens in
 *   D_00148C2C and the meaning of func_01DCC0, which fills the mask given to
 *   func_06CA30, are inferred.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0B1640, LEVEL_21.REL + 0x0B1640; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0B1640 */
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

extern Model *D_002442E0;
extern int D_00159234;
extern int D_00159238;
extern unsigned char D_0015923C;
extern unsigned char D_0015923D;
extern float D_00159240;
extern struct {
    float value;
} D_00159244;
extern float D_00159248;
extern float D_0015924C;
extern float D_00159250;
extern Mat D_002442A0;
extern Mat D_0016C540;
extern unsigned char D_002442E8[];
extern Screen *D_00148C2C;
extern int D_00183860;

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

extern Item *func_0AF680(void);
extern void func_06D640(unsigned char *, int, int, float);
extern void func_0702B8(void);
extern void func_06E708(int);
extern void func_070308(void);
extern void func_081520(int);
extern void func_081370(unsigned);
extern void func_081388(unsigned);
extern void func_081290(int);
extern void func_0813E0(int, int);
extern void func_0813E8(int, int);
extern void func_0813F0(int, int);
extern void func_0813F8(void);
extern void func_081270(int);
extern void func_081508(int, int, int);
extern void func_081528(int, int, int, int, int);
extern void func_0828E8(int, int, int);
extern void func_082A08(int, int);
extern void func_082D60(int);
extern void func_082F10(int);
extern void func_085CB8(int, int, int, int, int, int);
extern void func_0E9A68(Mat *, float);
extern void func_0E9AF8(Mat *, float);
extern void func_0EA288(Mat *, Mat *, Mat *);
extern void func_070C20(void);
extern void func_06A1D0(Mat *, Mesh *, int, int, int, int, int);
extern void func_081400(float, float);
extern void func_01DCC0(unsigned short *skipped, int id, int kind, int mode);
extern void func_06CA30(Mesh *mesh, int matrices, int detail, unsigned int skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit);
extern void func_089CC8(void);

static inline float Length(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void func_0B1640(void)
{
    Mat model;
    Item *item;
    float size;

    if (D_002442E0 == 0)
        return;
    if (D_00159234 == 0 && D_00159238 == 0)
        return;
    item = func_0AF680();
    if (!D_0015923C) {
        func_06D640(D_002442E8, 0, 0, 0.033333335f);
        func_0702B8();
        func_06E708(D_002442E0->mesh->skeleton);
        func_070308();
    }
    func_081520(0);
    func_081370(0xFF7F7F7Fu);
    func_081388(0xFFFFFFFFu);
    func_081290(7);
    func_0813E0(1, 1);
    func_0813E8(0, 1);
    func_0813F0(0, 0);
    ((void (*)(int, int, int, int))func_0813F8)(0, 0, 1, 0);
    func_081270(9);
    func_081270(4);
    func_081270(0);
    func_081508(6, 0, 0xFF);
    func_081528(0, 2, 3, 0, 0);
    if (D_0015923D) {
        func_0828E8(1, 0, 1);
        func_082A08(1, 1);
        func_082D60(1);
        func_082F10(1);
        func_085CB8(0, 0, 0x1E0, 0x110, 0xFF0000, 0);
        func_082A08(1, 2);
    }
    MatrixMode(2);
    PushMatrix();
    model = D_002442A0;
    {
        {
            Mat center;
            Mat move;
            Mat spin;
            Mat tilt;

            D_00159244.value += D_00159240;
            center = D_0016C540;
            move = D_0016C540;
            model = D_0016C540;
            center.m[12] = D_00159248;
            center.m[13] = item->center;
            center.m[14] = D_0015924C;
            move.m[12] = item->x;
            move.m[13] = item->y;
            move.m[14] = D_00159250;
            if (item->upright) {
                func_0E9A68(&spin, D_00159244.value);
                func_0E9AF8(&tilt, 1.5707964f);
                func_0EA288(&model, &model, &center);
                if (!D_0015923C)
                    func_0EA288(&model, &model, &tilt);
                func_0EA288(&model, &model, &spin);
            } else {
                func_0E9A68(&spin, D_00159244.value);
                func_0EA288(&model, &model, &center);
                func_0EA288(&model, &model, &spin);
            }
            func_0EA288(&model, &model, &move);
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
    func_070C20();
    size = 1.0f;
    if (item->scale != 0.0f)
        size = item->scale;
    {
        Vec3 scale;

        memset(&scale, 0, sizeof(scale));
        scale.x = size;
        scale.y = size;
        scale.z = size;
        if (D_00148C2C->wide)
            scale.x = size * 1.3333332f;
        Scale(&scale);
    }
    if (D_0015923C) {
        func_06A1D0(&model, D_002442E0->mesh, 0, 0xFFFF, 1, 0, 0);
    } else {
        struct {
            unsigned short bits;
        } skipped;
        float length;

        func_081400(D_002442E0->mesh->texture->scale_u, -D_002442E0->mesh->texture->scale_v);
        skipped.bits = 0;
        if (item->parts)
            func_01DCC0(&skipped.bits, item->parts, -1, -1);
        length = Length(&model.m[8]);
        func_06CA30(D_002442E0->mesh, D_00183860, 0, skipped.bits, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    }
    func_085CB8(0, 0, 1, 1, 0xFF0000, 0);
    MatrixMode(1);
    PopMatrix();
    UpdateMatrix();
    MatrixMode(2);
    PopMatrix();
    UpdateMatrix();
    func_089CC8();
}
