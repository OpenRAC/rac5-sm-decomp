/* RAC5 role
 * Symbol: func_0A1598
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
 * Evidence: D_00153A38 holds layouts of 20 bytes, four per page, chosen by
 *   D_00153ADC and D_00153AD8. func_0E9A68 and func_0E9AF8 make rotation
 *   matrices, func_0EA288 multiplies matrices and func_06CA30 draws a model
 *   with a light; the Gum calls are named imports. func_06D640 steps the
 *   animation of D_00240850 by one thirtieth of a second. Which menu page this
 *   is, is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0A1598, LEVEL_21.REL + 0x0A1598; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0A1598 */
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

extern Preview *D_00240848;
extern char D_00240850[];
extern Matrix D_00240808;
extern Matrix D_002407C8;
extern Matrix D_0016C540;
extern Display *D_00148C2C;
extern void *D_00183860;
extern int D_00153B68;
extern int D_00153B6C;
extern int D_00153AD8;
extern int D_00153ADC;
extern Page D_00153A38[];
extern OrthoRange D_00153B80;
extern float D_00153B70;
extern float D_00153B74;
extern float D_00153B78;
extern float D_00153B7C;
extern unsigned char D_00153B98;
extern float D_00153B9C;
extern float D_00153BA0;
extern float D_00153BA4;
extern float D_00153BA8;
extern float D_00153BAC;
extern unsigned char D_00153BB0;
extern unsigned char D_00153BB1;
extern unsigned char D_00153BB2;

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
extern void func_06D640(void *animator, int a, int b, float dt);
extern void func_0702B8(void);
extern void func_06E708(void *animator);
extern void func_070308(void);
extern void func_081520(int a);
extern void func_0813E0(int a, int b);
extern void func_0813E8(int a, int b);
extern void func_0813F0(int a, int b);
extern void func_081270(int a);
extern void func_081508(int a, int b, int c);
extern void func_081528(int a, int b, int c, int d, int e);
extern void func_0828E8(int a, int b, int c);
extern void func_082A08(int a, int b);
extern void func_082D60(int a);
extern void func_082F10(int a);
extern void func_085CB8(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_0E9A68(Matrix *matrix, float angle);
extern void func_0E9AF8(Matrix *matrix, float angle);
extern void func_0EA288(Matrix *out, Matrix *a, Matrix *b);
extern void func_070C20(void);
extern void func_081400(float a, float b);
extern void func_06CA30(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0A1598(void)
{
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    float zoom;
    float scale;

    if (D_00240848 == 0)
        return;
    if (D_00153B68 == 0 && D_00153B6C == 0)
        return;
    func_06D640(D_00240850, 0, 0, 0.03333333507180214f);
    func_0702B8();
    func_06E708(D_00240848->model->animator);
    func_070308();
    func_081520(0);
    func_0813E0(1, 1);
    func_0813E8(0, 1);
    func_0813F0(0, 0);
    func_081270(9);
    func_081270(4);
    func_081270(0);
    func_081508(6, 0, 0xFF);
    func_081528(0, 2, 3, 0, 0);
    if (D_00153B98) {
        func_0828E8(1, 0, 1);
        func_082A08(1, 1);
        func_082D60(1);
        func_082F10(1);
        func_085CB8(240, 0, 240, 272, 0xFF0000, 0);
        func_082A08(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    model = D_00240808;
    scratch.build.pivot = D_0016C540;
    scratch.build.place = D_0016C540;
    D_00153BA0 += D_00153B9C;
    model = D_0016C540;
    scratch.build.pivot.position.x = D_00153BA4;
    scratch.build.pivot.position.y = D_00153A38[D_00153ADC].items[D_00153AD8].pivot;
    scratch.build.pivot.position.z = D_00153BA8;
    scratch.build.place.position.x = D_00153A38[D_00153ADC].items[D_00153AD8].x;
    scratch.build.place.position.y = D_00153A38[D_00153ADC].items[D_00153AD8].y;
    scratch.build.place.position.z = D_00153BAC;
    if (D_00153A38[D_00153ADC].items[D_00153AD8].turned) {
        func_0E9A68(&scratch.build.rotation, D_00153BA0);
        func_0E9AF8(&scratch.build.quarter, 1.5707963705062866f);
        func_0EA288(&model, &model, &scratch.build.pivot);
        func_0EA288(&model, &model, &scratch.build.quarter);
        func_0EA288(&model, &model, &scratch.build.rotation);
    } else {
        func_0E9A68(&scratch.build.rotation, D_00153BA0);
        func_0EA288(&model, &model, &scratch.build.pivot);
        func_0EA288(&model, &model, &scratch.build.rotation);
    }
    func_0EA288(&model, &model, &scratch.build.place);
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
    if (D_00153BB0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_00153BB1)
            Gum_Ortho(D_00153B80.left, D_00153B80.right, D_00153B80.bottom, D_00153B80.top, D_00153B80.near, D_00153B80.far);
        Gum_StoreMatrix(&D_002407C8);
    }
    if (D_00153BB2 && !D_00153BB0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_00153B70, D_00153B74, D_00153B78, D_00153B7C);
    }
    func_070C20();
    bounds = D_00240848->model->bounds;
    zoom = 1.0f;
    if (D_00153A38[D_00153ADC].items[D_00153AD8].scale != 0.0f)
        zoom = D_00153A38[D_00153ADC].items[D_00153AD8].scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_00148C2C->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_081400(bounds->center, -bounds->height);
    scale = 1.0f / sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_06CA30(D_00240848->model, D_00183860, 0.0f, 0, 0, 1, 0, 0.0f, scale, 0, 0);
    func_085CB8(0, 0, 1, 1, 0xFF0000, 0);
    if (D_00153BB0 || D_00153BB2)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
