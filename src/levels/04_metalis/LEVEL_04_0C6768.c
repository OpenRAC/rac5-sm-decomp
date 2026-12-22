/* RAC5 role
 * Symbol: func_0C6768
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
 * Evidence: D_00218278 holds layouts of 20 bytes, four per page, chosen by
 *   D_021831C and D_0218318. func_12FCE8 and func_12FD78 make rotation
 *   matrices, func_1310E8 multiplies matrices and func_08B658 draws a model
 *   with a light; the Gum calls are named imports. func_08C268 steps the
 *   animation of D_00343810 by one thirtieth of a second. Which menu page this
 *   is, is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0C6768; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0C6768 */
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

extern Preview *D_00343808;
extern char D_00343810[];
extern Matrix D_003437C8;
extern Matrix D_00343788;
extern Matrix D_00231740;
extern Display *D_0020D12C;
extern void *D_00255FE0;
extern int D_002183A8;
extern int D_002183AC;
extern int D_0218318;
extern int D_021831C;
extern Page D_00218278[];
extern OrthoRange D_002183C0;
extern float D_002183B0;
extern float D_002183B4;
extern float D_002183B8;
extern float D_002183BC;
extern unsigned char D_002183D8;
extern float D_002183DC;
extern float D_002183E0;
extern float D_002183E4;
extern float D_002183E8;
extern float D_002183EC;
extern unsigned char D_002183F0;
extern unsigned char D_002183F1;
extern unsigned char D_002183F2;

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
extern void func_08C268(void *animator, int a, int b, float dt);
extern void func_08EEE0(void);
extern void func_08D330(void *animator);
extern void func_08EF30(void);
extern void func_0A5DD0(int a);
extern void func_0A5C90(int a, int b);
extern void func_0A5C98(int a, int b);
extern void func_0A5CA0(int a, int b);
extern void func_0A5B20(int a);
extern void func_0A5DB8(int a, int b, int c);
extern void func_0A5DD8(int a, int b, int c, int d, int e);
extern void func_0A7200(int a, int b, int c);
extern void func_0A7320(int a, int b);
extern void func_0A7678(int a);
extern void func_0A7828(int a);
extern void func_0AA5D0(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_12FCE8(Matrix *matrix, float angle);
extern void func_12FD78(Matrix *matrix, float angle);
extern void func_1310E8(Matrix *out, Matrix *a, Matrix *b);
extern void func_08FA58(void);
extern void func_0A5CB0(float a, float b);
extern void func_08B658(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0C6768(void)
{
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    float zoom;
    float scale;

    if (D_00343808 == 0)
        return;
    if (D_002183A8 == 0 && D_002183AC == 0)
        return;
    func_08C268(D_00343810, 0, 0, 0.03333333507180214f);
    func_08EEE0();
    func_08D330(D_00343808->model->animator);
    func_08EF30();
    func_0A5DD0(0);
    func_0A5C90(1, 1);
    func_0A5C98(0, 1);
    func_0A5CA0(0, 0);
    func_0A5B20(9);
    func_0A5B20(4);
    func_0A5B20(0);
    func_0A5DB8(6, 0, 0xFF);
    func_0A5DD8(0, 2, 3, 0, 0);
    if (D_002183D8) {
        func_0A7200(1, 0, 1);
        func_0A7320(1, 1);
        func_0A7678(1);
        func_0A7828(1);
        func_0AA5D0(240, 0, 240, 272, 0xFF0000, 0);
        func_0A7320(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    model = D_003437C8;
    scratch.build.pivot = D_00231740;
    scratch.build.place = D_00231740;
    D_002183E0 += D_002183DC;
    model = D_00231740;
    scratch.build.pivot.position.x = D_002183E4;
    scratch.build.pivot.position.y = D_00218278[D_021831C].items[D_0218318].pivot;
    scratch.build.pivot.position.z = D_002183E8;
    scratch.build.place.position.x = D_00218278[D_021831C].items[D_0218318].x;
    scratch.build.place.position.y = D_00218278[D_021831C].items[D_0218318].y;
    scratch.build.place.position.z = D_002183EC;
    if (D_00218278[D_021831C].items[D_0218318].turned) {
        func_12FCE8(&scratch.build.rotation, D_002183E0);
        func_12FD78(&scratch.build.quarter, 1.5707963705062866f);
        func_1310E8(&model, &model, &scratch.build.pivot);
        func_1310E8(&model, &model, &scratch.build.quarter);
        func_1310E8(&model, &model, &scratch.build.rotation);
    } else {
        func_12FCE8(&scratch.build.rotation, D_002183E0);
        func_1310E8(&model, &model, &scratch.build.pivot);
        func_1310E8(&model, &model, &scratch.build.rotation);
    }
    func_1310E8(&model, &model, &scratch.build.place);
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
    if (D_002183F0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_002183F1)
            Gum_Ortho(D_002183C0.left, D_002183C0.right, D_002183C0.bottom, D_002183C0.top, D_002183C0.near, D_002183C0.far);
        Gum_StoreMatrix(&D_00343788);
    }
    if (D_002183F2 && !D_002183F0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_002183B0, D_002183B4, D_002183B8, D_002183BC);
    }
    func_08FA58();
    bounds = D_00343808->model->bounds;
    zoom = 1.0f;
    if (D_00218278[D_021831C].items[D_0218318].scale != 0.0f)
        zoom = D_00218278[D_021831C].items[D_0218318].scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_0020D12C->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_0A5CB0(bounds->center, -bounds->height);
    scale = 1.0f / sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_08B658(D_00343808->model, D_00255FE0, 0.0f, 0, 0, 1, 0, 0.0f, scale, 0, 0);
    func_0AA5D0(0, 0, 1, 1, 0xFF0000, 0);
    if (D_002183F0 || D_002183F2)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
