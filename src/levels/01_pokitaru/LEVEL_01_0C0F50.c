/* RAC5 role
 * Symbol: func_0C0F50
 * Name: DrawMenuModelPreview
 * Kind: descriptive
 * Subsystem: Menu / Model preview
 * Confidence: medium
 * Behavior: Draws the turning model of a menu page. It advances the
 *   animation of the model, sets the drawing state, and builds the model
 *   matrix from the page layout: a pivot offset, the running angle, an extra
 *   quarter turn when the layout asks for it, and the place on the screen.
 *   Then it sets a camera four units away, an orthographic or perspective
 *   projection when requested, a uniform scale corrected for wide screens,
 *   draws the lit model and restores the matrices.
 * Evidence: D_001FEDB8 holds layouts of 20 bytes, four per page, chosen by
 *   D_001FEE5C and D_001FEE58. func_123E80 and func_123F10 make rotation
 *   matrices, func_125128 multiplies matrices and func_088350 draws a model
 *   with a light; the Gum calls are named imports. func_088F98 steps the
 *   animation of D_00329010 by one thirtieth of a second. Which menu page this
 *   is, is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0C0F50; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0C0F50 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    float x;
    float y;
    float scale;
    float pivot;
    unsigned char turned;
} Layout;

typedef struct {
    Layout items[4];
} Page;

typedef struct {
    char pad00[8];
    float center;
    float height;
} Bounds;

typedef struct {
    char pad00[0x1C];
    Bounds *bounds;
    void *animator;
} Model;

typedef struct {
    int pad00;
    Model *model;
} Preview;

typedef struct {
    char pad00[0x20];
    int widescreen;
} Display;

typedef struct {
    float left, right, bottom, top, near, far;
} OrthoRange;

typedef union {
    struct {
        Matrix pivot;
        Matrix place;
        Matrix rotation;
        Matrix quarter;
    } build;
    struct {
        Vec4 eye;
        Vec4 target;
        Vec4 up;
    } view;
    Vec3 scale;
} Scratch;

extern Preview *D_00329008;
extern char D_00329010[];
extern Matrix D_00328FC8;
extern Matrix D_00328F88;
extern Matrix D_00217DC0;
extern Display *D_001F3FAC;
extern void *D_0023B7E0;
extern int D_001FEEE8;
extern int D_001FEEEC;
extern int D_001FEE58;
extern int D_001FEE5C;
extern Page D_001FEDB8[];
extern OrthoRange D_001FEF00;
extern float D_001FEEF0;
extern float D_001FEEF4;
extern float D_001FEEF8;
extern float D_001FEEFC;
extern unsigned char D_001FEF18;
extern float D_001FEF1C;
extern float D_001FEF20;
extern float D_001FEF24;
extern float D_001FEF28;
extern float D_001FEF2C;
extern unsigned char D_001FEF30;
extern unsigned char D_001FEF31;
extern unsigned char D_001FEF32;

extern float sqrtf(float x);
extern void *memset(void *p, int c, unsigned int n);
extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_PushMatrix(void) __asm__("PushMatrix__Q34scee3Psp3Gumv");
extern void Gum_PopMatrix(void) __asm__("PopMatrix__Q34scee3Psp3Gumv");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void Gum_LoadIdentity(void) __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void Gum_LoadMatrix(Matrix *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_StoreMatrix(Matrix *m) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void Gum_LookAt(Vec4 *eye, Vec4 *target, Vec4 *up) __asm__("LookAt__Q34scee3Psp3GumPC14ScePspFVector3N21");
extern void Gum_Ortho(float left, float right, float bottom, float top, float near, float far) __asm__("Ortho__Q34scee3Psp3Gumffffff");
extern void Gum_Perspective(float fovy, float aspect, float near, float far) __asm__("Perspective__Q34scee3Psp3Gumffff");
extern void Gum_Scale(Vec3 *v) __asm__("Scale__Q34scee3Psp3GumPC14ScePspFVector3");
extern void func_088F98(void *animator, int a, int b, float dt);
extern void func_08BC10(void);
extern void func_08A060(void *animator);
extern void func_08BC60(void);
extern void func_0A0BC0(int a);
extern void func_0A0A80(int a, int b);
extern void func_0A0A88(int a, int b);
extern void func_0A0A90(int a, int b);
extern void func_0A0908(int a);
extern void func_0A0BA8(int a, int b, int c);
extern void func_0A0BC8(int a, int b, int c, int d, int e);
extern void func_0A1FF0(int a, int b, int c);
extern void func_0A2110(int a, int b);
extern void func_0A2468(int a);
extern void func_0A2618(int a);
extern void func_0A53C0(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_123E80(Matrix *matrix, float angle);
extern void func_123F10(Matrix *matrix, float angle);
extern void func_125128(Matrix *out, Matrix *a, Matrix *b);
extern void func_08C960(void);
extern void func_0A0AA0(float a, float b);
extern void func_088350(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0C0F50(void)
{
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    float zoom;
    float scale;

    if (D_00329008 == 0)
        return;
    if (D_001FEEE8 == 0 && D_001FEEEC == 0)
        return;
    func_088F98(D_00329010, 0, 0, 0.03333333507180214f);
    func_08BC10();
    func_08A060(D_00329008->model->animator);
    func_08BC60();
    func_0A0BC0(0);
    func_0A0A80(1, 1);
    func_0A0A88(0, 1);
    func_0A0A90(0, 0);
    func_0A0908(9);
    func_0A0908(4);
    func_0A0908(0);
    func_0A0BA8(6, 0, 0xFF);
    func_0A0BC8(0, 2, 3, 0, 0);
    if (D_001FEF18) {
        func_0A1FF0(1, 0, 1);
        func_0A2110(1, 1);
        func_0A2468(1);
        func_0A2618(1);
        func_0A53C0(240, 0, 240, 272, 0xFF0000, 0);
        func_0A2110(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    model = D_00328FC8;
    scratch.build.pivot = D_00217DC0;
    scratch.build.place = D_00217DC0;
    D_001FEF20 += D_001FEF1C;
    model = D_00217DC0;
    scratch.build.pivot.position.x = D_001FEF24;
    scratch.build.pivot.position.y = D_001FEDB8[D_001FEE5C].items[D_001FEE58].pivot;
    scratch.build.pivot.position.z = D_001FEF28;
    scratch.build.place.position.x = D_001FEDB8[D_001FEE5C].items[D_001FEE58].x;
    scratch.build.place.position.y = D_001FEDB8[D_001FEE5C].items[D_001FEE58].y;
    scratch.build.place.position.z = D_001FEF2C;
    if (D_001FEDB8[D_001FEE5C].items[D_001FEE58].turned) {
        func_123E80(&scratch.build.rotation, D_001FEF20);
        func_123F10(&scratch.build.quarter, 1.5707963705062866f);
        func_125128(&model, &model, &scratch.build.pivot);
        func_125128(&model, &model, &scratch.build.quarter);
        func_125128(&model, &model, &scratch.build.rotation);
    } else {
        func_123E80(&scratch.build.rotation, D_001FEF20);
        func_125128(&model, &model, &scratch.build.pivot);
        func_125128(&model, &model, &scratch.build.rotation);
    }
    func_125128(&model, &model, &scratch.build.place);
    Gum_LoadMatrix(&model);
    Gum_MatrixMode(1);
    Gum_PushMatrix();
    Gum_LoadIdentity();
    scratch.view.eye.x = 0.0f;
    scratch.view.eye.y = 0.0f;
    scratch.view.eye.z = 4.0f;
    scratch.view.target.x = 0.0f;
    scratch.view.target.y = 0.0f;
    scratch.view.target.z = 0.0f;
    scratch.view.up.x = 0.0f;
    scratch.view.up.y = 1.0f;
    scratch.view.up.z = 0.0f;
    Gum_LookAt(&scratch.view.eye, &scratch.view.target, &scratch.view.up);
    if (D_001FEF30) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001FEF31)
            Gum_Ortho(D_001FEF00.left, D_001FEF00.right, D_001FEF00.bottom, D_001FEF00.top, D_001FEF00.near, D_001FEF00.far);
        Gum_StoreMatrix(&D_00328F88);
    }
    if (D_001FEF32 && !D_001FEF30) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001FEEF0, D_001FEEF4, D_001FEEF8, D_001FEEFC);
    }
    func_08C960();
    bounds = D_00329008->model->bounds;
    zoom = 1.0f;
    if (D_001FEDB8[D_001FEE5C].items[D_001FEE58].scale != 0.0f)
        zoom = D_001FEDB8[D_001FEE5C].items[D_001FEE58].scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_001F3FAC->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_0A0AA0(bounds->center, -bounds->height);
    scale = 1.0f / sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_088350(D_00329008->model, D_0023B7E0, 0.0f, 0, 0, 1, 0, 0.0f, scale, 0, 0);
    func_0A53C0(0, 0, 1, 1, 0xFF0000, 0);
    if (D_001FEF30 || D_001FEF32)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
