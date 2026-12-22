/* RAC5 role
 * Symbol: func_0AAC28
 * Name: DrawPreviewModel
 * Kind: descriptive
 * Subsystem: HUD / Preview model
 * Confidence: high
 * Behavior: Draws the turning model of the current menu page. It sets up the
 *   drawing state, clears a screen area when asked, builds the matrix from the
 *   angle and the placement of the page, looks at it from four units away,
 *   scales it for the screen shape and draws the mesh either in full or as a
 *   skinned mesh with some parts left out.
 * Evidence: D_0019E360 holds the loaded model and func_0A8C68 the placement
 *   record of the page. D_00114B54 grows by D_00114B50 on each call and is
 *   passed to func_0DBD40 as an angle, func_0DBDD0 gets a quarter turn, and
 *   func_0DC2B0 multiplies the matrices. The factor 4/3 for wide screens in
 *   D_00104194 and the meaning of func_01E008, which fills the mask given to
 *   func_067598, are inferred.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0AAC28; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0AAC28 */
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

extern Model *D_0019E360;
extern int D_00114B44;
extern int D_00114B48;
extern unsigned char D_00114B4C;
extern unsigned char D_00114B4D;
extern float D_00114B50;
extern struct {
    float value;
} D_00114B54;
extern float D_00114B58;
extern float D_00114B5C;
extern float D_00114B60;
extern Mat D_0019E320;
extern Mat D_0012DD00;
extern unsigned char D_0019E368[];
extern Screen *D_00104194;
extern int D_001454E0;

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

extern Item *func_0A8C68(void);
extern void func_0681A8(unsigned char *, int, int, float);
extern void func_06AE28(void);
extern void func_069278(int);
extern void func_06AE78(void);
extern void func_07A580(int);
extern void func_07A3D0(unsigned);
extern void func_07A3E8(unsigned);
extern void func_07A2E8(int);
extern void func_07A440(int, int);
extern void func_07A448(int, int);
extern void func_07A450(int, int);
extern void func_07A458(void);
extern void func_07A2C8(int);
extern void func_07A568(int, int, int);
extern void func_07A588(int, int, int, int, int);
extern void func_07B948(int, int, int);
extern void func_07BA68(int, int);
extern void func_07BDC0(int);
extern void func_07BF70(int);
extern void func_07EC28(int, int, int, int, int, int);
extern void func_0DBD40(Mat *, float);
extern void func_0DBDD0(Mat *, float);
extern void func_0DC2B0(Mat *, Mat *, Mat *);
extern void func_06B7A8(void);
extern void func_064C78(Mat *, Mesh *, int, int, int, int, int);
extern void func_07A460(float, float);
extern void func_01E008(unsigned short *skipped, int id, int kind, int mode);
extern void func_067598(Mesh *mesh, int matrices, int detail, unsigned int skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit);
extern void func_0821E8(void);

static inline float Length(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void func_0AAC28(void)
{
    Mat model;
    Item *item;
    float size;

    if (D_0019E360 == 0)
        return;
    if (D_00114B44 == 0 && D_00114B48 == 0)
        return;
    item = func_0A8C68();
    if (!D_00114B4C) {
        func_0681A8(D_0019E368, 0, 0, 0.033333335f);
        func_06AE28();
        func_069278(D_0019E360->mesh->skeleton);
        func_06AE78();
    }
    func_07A580(0);
    func_07A3D0(0xFF7F7F7Fu);
    func_07A3E8(0xFFFFFFFFu);
    func_07A2E8(7);
    func_07A440(1, 1);
    func_07A448(0, 1);
    func_07A450(0, 0);
    ((void (*)(int, int, int, int))func_07A458)(0, 0, 1, 0);
    func_07A2C8(9);
    func_07A2C8(4);
    func_07A2C8(0);
    func_07A568(6, 0, 0xFF);
    func_07A588(0, 2, 3, 0, 0);
    if (D_00114B4D) {
        func_07B948(1, 0, 1);
        func_07BA68(1, 1);
        func_07BDC0(1);
        func_07BF70(1);
        func_07EC28(0, 0, 0x1E0, 0x110, 0xFF0000, 0);
        func_07BA68(1, 2);
    }
    MatrixMode(2);
    PushMatrix();
    model = D_0019E320;
    {
        {
            Mat center;
            Mat move;
            Mat spin;
            Mat tilt;

            D_00114B54.value += D_00114B50;
            center = D_0012DD00;
            move = D_0012DD00;
            model = D_0012DD00;
            center.m[12] = D_00114B58;
            center.m[13] = item->center;
            center.m[14] = D_00114B5C;
            move.m[12] = item->x;
            move.m[13] = item->y;
            move.m[14] = D_00114B60;
            if (item->upright) {
                func_0DBD40(&spin, D_00114B54.value);
                func_0DBDD0(&tilt, 1.5707964f);
                func_0DC2B0(&model, &model, &center);
                if (!D_00114B4C)
                    func_0DC2B0(&model, &model, &tilt);
                func_0DC2B0(&model, &model, &spin);
            } else {
                func_0DBD40(&spin, D_00114B54.value);
                func_0DC2B0(&model, &model, &center);
                func_0DC2B0(&model, &model, &spin);
            }
            func_0DC2B0(&model, &model, &move);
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
    func_06B7A8();
    size = 1.0f;
    if (item->scale != 0.0f)
        size = item->scale;
    {
        Vec3 scale;

        memset(&scale, 0, sizeof(scale));
        scale.x = size;
        scale.y = size;
        scale.z = size;
        if (D_00104194->wide)
            scale.x = size * 1.3333332f;
        Scale(&scale);
    }
    if (D_00114B4C) {
        func_064C78(&model, D_0019E360->mesh, 0, 0xFFFF, 1, 0, 0);
    } else {
        struct {
            unsigned short bits;
        } skipped;
        float length;

        func_07A460(D_0019E360->mesh->texture->scale_u, -D_0019E360->mesh->texture->scale_v);
        skipped.bits = 0;
        if (item->parts)
            func_01E008(&skipped.bits, item->parts, -1, -1);
        length = Length(&model.m[8]);
        func_067598(D_0019E360->mesh, D_001454E0, 0, skipped.bits, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    }
    func_07EC28(0, 0, 1, 1, 0xFF0000, 0);
    MatrixMode(1);
    PopMatrix();
    UpdateMatrix();
    MatrixMode(2);
    PopMatrix();
    UpdateMatrix();
    func_0821E8();
}
