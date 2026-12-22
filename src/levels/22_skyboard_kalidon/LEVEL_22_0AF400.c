/* RAC5 role
 * Symbol: func_0AF400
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
 * Evidence: D_0015E138 holds layouts of 20 bytes, four per page, chosen by
 *   D_0015E1DC and D_0015E1D8. func_0FD030 and func_0FD0C0 make rotation
 *   matrices, func_0FD6F8 multiplies matrices and func_079768 draws a model
 *   with a light; the Gum calls are named imports. func_07A378 steps the
 *   animation of D_0027EBD0 by one thirtieth of a second. Which menu page this
 *   is, is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0AF400; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0AF400 */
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

extern Preview *D_0027EBC8;
extern char D_0027EBD0[];
extern Matrix D_0027EB88;
extern Matrix D_0027EB48;
extern Matrix D_00175240;
extern Display *D_0015332C;
extern void *D_001913E0;
extern int D_0015E268;
extern int D_0015E26C;
extern int D_0015E1D8;
extern int D_0015E1DC;
extern Page D_0015E138[];
extern OrthoRange D_0015E280;
extern float D_0015E270;
extern float D_0015E274;
extern float D_0015E278;
extern float D_0015E27C;
extern unsigned char D_0015E298;
extern float D_0015E29C;
extern float D_0015E2A0;
extern float D_0015E2A4;
extern float D_0015E2A8;
extern float D_0015E2AC;
extern unsigned char D_0015E2B0;
extern unsigned char D_0015E2B1;
extern unsigned char D_0015E2B2;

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
extern void func_07A378(void *animator, int a, int b, float dt);
extern void func_07CFF0(void);
extern void func_07B440(void *animator);
extern void func_07D040(void);
extern void func_08F238(int a);
extern void func_08F0F8(int a, int b);
extern void func_08F100(int a, int b);
extern void func_08F108(int a, int b);
extern void func_08EF88(int a);
extern void func_08F220(int a, int b, int c);
extern void func_08F240(int a, int b, int c, int d, int e);
extern void func_090600(int a, int b, int c);
extern void func_090720(int a, int b);
extern void func_090A78(int a);
extern void func_090C28(int a);
extern void func_0939D0(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_0FD030(Matrix *matrix, float angle);
extern void func_0FD0C0(Matrix *matrix, float angle);
extern void func_0FD6F8(Matrix *out, Matrix *a, Matrix *b);
extern void func_07D970(void);
extern void func_08F118(float a, float b);
extern void func_079768(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0AF400(void)
{
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    float zoom;
    float scale;

    if (D_0027EBC8 == 0)
        return;
    if (D_0015E268 == 0 && D_0015E26C == 0)
        return;
    func_07A378(D_0027EBD0, 0, 0, 0.03333333507180214f);
    func_07CFF0();
    func_07B440(D_0027EBC8->model->animator);
    func_07D040();
    func_08F238(0);
    func_08F0F8(1, 1);
    func_08F100(0, 1);
    func_08F108(0, 0);
    func_08EF88(9);
    func_08EF88(4);
    func_08EF88(0);
    func_08F220(6, 0, 0xFF);
    func_08F240(0, 2, 3, 0, 0);
    if (D_0015E298) {
        func_090600(1, 0, 1);
        func_090720(1, 1);
        func_090A78(1);
        func_090C28(1);
        func_0939D0(240, 0, 240, 272, 0xFF0000, 0);
        func_090720(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    model = D_0027EB88;
    scratch.build.pivot = D_00175240;
    scratch.build.place = D_00175240;
    D_0015E2A0 += D_0015E29C;
    model = D_00175240;
    scratch.build.pivot.position.x = D_0015E2A4;
    scratch.build.pivot.position.y = D_0015E138[D_0015E1DC].items[D_0015E1D8].pivot;
    scratch.build.pivot.position.z = D_0015E2A8;
    scratch.build.place.position.x = D_0015E138[D_0015E1DC].items[D_0015E1D8].x;
    scratch.build.place.position.y = D_0015E138[D_0015E1DC].items[D_0015E1D8].y;
    scratch.build.place.position.z = D_0015E2AC;
    if (D_0015E138[D_0015E1DC].items[D_0015E1D8].turned) {
        func_0FD030(&scratch.build.rotation, D_0015E2A0);
        func_0FD0C0(&scratch.build.quarter, 1.5707963705062866f);
        func_0FD6F8(&model, &model, &scratch.build.pivot);
        func_0FD6F8(&model, &model, &scratch.build.quarter);
        func_0FD6F8(&model, &model, &scratch.build.rotation);
    } else {
        func_0FD030(&scratch.build.rotation, D_0015E2A0);
        func_0FD6F8(&model, &model, &scratch.build.pivot);
        func_0FD6F8(&model, &model, &scratch.build.rotation);
    }
    func_0FD6F8(&model, &model, &scratch.build.place);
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
    if (D_0015E2B0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_0015E2B1)
            Gum_Ortho(D_0015E280.left, D_0015E280.right, D_0015E280.bottom, D_0015E280.top, D_0015E280.near, D_0015E280.far);
        Gum_StoreMatrix(&D_0027EB48);
    }
    if (D_0015E2B2 && !D_0015E2B0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_0015E270, D_0015E274, D_0015E278, D_0015E27C);
    }
    func_07D970();
    bounds = D_0027EBC8->model->bounds;
    zoom = 1.0f;
    if (D_0015E138[D_0015E1DC].items[D_0015E1D8].scale != 0.0f)
        zoom = D_0015E138[D_0015E1DC].items[D_0015E1D8].scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_0015332C->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_08F118(bounds->center, -bounds->height);
    scale = 1.0f / sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_079768(D_0027EBC8->model, D_001913E0, 0.0f, 0, 0, 1, 0, 0.0f, scale, 0, 0);
    func_0939D0(0, 0, 1, 1, 0xFF0000, 0);
    if (D_0015E2B0 || D_0015E2B2)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
