/* RAC5 role
 * Symbol: func_0C2FB0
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
 * Evidence: D_002130B8 holds layouts of 20 bytes, four per page, chosen by
 *   D_0021315C and D_00213158. func_127200 and func_127290 make rotation
 *   matrices, func_128350 multiplies matrices and func_08A420 draws a model
 *   with a light; the Gum calls are named imports. func_08B030 steps the
 *   animation of D_0033E910 by one thirtieth of a second. Which menu page this
 *   is, is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0C2FB0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0C2FB0 */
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

extern Preview *D_0033E908;
extern char D_0033E910[];
extern Matrix D_0033E8C8;
extern Matrix D_0033E888;
extern Matrix D_0022CAC0;
extern Display *D_002082AC;
extern void *D_002510E0;
extern int D_002131E8;
extern int D_002131EC;
extern int D_00213158;
extern int D_0021315C;
extern Page D_002130B8[];
extern OrthoRange D_00213200;
extern float D_002131F0;
extern float D_002131F4;
extern float D_002131F8;
extern float D_002131FC;
extern unsigned char D_00213218;
extern float D_0021321C;
extern float D_00213220;
extern float D_00213224;
extern float D_00213228;
extern float D_0021322C;
extern unsigned char D_00213230;
extern unsigned char D_00213231;
extern unsigned char D_00213232;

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
extern void func_08B030(void *animator, int a, int b, float dt);
extern void func_08DCA8(void);
extern void func_08C0F8(void *animator);
extern void func_08DCF8(void);
extern void func_0A2BC0(int a);
extern void func_0A2A80(int a, int b);
extern void func_0A2A88(int a, int b);
extern void func_0A2A90(int a, int b);
extern void func_0A2910(int a);
extern void func_0A2BA8(int a, int b, int c);
extern void func_0A2BC8(int a, int b, int c, int d, int e);
extern void func_0A3FF0(int a, int b, int c);
extern void func_0A4110(int a, int b);
extern void func_0A4468(int a);
extern void func_0A4618(int a);
extern void func_0A73C0(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_127200(Matrix *matrix, float angle);
extern void func_127290(Matrix *matrix, float angle);
extern void func_128350(Matrix *out, Matrix *a, Matrix *b);
extern void func_08E7E8(void);
extern void func_0A2AA0(float a, float b);
extern void func_08A420(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0C2FB0(void)
{
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    float zoom;
    float scale;

    if (D_0033E908 == 0)
        return;
    if (D_002131E8 == 0 && D_002131EC == 0)
        return;
    func_08B030(D_0033E910, 0, 0, 0.03333333507180214f);
    func_08DCA8();
    func_08C0F8(D_0033E908->model->animator);
    func_08DCF8();
    func_0A2BC0(0);
    func_0A2A80(1, 1);
    func_0A2A88(0, 1);
    func_0A2A90(0, 0);
    func_0A2910(9);
    func_0A2910(4);
    func_0A2910(0);
    func_0A2BA8(6, 0, 0xFF);
    func_0A2BC8(0, 2, 3, 0, 0);
    if (D_00213218) {
        func_0A3FF0(1, 0, 1);
        func_0A4110(1, 1);
        func_0A4468(1);
        func_0A4618(1);
        func_0A73C0(240, 0, 240, 272, 0xFF0000, 0);
        func_0A4110(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    model = D_0033E8C8;
    scratch.build.pivot = D_0022CAC0;
    scratch.build.place = D_0022CAC0;
    D_00213220 += D_0021321C;
    model = D_0022CAC0;
    scratch.build.pivot.position.x = D_00213224;
    scratch.build.pivot.position.y = D_002130B8[D_0021315C].items[D_00213158].pivot;
    scratch.build.pivot.position.z = D_00213228;
    scratch.build.place.position.x = D_002130B8[D_0021315C].items[D_00213158].x;
    scratch.build.place.position.y = D_002130B8[D_0021315C].items[D_00213158].y;
    scratch.build.place.position.z = D_0021322C;
    if (D_002130B8[D_0021315C].items[D_00213158].turned) {
        func_127200(&scratch.build.rotation, D_00213220);
        func_127290(&scratch.build.quarter, 1.5707963705062866f);
        func_128350(&model, &model, &scratch.build.pivot);
        func_128350(&model, &model, &scratch.build.quarter);
        func_128350(&model, &model, &scratch.build.rotation);
    } else {
        func_127200(&scratch.build.rotation, D_00213220);
        func_128350(&model, &model, &scratch.build.pivot);
        func_128350(&model, &model, &scratch.build.rotation);
    }
    func_128350(&model, &model, &scratch.build.place);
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
    if (D_00213230) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_00213231)
            Gum_Ortho(D_00213200.left, D_00213200.right, D_00213200.bottom, D_00213200.top, D_00213200.near, D_00213200.far);
        Gum_StoreMatrix(&D_0033E888);
    }
    if (D_00213232 && !D_00213230) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_002131F0, D_002131F4, D_002131F8, D_002131FC);
    }
    func_08E7E8();
    bounds = D_0033E908->model->bounds;
    zoom = 1.0f;
    if (D_002130B8[D_0021315C].items[D_00213158].scale != 0.0f)
        zoom = D_002130B8[D_0021315C].items[D_00213158].scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_002082AC->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_0A2AA0(bounds->center, -bounds->height);
    scale = 1.0f / sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_08A420(D_0033E908->model, D_002510E0, 0.0f, 0, 0, 1, 0, 0.0f, scale, 0, 0);
    func_0A73C0(0, 0, 1, 1, 0xFF0000, 0);
    if (D_00213230 || D_00213232)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
