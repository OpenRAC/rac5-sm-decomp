/* RAC5 role
 * Symbol: func_09A938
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
 * Evidence: D_0010F510 holds layouts of 20 bytes, four per page, chosen by
 *   D_0010F5B4 and D_0010F5B0. func_0DBD40 and func_0DBDD0 make rotation
 *   matrices, func_0DC2B0 multiplies matrices and func_067598 draws a model
 *   with a light; the Gum calls are named imports. func_0681A8 steps the
 *   animation of D_0019A790 by one thirtieth of a second. Which menu page this
 *   is, is not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x09A938; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x09A938 */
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

extern Preview *D_0019A788;
extern char D_0019A790[];
extern Matrix D_0019A748;
extern Matrix D_0019A708;
extern Matrix D_0012DD00;
extern Display *D_00104194;
extern void *D_001454E0;
extern int D_0010F640;
extern int D_0010F644;
extern int D_0010F5B0;
extern int D_0010F5B4;
extern Page D_0010F510[];
extern OrthoRange D_0010F658;
extern float D_0010F648;
extern float D_0010F64C;
extern float D_0010F650;
extern float D_0010F654;
extern unsigned char D_0010F670;
extern float D_0010F674;
extern float D_0010F678;
extern float D_0010F67C;
extern float D_0010F680;
extern float D_0010F684;
extern unsigned char D_0010F688;
extern unsigned char D_0010F689;
extern unsigned char D_0010F68A;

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
extern void func_0681A8(void *animator, int a, int b, float dt);
extern void func_06AE28(void);
extern void func_069278(void *animator);
extern void func_06AE78(void);
extern void func_07A580(int a);
extern void func_07A440(int a, int b);
extern void func_07A448(int a, int b);
extern void func_07A450(int a, int b);
extern void func_07A2C8(int a);
extern void func_07A568(int a, int b, int c);
extern void func_07A588(int a, int b, int c, int d, int e);
extern void func_07B948(int a, int b, int c);
extern void func_07BA68(int a, int b);
extern void func_07BDC0(int a);
extern void func_07BF70(int a);
extern void func_07EC28(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_0DBD40(Matrix *matrix, float angle);
extern void func_0DBDD0(Matrix *matrix, float angle);
extern void func_0DC2B0(Matrix *out, Matrix *a, Matrix *b);
extern void func_06B7A8(void);
extern void func_07A460(float a, float b);
extern void func_067598(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_09A938(void)
{
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    float zoom;
    float scale;

    if (D_0019A788 == 0)
        return;
    if (D_0010F640 == 0 && D_0010F644 == 0)
        return;
    func_0681A8(D_0019A790, 0, 0, 0.03333333507180214f);
    func_06AE28();
    func_069278(D_0019A788->model->animator);
    func_06AE78();
    func_07A580(0);
    func_07A440(1, 1);
    func_07A448(0, 1);
    func_07A450(0, 0);
    func_07A2C8(9);
    func_07A2C8(4);
    func_07A2C8(0);
    func_07A568(6, 0, 0xFF);
    func_07A588(0, 2, 3, 0, 0);
    if (D_0010F670) {
        func_07B948(1, 0, 1);
        func_07BA68(1, 1);
        func_07BDC0(1);
        func_07BF70(1);
        func_07EC28(240, 0, 240, 272, 0xFF0000, 0);
        func_07BA68(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    model = D_0019A748;
    scratch.build.pivot = D_0012DD00;
    scratch.build.place = D_0012DD00;
    D_0010F678 += D_0010F674;
    model = D_0012DD00;
    scratch.build.pivot.position.x = D_0010F67C;
    scratch.build.pivot.position.y = D_0010F510[D_0010F5B4].items[D_0010F5B0].pivot;
    scratch.build.pivot.position.z = D_0010F680;
    scratch.build.place.position.x = D_0010F510[D_0010F5B4].items[D_0010F5B0].x;
    scratch.build.place.position.y = D_0010F510[D_0010F5B4].items[D_0010F5B0].y;
    scratch.build.place.position.z = D_0010F684;
    if (D_0010F510[D_0010F5B4].items[D_0010F5B0].turned) {
        func_0DBD40(&scratch.build.rotation, D_0010F678);
        func_0DBDD0(&scratch.build.quarter, 1.5707963705062866f);
        func_0DC2B0(&model, &model, &scratch.build.pivot);
        func_0DC2B0(&model, &model, &scratch.build.quarter);
        func_0DC2B0(&model, &model, &scratch.build.rotation);
    } else {
        func_0DBD40(&scratch.build.rotation, D_0010F678);
        func_0DC2B0(&model, &model, &scratch.build.pivot);
        func_0DC2B0(&model, &model, &scratch.build.rotation);
    }
    func_0DC2B0(&model, &model, &scratch.build.place);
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
    if (D_0010F688) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_0010F689)
            Gum_Ortho(D_0010F658.left, D_0010F658.right, D_0010F658.bottom, D_0010F658.top, D_0010F658.near, D_0010F658.far);
        Gum_StoreMatrix(&D_0019A708);
    }
    if (D_0010F68A && !D_0010F688) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_0010F648, D_0010F64C, D_0010F650, D_0010F654);
    }
    func_06B7A8();
    bounds = D_0019A788->model->bounds;
    zoom = 1.0f;
    if (D_0010F510[D_0010F5B4].items[D_0010F5B0].scale != 0.0f)
        zoom = D_0010F510[D_0010F5B4].items[D_0010F5B0].scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_00104194->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_07A460(bounds->center, -bounds->height);
    scale = 1.0f / sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_067598(D_0019A788->model, D_001454E0, 0.0f, 0, 0, 1, 0, 0.0f, scale, 0, 0);
    func_07EC28(0, 0, 1, 1, 0xFF0000, 0);
    if (D_0010F688 || D_0010F68A)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
