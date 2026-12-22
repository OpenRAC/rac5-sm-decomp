/* RAC5 role
 * Symbol: func_0C22A0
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
 * Evidence: D_00207DB8 holds layouts of 20 bytes, four per page, chosen by
 *   D_00207E5C and D_00207E58. func_1220E8 and func_122178 make rotation
 *   matrices, func_123238 multiplies matrices and func_0886B8 draws a model
 *   with a light; the Gum calls are named imports. func_089330 steps the
 *   animation of D_00332410 by one thirtieth of a second. Which menu page this
 *   is, is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0C22A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0C22A0 */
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

extern Preview *D_00332408;
extern char D_00332410[];
extern Matrix D_003323C8;
extern Matrix D_00332388;
extern Matrix D_00220D40;
extern Display *D_001FCFAC;
extern void *D_00244BE0;
extern int D_00207EE8;
extern int D_00207EEC;
extern int D_00207E58;
extern int D_00207E5C;
extern Page D_00207DB8[];
extern OrthoRange D_00207F00;
extern float D_00207EF0;
extern float D_00207EF4;
extern float D_00207EF8;
extern float D_00207EFC;
extern unsigned char D_00207F18;
extern float D_00207F1C;
extern float D_00207F20;
extern float D_00207F24;
extern float D_00207F28;
extern float D_00207F2C;
extern unsigned char D_00207F30;
extern unsigned char D_00207F31;
extern unsigned char D_00207F32;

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
extern void func_089330(void *animator, int a, int b, float dt);
extern void func_08BFA8(void);
extern void func_08A3F8(void *animator);
extern void func_08BFF8(void);
extern void func_0A1CD8(int a);
extern void func_0A1B98(int a, int b);
extern void func_0A1BA0(int a, int b);
extern void func_0A1BA8(int a, int b);
extern void func_0A1A28(int a);
extern void func_0A1CC0(int a, int b, int c);
extern void func_0A1CE0(int a, int b, int c, int d, int e);
extern void func_0A3108(int a, int b, int c);
extern void func_0A3228(int a, int b);
extern void func_0A3580(int a);
extern void func_0A3730(int a);
extern void func_0A64D8(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_1220E8(Matrix *matrix, float angle);
extern void func_122178(Matrix *matrix, float angle);
extern void func_123238(Matrix *out, Matrix *a, Matrix *b);
extern void func_08CCD0(void);
extern void func_0A1BB8(float a, float b);
extern void func_0886B8(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0C22A0(void)
{
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    float zoom;
    float scale;

    if (D_00332408 == 0)
        return;
    if (D_00207EE8 == 0 && D_00207EEC == 0)
        return;
    func_089330(D_00332410, 0, 0, 0.03333333507180214f);
    func_08BFA8();
    func_08A3F8(D_00332408->model->animator);
    func_08BFF8();
    func_0A1CD8(0);
    func_0A1B98(1, 1);
    func_0A1BA0(0, 1);
    func_0A1BA8(0, 0);
    func_0A1A28(9);
    func_0A1A28(4);
    func_0A1A28(0);
    func_0A1CC0(6, 0, 0xFF);
    func_0A1CE0(0, 2, 3, 0, 0);
    if (D_00207F18) {
        func_0A3108(1, 0, 1);
        func_0A3228(1, 1);
        func_0A3580(1);
        func_0A3730(1);
        func_0A64D8(240, 0, 240, 272, 0xFF0000, 0);
        func_0A3228(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    model = D_003323C8;
    scratch.build.pivot = D_00220D40;
    scratch.build.place = D_00220D40;
    D_00207F20 += D_00207F1C;
    model = D_00220D40;
    scratch.build.pivot.position.x = D_00207F24;
    scratch.build.pivot.position.y = D_00207DB8[D_00207E5C].items[D_00207E58].pivot;
    scratch.build.pivot.position.z = D_00207F28;
    scratch.build.place.position.x = D_00207DB8[D_00207E5C].items[D_00207E58].x;
    scratch.build.place.position.y = D_00207DB8[D_00207E5C].items[D_00207E58].y;
    scratch.build.place.position.z = D_00207F2C;
    if (D_00207DB8[D_00207E5C].items[D_00207E58].turned) {
        func_1220E8(&scratch.build.rotation, D_00207F20);
        func_122178(&scratch.build.quarter, 1.5707963705062866f);
        func_123238(&model, &model, &scratch.build.pivot);
        func_123238(&model, &model, &scratch.build.quarter);
        func_123238(&model, &model, &scratch.build.rotation);
    } else {
        func_1220E8(&scratch.build.rotation, D_00207F20);
        func_123238(&model, &model, &scratch.build.pivot);
        func_123238(&model, &model, &scratch.build.rotation);
    }
    func_123238(&model, &model, &scratch.build.place);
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
    if (D_00207F30) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_00207F31)
            Gum_Ortho(D_00207F00.left, D_00207F00.right, D_00207F00.bottom, D_00207F00.top, D_00207F00.near, D_00207F00.far);
        Gum_StoreMatrix(&D_00332388);
    }
    if (D_00207F32 && !D_00207F30) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_00207EF0, D_00207EF4, D_00207EF8, D_00207EFC);
    }
    func_08CCD0();
    bounds = D_00332408->model->bounds;
    zoom = 1.0f;
    if (D_00207DB8[D_00207E5C].items[D_00207E58].scale != 0.0f)
        zoom = D_00207DB8[D_00207E5C].items[D_00207E58].scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_001FCFAC->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_0A1BB8(bounds->center, -bounds->height);
    scale = 1.0f / sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_0886B8(D_00332408->model, D_00244BE0, 0.0f, 0, 0, 1, 0, 0.0f, scale, 0, 0);
    func_0A64D8(0, 0, 1, 1, 0xFF0000, 0);
    if (D_00207F30 || D_00207F32)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
