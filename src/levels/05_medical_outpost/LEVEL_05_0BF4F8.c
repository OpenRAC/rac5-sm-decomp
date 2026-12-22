/* RAC5 role
 * Symbol: func_0BF4F8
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
 * Evidence: D_001EE138 holds layouts of 20 bytes, four per page, chosen by
 *   D_001EE1DC and D_001EE1D8. func_11FB48 and func_11FBD8 make rotation
 *   matrices, func_120DF0 multiplies matrices and func_085CA8 draws a model
 *   with a light; the Gum calls are named imports. func_0868B8 steps the
 *   animation of D_00314ED0 by one thirtieth of a second. Which menu page this
 *   is, is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0BF4F8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0BF4F8 */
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

extern Preview *D_00314EC8;
extern char D_00314ED0[];
extern Matrix D_00314E88;
extern Matrix D_00314E48;
extern Matrix D_00206CC0;
extern Display *D_001E332C;
extern void *D_002276A0;
extern int D_001EE268;
extern int D_001EE26C;
extern int D_001EE1D8;
extern int D_001EE1DC;
extern Page D_001EE138[];
extern OrthoRange D_001EE280;
extern float D_001EE270;
extern float D_001EE274;
extern float D_001EE278;
extern float D_001EE27C;
extern unsigned char D_001EE298;
extern float D_001EE29C;
extern float D_001EE2A0;
extern float D_001EE2A4;
extern float D_001EE2A8;
extern float D_001EE2AC;
extern unsigned char D_001EE2B0;
extern unsigned char D_001EE2B1;
extern unsigned char D_001EE2B2;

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
extern void func_0868B8(void *animator, int a, int b, float dt);
extern void func_089530(void);
extern void func_087980(void *animator);
extern void func_089580(void);
extern void func_09F180(int a);
extern void func_09F038(int a, int b);
extern void func_09F040(int a, int b);
extern void func_09F048(int a, int b);
extern void func_09EEC0(int a);
extern void func_09F160(int a, int b, int c);
extern void func_09F188(int a, int b, int c, int d, int e);
extern void func_0A05B0(int a, int b, int c);
extern void func_0A06D0(int a, int b);
extern void func_0A0A28(int a);
extern void func_0A0BD8(int a);
extern void func_0A3980(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_11FB48(Matrix *matrix, float angle);
extern void func_11FBD8(Matrix *matrix, float angle);
extern void func_120DF0(Matrix *out, Matrix *a, Matrix *b);
extern void func_08A058(void);
extern void func_09F058(float a, float b);
extern void func_085CA8(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0BF4F8(void)
{
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    float zoom;
    float scale;

    if (D_00314EC8 == 0)
        return;
    if (D_001EE268 == 0 && D_001EE26C == 0)
        return;
    func_0868B8(D_00314ED0, 0, 0, 0.03333333507180214f);
    func_089530();
    func_087980(D_00314EC8->model->animator);
    func_089580();
    func_09F180(0);
    func_09F038(1, 1);
    func_09F040(0, 1);
    func_09F048(0, 0);
    func_09EEC0(9);
    func_09EEC0(4);
    func_09EEC0(0);
    func_09F160(6, 0, 0xFF);
    func_09F188(0, 2, 3, 0, 0);
    if (D_001EE298) {
        func_0A05B0(1, 0, 1);
        func_0A06D0(1, 1);
        func_0A0A28(1);
        func_0A0BD8(1);
        func_0A3980(240, 0, 240, 272, 0xFF0000, 0);
        func_0A06D0(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    model = D_00314E88;
    scratch.build.pivot = D_00206CC0;
    scratch.build.place = D_00206CC0;
    D_001EE2A0 += D_001EE29C;
    model = D_00206CC0;
    scratch.build.pivot.position.x = D_001EE2A4;
    scratch.build.pivot.position.y = D_001EE138[D_001EE1DC].items[D_001EE1D8].pivot;
    scratch.build.pivot.position.z = D_001EE2A8;
    scratch.build.place.position.x = D_001EE138[D_001EE1DC].items[D_001EE1D8].x;
    scratch.build.place.position.y = D_001EE138[D_001EE1DC].items[D_001EE1D8].y;
    scratch.build.place.position.z = D_001EE2AC;
    if (D_001EE138[D_001EE1DC].items[D_001EE1D8].turned) {
        func_11FB48(&scratch.build.rotation, D_001EE2A0);
        func_11FBD8(&scratch.build.quarter, 1.5707963705062866f);
        func_120DF0(&model, &model, &scratch.build.pivot);
        func_120DF0(&model, &model, &scratch.build.quarter);
        func_120DF0(&model, &model, &scratch.build.rotation);
    } else {
        func_11FB48(&scratch.build.rotation, D_001EE2A0);
        func_120DF0(&model, &model, &scratch.build.pivot);
        func_120DF0(&model, &model, &scratch.build.rotation);
    }
    func_120DF0(&model, &model, &scratch.build.place);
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
    if (D_001EE2B0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001EE2B1)
            Gum_Ortho(D_001EE280.left, D_001EE280.right, D_001EE280.bottom, D_001EE280.top, D_001EE280.near, D_001EE280.far);
        Gum_StoreMatrix(&D_00314E48);
    }
    if (D_001EE2B2 && !D_001EE2B0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001EE270, D_001EE274, D_001EE278, D_001EE27C);
    }
    func_08A058();
    bounds = D_00314EC8->model->bounds;
    zoom = 1.0f;
    if (D_001EE138[D_001EE1DC].items[D_001EE1D8].scale != 0.0f)
        zoom = D_001EE138[D_001EE1DC].items[D_001EE1D8].scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_001E332C->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_09F058(bounds->center, -bounds->height);
    scale = 1.0f / sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_085CA8(D_00314EC8->model, D_002276A0, 0.0f, 0, 0, 1, 0, 0.0f, scale, 0, 0);
    func_0A3980(0, 0, 1, 1, 0xFF0000, 0);
    if (D_001EE2B0 || D_001EE2B2)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
