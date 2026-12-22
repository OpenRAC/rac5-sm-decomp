/* RAC5 role
 * Symbol: func_0D0DE8
 * Name: DrawPreviewModel
 * Kind: descriptive
 * Subsystem: HUD / Preview model
 * Confidence: high
 * Behavior: Draws the turning model of the current menu page. It sets up the
 *   drawing state, clears a screen area when asked, builds the matrix from the
 *   angle and the placement of the page, looks at it from four units away,
 *   scales it for the screen shape and draws the mesh either in full or as a
 *   skinned mesh with some parts left out.
 * Evidence: D_00347920 holds the loaded model and func_0CEE20 the placement
 *   record of the page. D_0021CC44 grows by D_0021CC40 on each call and is
 *   passed to func_1221C0 as an angle, func_122250 gets a quarter turn, and
 *   func_123310 multiplies the matrices. The factor 4/3 for wide screens in
 *   D_0020C62C and the meaning of func_0235A0, which fills the mask given to
 *   func_0881A8, are inferred.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0D0DE8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0D0DE8 */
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

extern Model *D_00347920;
extern int D_0021CC34;
extern int D_0021CC38;
extern unsigned char D_0021CC3C;
extern unsigned char D_0021CC3D;
extern float D_0021CC40;
extern struct {
    float value;
} D_0021CC44;
extern float D_0021CC48;
extern float D_0021CC4C;
extern float D_0021CC50;
extern Mat D_003478E0;
extern Mat D_00230CC0;
extern unsigned char D_00347928[];
extern Screen *D_0020C62C;
extern int D_00256660;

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

extern Item *func_0CEE20(void);
extern void func_088DB8(unsigned char *, int, int, float);
extern void func_08BA30(void);
extern void func_089E80(int);
extern void func_08BA80(void);
extern void func_0A0940(int);
extern void func_0A0790(unsigned);
extern void func_0A07A8(unsigned);
extern void func_0A06B0(int);
extern void func_0A0800(int, int);
extern void func_0A0808(int, int);
extern void func_0A0810(int, int);
extern void func_0A0818(void);
extern void func_0A0690(int);
extern void func_0A0928(int, int, int);
extern void func_0A0948(int, int, int, int, int);
extern void func_0A1D70(int, int, int);
extern void func_0A1E90(int, int);
extern void func_0A21E8(int);
extern void func_0A2398(int);
extern void func_0A5140(int, int, int, int, int, int);
extern void func_1221C0(Mat *, float);
extern void func_122250(Mat *, float);
extern void func_123310(Mat *, Mat *, Mat *);
extern void func_08C590(void);
extern void func_085948(Mat *, Mesh *, int, int, int, int, int);
extern void func_0A0820(float, float);
extern void func_0235A0(unsigned short *skipped, int id, int kind, int mode);
extern void func_0881A8(Mesh *mesh, int matrices, int detail, unsigned int skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit);
extern void func_0A9180(void);

static inline float Length(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void func_0D0DE8(void)
{
    Mat model;
    Item *item;
    float size;

    if (D_00347920 == 0)
        return;
    if (D_0021CC34 == 0 && D_0021CC38 == 0)
        return;
    item = func_0CEE20();
    if (!D_0021CC3C) {
        func_088DB8(D_00347928, 0, 0, 0.033333335f);
        func_08BA30();
        func_089E80(D_00347920->mesh->skeleton);
        func_08BA80();
    }
    func_0A0940(0);
    func_0A0790(0xFF7F7F7Fu);
    func_0A07A8(0xFFFFFFFFu);
    func_0A06B0(7);
    func_0A0800(1, 1);
    func_0A0808(0, 1);
    func_0A0810(0, 0);
    ((void (*)(int, int, int, int))func_0A0818)(0, 0, 1, 0);
    func_0A0690(9);
    func_0A0690(4);
    func_0A0690(0);
    func_0A0928(6, 0, 0xFF);
    func_0A0948(0, 2, 3, 0, 0);
    if (D_0021CC3D) {
        func_0A1D70(1, 0, 1);
        func_0A1E90(1, 1);
        func_0A21E8(1);
        func_0A2398(1);
        func_0A5140(0, 0, 0x1E0, 0x110, 0xFF0000, 0);
        func_0A1E90(1, 2);
    }
    MatrixMode(2);
    PushMatrix();
    model = D_003478E0;
    {
        {
            Mat center;
            Mat move;
            Mat spin;
            Mat tilt;

            D_0021CC44.value += D_0021CC40;
            center = D_00230CC0;
            move = D_00230CC0;
            model = D_00230CC0;
            center.m[12] = D_0021CC48;
            center.m[13] = item->center;
            center.m[14] = D_0021CC4C;
            move.m[12] = item->x;
            move.m[13] = item->y;
            move.m[14] = D_0021CC50;
            if (item->upright) {
                func_1221C0(&spin, D_0021CC44.value);
                func_122250(&tilt, 1.5707964f);
                func_123310(&model, &model, &center);
                if (!D_0021CC3C)
                    func_123310(&model, &model, &tilt);
                func_123310(&model, &model, &spin);
            } else {
                func_1221C0(&spin, D_0021CC44.value);
                func_123310(&model, &model, &center);
                func_123310(&model, &model, &spin);
            }
            func_123310(&model, &model, &move);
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
    func_08C590();
    size = 1.0f;
    if (item->scale != 0.0f)
        size = item->scale;
    {
        Vec3 scale;

        memset(&scale, 0, sizeof(scale));
        scale.x = size;
        scale.y = size;
        scale.z = size;
        if (D_0020C62C->wide)
            scale.x = size * 1.3333332f;
        Scale(&scale);
    }
    if (D_0021CC3C) {
        func_085948(&model, D_00347920->mesh, 0, 0xFFFF, 1, 0, 0);
    } else {
        struct {
            unsigned short bits;
        } skipped;
        float length;

        func_0A0820(D_00347920->mesh->texture->scale_u, -D_00347920->mesh->texture->scale_v);
        skipped.bits = 0;
        if (item->parts)
            func_0235A0(&skipped.bits, item->parts, -1, -1);
        length = Length(&model.m[8]);
        func_0881A8(D_00347920->mesh, D_00256660, 0, skipped.bits, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    }
    func_0A5140(0, 0, 1, 1, 0xFF0000, 0);
    MatrixMode(1);
    PopMatrix();
    UpdateMatrix();
    MatrixMode(2);
    PopMatrix();
    UpdateMatrix();
    func_0A9180();
}
