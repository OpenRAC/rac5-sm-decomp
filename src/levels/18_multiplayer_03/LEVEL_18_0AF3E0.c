/* RAC5 role
 * Symbol: func_0AF3E0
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
 * Evidence: D_001AE2B0 holds layouts of 20 bytes, four per page, chosen by
 *   D_001AE354 and D_001AE350. func_101F78 and func_102008 make rotation
 *   matrices, func_102640 multiplies matrices and func_0792A8 draws a model
 *   with a light; the Gum calls are named imports. func_079EB8 steps the
 *   animation of D_002772D0 by one thirtieth of a second. Which menu page this
 *   is, is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0AF3E0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0AF3E0 */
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

extern Preview *D_002772C8;
extern char D_002772D0[];
extern Matrix D_00277288;
extern Matrix D_00277248;
extern Matrix D_001CE200;
extern Display *D_001A2F34;
extern void *D_001F1FE0;
extern int D_001AE3E0;
extern int D_001AE3E4;
extern int D_001AE350;
extern int D_001AE354;
extern Page D_001AE2B0[];
extern OrthoRange D_001AE3F8;
extern float D_001AE3E8;
extern float D_001AE3EC;
extern float D_001AE3F0;
extern float D_001AE3F4;
extern unsigned char D_001AE410;
extern float D_001AE414;
extern float D_001AE418;
extern float D_001AE41C;
extern float D_001AE420;
extern float D_001AE424;
extern unsigned char D_001AE428;
extern unsigned char D_001AE429;
extern unsigned char D_001AE42A;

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
extern void func_079EB8(void *animator, int a, int b, float dt);
extern void func_07CB38(void);
extern void func_07AF88(void *animator);
extern void func_07CB88(void);
extern void func_08EE98(int a);
extern void func_08ED58(int a, int b);
extern void func_08ED60(int a, int b);
extern void func_08ED68(int a, int b);
extern void func_08EBE0(int a);
extern void func_08EE80(int a, int b, int c);
extern void func_08EEA0(int a, int b, int c, int d, int e);
extern void func_090260(int a, int b, int c);
extern void func_090380(int a, int b);
extern void func_0906D8(int a);
extern void func_090888(int a);
extern void func_093540(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_101F78(Matrix *matrix, float angle);
extern void func_102008(Matrix *matrix, float angle);
extern void func_102640(Matrix *out, Matrix *a, Matrix *b);
extern void func_07D4B8(void);
extern void func_08ED78(float a, float b);
extern void func_0792A8(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0AF3E0(void)
{
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    float zoom;
    float scale;

    if (D_002772C8 == 0)
        return;
    if (D_001AE3E0 == 0 && D_001AE3E4 == 0)
        return;
    func_079EB8(D_002772D0, 0, 0, 0.03333333507180214f);
    func_07CB38();
    func_07AF88(D_002772C8->model->animator);
    func_07CB88();
    func_08EE98(0);
    func_08ED58(1, 1);
    func_08ED60(0, 1);
    func_08ED68(0, 0);
    func_08EBE0(9);
    func_08EBE0(4);
    func_08EBE0(0);
    func_08EE80(6, 0, 0xFF);
    func_08EEA0(0, 2, 3, 0, 0);
    if (D_001AE410) {
        func_090260(1, 0, 1);
        func_090380(1, 1);
        func_0906D8(1);
        func_090888(1);
        func_093540(240, 0, 240, 272, 0xFF0000, 0);
        func_090380(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    model = D_00277288;
    scratch.build.pivot = D_001CE200;
    scratch.build.place = D_001CE200;
    D_001AE418 += D_001AE414;
    model = D_001CE200;
    scratch.build.pivot.position.x = D_001AE41C;
    scratch.build.pivot.position.y = D_001AE2B0[D_001AE354].items[D_001AE350].pivot;
    scratch.build.pivot.position.z = D_001AE420;
    scratch.build.place.position.x = D_001AE2B0[D_001AE354].items[D_001AE350].x;
    scratch.build.place.position.y = D_001AE2B0[D_001AE354].items[D_001AE350].y;
    scratch.build.place.position.z = D_001AE424;
    if (D_001AE2B0[D_001AE354].items[D_001AE350].turned) {
        func_101F78(&scratch.build.rotation, D_001AE418);
        func_102008(&scratch.build.quarter, 1.5707963705062866f);
        func_102640(&model, &model, &scratch.build.pivot);
        func_102640(&model, &model, &scratch.build.quarter);
        func_102640(&model, &model, &scratch.build.rotation);
    } else {
        func_101F78(&scratch.build.rotation, D_001AE418);
        func_102640(&model, &model, &scratch.build.pivot);
        func_102640(&model, &model, &scratch.build.rotation);
    }
    func_102640(&model, &model, &scratch.build.place);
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
    if (D_001AE428) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001AE429)
            Gum_Ortho(D_001AE3F8.left, D_001AE3F8.right, D_001AE3F8.bottom, D_001AE3F8.top, D_001AE3F8.near, D_001AE3F8.far);
        Gum_StoreMatrix(&D_00277248);
    }
    if (D_001AE42A && !D_001AE428) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001AE3E8, D_001AE3EC, D_001AE3F0, D_001AE3F4);
    }
    func_07D4B8();
    bounds = D_002772C8->model->bounds;
    zoom = 1.0f;
    if (D_001AE2B0[D_001AE354].items[D_001AE350].scale != 0.0f)
        zoom = D_001AE2B0[D_001AE354].items[D_001AE350].scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_001A2F34->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_08ED78(bounds->center, -bounds->height);
    scale = 1.0f / sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_0792A8(D_002772C8->model, D_001F1FE0, 0.0f, 0, 0, 1, 0, 0.0f, scale, 0, 0);
    func_093540(0, 0, 1, 1, 0xFF0000, 0);
    if (D_001AE428 || D_001AE42A)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
