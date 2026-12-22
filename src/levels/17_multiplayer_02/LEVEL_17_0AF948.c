/* RAC5 role
 * Symbol: func_0AF948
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
 * Evidence: D_001A0430 holds layouts of 20 bytes, four per page, chosen by
 *   D_01A04D4 and D_01A04D0. func_102CC0 and func_102D50 make rotation
 *   matrices, func_103388 multiplies matrices and func_07A3A0 draws a model
 *   with a light; the Gum calls are named imports. func_07AFB0 steps the
 *   animation of D_00268250 by one thirtieth of a second. Which menu page this
 *   is, is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0AF948; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0AF948 */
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

extern Preview *D_00268248;
extern char D_00268250[];
extern Matrix D_00268208;
extern Matrix D_002681C8;
extern Matrix D_001C0100;
extern Display *D_001950B4;
extern void *D_001E2F60;
extern int D_001A0560;
extern int D_001A0564;
extern int D_01A04D0;
extern int D_01A04D4;
extern Page D_001A0430[];
extern OrthoRange D_001A0578;
extern float D_001A0568;
extern float D_001A056C;
extern float D_001A0570;
extern float D_001A0574;
extern unsigned char D_001A0590;
extern float D_001A0594;
extern float D_001A0598;
extern float D_001A059C;
extern float D_001A05A0;
extern float D_001A05A4;
extern unsigned char D_001A05A8;
extern unsigned char D_001A05A9;
extern unsigned char D_001A05AA;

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
extern void func_07AFB0(void *animator, int a, int b, float dt);
extern void func_07DC30(void);
extern void func_07C080(void *animator);
extern void func_07DC80(void);
extern void func_08F380(int a);
extern void func_08F240(int a, int b);
extern void func_08F248(int a, int b);
extern void func_08F250(int a, int b);
extern void func_08F0C0(int a);
extern void func_08F368(int a, int b, int c);
extern void func_08F388(int a, int b, int c, int d, int e);
extern void func_090748(int a, int b, int c);
extern void func_090868(int a, int b);
extern void func_090BC0(int a);
extern void func_090D70(int a);
extern void func_093A28(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_102CC0(Matrix *matrix, float angle);
extern void func_102D50(Matrix *matrix, float angle);
extern void func_103388(Matrix *out, Matrix *a, Matrix *b);
extern void func_07E5B0(void);
extern void func_08F260(float a, float b);
extern void func_07A3A0(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0AF948(void)
{
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    float zoom;
    float scale;

    if (D_00268248 == 0)
        return;
    if (D_001A0560 == 0 && D_001A0564 == 0)
        return;
    func_07AFB0(D_00268250, 0, 0, 0.03333333507180214f);
    func_07DC30();
    func_07C080(D_00268248->model->animator);
    func_07DC80();
    func_08F380(0);
    func_08F240(1, 1);
    func_08F248(0, 1);
    func_08F250(0, 0);
    func_08F0C0(9);
    func_08F0C0(4);
    func_08F0C0(0);
    func_08F368(6, 0, 0xFF);
    func_08F388(0, 2, 3, 0, 0);
    if (D_001A0590) {
        func_090748(1, 0, 1);
        func_090868(1, 1);
        func_090BC0(1);
        func_090D70(1);
        func_093A28(240, 0, 240, 272, 0xFF0000, 0);
        func_090868(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    model = D_00268208;
    scratch.build.pivot = D_001C0100;
    scratch.build.place = D_001C0100;
    D_001A0598 += D_001A0594;
    model = D_001C0100;
    scratch.build.pivot.position.x = D_001A059C;
    scratch.build.pivot.position.y = D_001A0430[D_01A04D4].items[D_01A04D0].pivot;
    scratch.build.pivot.position.z = D_001A05A0;
    scratch.build.place.position.x = D_001A0430[D_01A04D4].items[D_01A04D0].x;
    scratch.build.place.position.y = D_001A0430[D_01A04D4].items[D_01A04D0].y;
    scratch.build.place.position.z = D_001A05A4;
    if (D_001A0430[D_01A04D4].items[D_01A04D0].turned) {
        func_102CC0(&scratch.build.rotation, D_001A0598);
        func_102D50(&scratch.build.quarter, 1.5707963705062866f);
        func_103388(&model, &model, &scratch.build.pivot);
        func_103388(&model, &model, &scratch.build.quarter);
        func_103388(&model, &model, &scratch.build.rotation);
    } else {
        func_102CC0(&scratch.build.rotation, D_001A0598);
        func_103388(&model, &model, &scratch.build.pivot);
        func_103388(&model, &model, &scratch.build.rotation);
    }
    func_103388(&model, &model, &scratch.build.place);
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
    if (D_001A05A8) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001A05A9)
            Gum_Ortho(D_001A0578.left, D_001A0578.right, D_001A0578.bottom, D_001A0578.top, D_001A0578.near, D_001A0578.far);
        Gum_StoreMatrix(&D_002681C8);
    }
    if (D_001A05AA && !D_001A05A8) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001A0568, D_001A056C, D_001A0570, D_001A0574);
    }
    func_07E5B0();
    bounds = D_00268248->model->bounds;
    zoom = 1.0f;
    if (D_001A0430[D_01A04D4].items[D_01A04D0].scale != 0.0f)
        zoom = D_001A0430[D_01A04D4].items[D_01A04D0].scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_001950B4->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_08F260(bounds->center, -bounds->height);
    scale = 1.0f / sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_07A3A0(D_00268248->model, D_001E2F60, 0.0f, 0, 0, 1, 0, 0.0f, scale, 0, 0);
    func_093A28(0, 0, 1, 1, 0xFF0000, 0);
    if (D_001A05A8 || D_001A05AA)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
