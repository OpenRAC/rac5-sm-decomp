/* RAC5 role
 * Symbol: func_0D1000
 * Name: DrawPreviewModel
 * Kind: descriptive
 * Subsystem: HUD / Preview model
 * Confidence: high
 * Behavior: Draws the turning model of the current menu page. It sets up the
 *   drawing state, clears a screen area when asked, builds the matrix from the
 *   angle and the placement of the page, looks at it from four units away,
 *   scales it for the screen shape and draws the mesh either in full or as a
 *   skinned mesh with some parts left out.
 * Evidence: D_0032CAA0 holds the loaded model and func_0CF038 the placement
 *   record of the page. D_002045C4 grows by D_002045C0 on each call and is
 *   passed to func_123E80 as an angle, func_123F10 gets a quarter turn, and
 *   func_125128 multiplies the matrices. The factor 4/3 for wide screens in
 *   D_001F3FAC and the meaning of func_023838, which fills the mask given to
 *   func_088350, are inferred.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0D1000; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0D1000 */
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

extern Model *D_0032CAA0;
extern int D_002045B4;
extern int D_002045B8;
extern unsigned char D_002045BC;
extern unsigned char D_002045BD;
extern float D_002045C0;
extern struct {
    float value;
} D_002045C4;
extern float D_002045C8;
extern float D_002045CC;
extern float D_002045D0;
extern Mat D_0032CA60;
extern Mat D_00217DC0;
extern unsigned char D_0032CAA8[];
extern Screen *D_001F3FAC;
extern int D_0023B7E0;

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

extern Item *func_0CF038(void);
extern void func_088F98(unsigned char *, int, int, float);
extern void func_08BC10(void);
extern void func_08A060(int);
extern void func_08BC60(void);
extern void func_0A0BC0(int);
extern void func_0A0A08(unsigned);
extern void func_0A0A20(unsigned);
extern void func_0A0928(int);
extern void func_0A0A80(int, int);
extern void func_0A0A88(int, int);
extern void func_0A0A90(int, int);
extern void func_0A0A98(void);
extern void func_0A0908(int);
extern void func_0A0BA8(int, int, int);
extern void func_0A0BC8(int, int, int, int, int);
extern void func_0A1FF0(int, int, int);
extern void func_0A2110(int, int);
extern void func_0A2468(int);
extern void func_0A2618(int);
extern void func_0A53C0(int, int, int, int, int, int);
extern void func_123E80(Mat *, float);
extern void func_123F10(Mat *, float);
extern void func_125128(Mat *, Mat *, Mat *);
extern void func_08C960(void);
extern void func_085AF0(Mat *, Mesh *, int, int, int, int, int);
extern void func_0A0AA0(float, float);
extern void func_023838(unsigned short *skipped, int id, int kind, int mode);
extern void func_088350(Mesh *mesh, int matrices, int detail, unsigned int skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit);
extern void func_0A9400(void);

static inline float Length(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void func_0D1000(void)
{
    Mat model;
    Item *item;
    float size;

    if (D_0032CAA0 == 0)
        return;
    if (D_002045B4 == 0 && D_002045B8 == 0)
        return;
    item = func_0CF038();
    if (!D_002045BC) {
        func_088F98(D_0032CAA8, 0, 0, 0.033333335f);
        func_08BC10();
        func_08A060(D_0032CAA0->mesh->skeleton);
        func_08BC60();
    }
    func_0A0BC0(0);
    func_0A0A08(0xFF7F7F7Fu);
    func_0A0A20(0xFFFFFFFFu);
    func_0A0928(7);
    func_0A0A80(1, 1);
    func_0A0A88(0, 1);
    func_0A0A90(0, 0);
    ((void (*)(int, int, int, int))func_0A0A98)(0, 0, 1, 0);
    func_0A0908(9);
    func_0A0908(4);
    func_0A0908(0);
    func_0A0BA8(6, 0, 0xFF);
    func_0A0BC8(0, 2, 3, 0, 0);
    if (D_002045BD) {
        func_0A1FF0(1, 0, 1);
        func_0A2110(1, 1);
        func_0A2468(1);
        func_0A2618(1);
        func_0A53C0(0, 0, 0x1E0, 0x110, 0xFF0000, 0);
        func_0A2110(1, 2);
    }
    MatrixMode(2);
    PushMatrix();
    model = D_0032CA60;
    {
        {
            Mat center;
            Mat move;
            Mat spin;
            Mat tilt;

            D_002045C4.value += D_002045C0;
            center = D_00217DC0;
            move = D_00217DC0;
            model = D_00217DC0;
            center.m[12] = D_002045C8;
            center.m[13] = item->center;
            center.m[14] = D_002045CC;
            move.m[12] = item->x;
            move.m[13] = item->y;
            move.m[14] = D_002045D0;
            if (item->upright) {
                func_123E80(&spin, D_002045C4.value);
                func_123F10(&tilt, 1.5707964f);
                func_125128(&model, &model, &center);
                if (!D_002045BC)
                    func_125128(&model, &model, &tilt);
                func_125128(&model, &model, &spin);
            } else {
                func_123E80(&spin, D_002045C4.value);
                func_125128(&model, &model, &center);
                func_125128(&model, &model, &spin);
            }
            func_125128(&model, &model, &move);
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
    func_08C960();
    size = 1.0f;
    if (item->scale != 0.0f)
        size = item->scale;
    {
        Vec3 scale;

        memset(&scale, 0, sizeof(scale));
        scale.x = size;
        scale.y = size;
        scale.z = size;
        if (D_001F3FAC->wide)
            scale.x = size * 1.3333332f;
        Scale(&scale);
    }
    if (D_002045BC) {
        func_085AF0(&model, D_0032CAA0->mesh, 0, 0xFFFF, 1, 0, 0);
    } else {
        struct {
            unsigned short bits;
        } skipped;
        float length;

        func_0A0AA0(D_0032CAA0->mesh->texture->scale_u, -D_0032CAA0->mesh->texture->scale_v);
        skipped.bits = 0;
        if (item->parts)
            func_023838(&skipped.bits, item->parts, -1, -1);
        length = Length(&model.m[8]);
        func_088350(D_0032CAA0->mesh, D_0023B7E0, 0, skipped.bits, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    }
    func_0A53C0(0, 0, 1, 1, 0xFF0000, 0);
    MatrixMode(1);
    PopMatrix();
    UpdateMatrix();
    MatrixMode(2);
    PopMatrix();
    UpdateMatrix();
    func_0A9400();
}
