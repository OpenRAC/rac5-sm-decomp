/* RAC5 role
 * Symbol: func_0BE200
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
 * Evidence: D_001E8BB8 holds layouts of 20 bytes, four per page, chosen by
 *   D_001E8C5C and D_001E8C58. func_11D2C0 and func_11D350 make rotation
 *   matrices, func_11E410 multiplies matrices and func_084D08 draws a model
 *   with a light; the Gum calls are named imports. func_085918 steps the
 *   animation of D_00310790 by one thirtieth of a second. Which menu page this
 *   is, is not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0BE200; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0BE200 */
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

extern Preview *D_00310788;
extern char D_00310790[];
extern Matrix D_00310748;
extern Matrix D_00310708;
extern Matrix D_002019C0;
extern Display *D_001DDDAC;
extern void *D_00222F60;
extern int D_001E8CE8;
extern int D_001E8CEC;
extern int D_001E8C58;
extern int D_001E8C5C;
extern Page D_001E8BB8[];
extern OrthoRange D_001E8D00;
extern float D_001E8CF0;
extern float D_001E8CF4;
extern float D_001E8CF8;
extern float D_001E8CFC;
extern unsigned char D_001E8D18;
extern float D_001E8D1C;
extern float D_001E8D20;
extern float D_001E8D24;
extern float D_001E8D28;
extern float D_001E8D2C;
extern unsigned char D_001E8D30;
extern unsigned char D_001E8D31;
extern unsigned char D_001E8D32;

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
extern void func_085918(void *animator, int a, int b, float dt);
extern void func_088590(void);
extern void func_0869E0(void *animator);
extern void func_0885E0(void);
extern void func_09DE70(int a);
extern void func_09DD30(int a, int b);
extern void func_09DD38(int a, int b);
extern void func_09DD40(int a, int b);
extern void func_09DBC0(int a);
extern void func_09DE58(int a, int b, int c);
extern void func_09DE78(int a, int b, int c, int d, int e);
extern void func_09F2A0(int a, int b, int c);
extern void func_09F3C0(int a, int b);
extern void func_09F718(int a);
extern void func_09F8C8(int a);
extern void func_0A2670(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_11D2C0(Matrix *matrix, float angle);
extern void func_11D350(Matrix *matrix, float angle);
extern void func_11E410(Matrix *out, Matrix *a, Matrix *b);
extern void func_0890B8(void);
extern void func_09DD50(float a, float b);
extern void func_084D08(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0BE200(void)
{
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    float zoom;
    float scale;

    if (D_00310788 == 0)
        return;
    if (D_001E8CE8 == 0 && D_001E8CEC == 0)
        return;
    func_085918(D_00310790, 0, 0, 0.03333333507180214f);
    func_088590();
    func_0869E0(D_00310788->model->animator);
    func_0885E0();
    func_09DE70(0);
    func_09DD30(1, 1);
    func_09DD38(0, 1);
    func_09DD40(0, 0);
    func_09DBC0(9);
    func_09DBC0(4);
    func_09DBC0(0);
    func_09DE58(6, 0, 0xFF);
    func_09DE78(0, 2, 3, 0, 0);
    if (D_001E8D18) {
        func_09F2A0(1, 0, 1);
        func_09F3C0(1, 1);
        func_09F718(1);
        func_09F8C8(1);
        func_0A2670(240, 0, 240, 272, 0xFF0000, 0);
        func_09F3C0(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    model = D_00310748;
    scratch.build.pivot = D_002019C0;
    scratch.build.place = D_002019C0;
    D_001E8D20 += D_001E8D1C;
    model = D_002019C0;
    scratch.build.pivot.position.x = D_001E8D24;
    scratch.build.pivot.position.y = D_001E8BB8[D_001E8C5C].items[D_001E8C58].pivot;
    scratch.build.pivot.position.z = D_001E8D28;
    scratch.build.place.position.x = D_001E8BB8[D_001E8C5C].items[D_001E8C58].x;
    scratch.build.place.position.y = D_001E8BB8[D_001E8C5C].items[D_001E8C58].y;
    scratch.build.place.position.z = D_001E8D2C;
    if (D_001E8BB8[D_001E8C5C].items[D_001E8C58].turned) {
        func_11D2C0(&scratch.build.rotation, D_001E8D20);
        func_11D350(&scratch.build.quarter, 1.5707963705062866f);
        func_11E410(&model, &model, &scratch.build.pivot);
        func_11E410(&model, &model, &scratch.build.quarter);
        func_11E410(&model, &model, &scratch.build.rotation);
    } else {
        func_11D2C0(&scratch.build.rotation, D_001E8D20);
        func_11E410(&model, &model, &scratch.build.pivot);
        func_11E410(&model, &model, &scratch.build.rotation);
    }
    func_11E410(&model, &model, &scratch.build.place);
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
    if (D_001E8D30) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001E8D31)
            Gum_Ortho(D_001E8D00.left, D_001E8D00.right, D_001E8D00.bottom, D_001E8D00.top, D_001E8D00.near, D_001E8D00.far);
        Gum_StoreMatrix(&D_00310708);
    }
    if (D_001E8D32 && !D_001E8D30) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001E8CF0, D_001E8CF4, D_001E8CF8, D_001E8CFC);
    }
    func_0890B8();
    bounds = D_00310788->model->bounds;
    zoom = 1.0f;
    if (D_001E8BB8[D_001E8C5C].items[D_001E8C58].scale != 0.0f)
        zoom = D_001E8BB8[D_001E8C5C].items[D_001E8C58].scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_001DDDAC->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_09DD50(bounds->center, -bounds->height);
    scale = 1.0f / sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_084D08(D_00310788->model, D_00222F60, 0.0f, 0, 0, 1, 0, 0.0f, scale, 0, 0);
    func_0A2670(0, 0, 1, 1, 0xFF0000, 0);
    if (D_001E8D30 || D_001E8D32)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
