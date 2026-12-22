/* RAC5 role
 * Symbol: func_0C0D38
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
 * Evidence: D_00217438 holds layouts of 20 bytes, four per page, chosen by
 *   D_002174DC and D_002174D8. func_1221C0 and func_122250 make rotation
 *   matrices, func_123310 multiplies matrices and func_0881A8 draws a model
 *   with a light; the Gum calls are named imports. func_088DB8 steps the
 *   animation of D_00343E90 by one thirtieth of a second. Which menu page this
 *   is, is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0C0D38; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0C0D38 */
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

extern Preview *D_00343E88;
extern char D_00343E90[];
extern Matrix D_00343E48;
extern Matrix D_00343E08;
extern Matrix D_00230CC0;
extern Display *D_0020C62C;
extern void *D_00256660;
extern int D_00217568;
extern int D_0021756C;
extern int D_002174D8;
extern int D_002174DC;
extern Page D_00217438[];
extern OrthoRange D_00217580;
extern float D_00217570;
extern float D_00217574;
extern float D_00217578;
extern float D_0021757C;
extern unsigned char D_00217598;
extern float D_0021759C;
extern float D_002175A0;
extern float D_002175A4;
extern float D_002175A8;
extern float D_002175AC;
extern unsigned char D_002175B0;
extern unsigned char D_002175B1;
extern unsigned char D_002175B2;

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
extern void func_088DB8(void *animator, int a, int b, float dt);
extern void func_08BA30(void);
extern void func_089E80(void *animator);
extern void func_08BA80(void);
extern void func_0A0940(int a);
extern void func_0A0800(int a, int b);
extern void func_0A0808(int a, int b);
extern void func_0A0810(int a, int b);
extern void func_0A0690(int a);
extern void func_0A0928(int a, int b, int c);
extern void func_0A0948(int a, int b, int c, int d, int e);
extern void func_0A1D70(int a, int b, int c);
extern void func_0A1E90(int a, int b);
extern void func_0A21E8(int a);
extern void func_0A2398(int a);
extern void func_0A5140(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_1221C0(Matrix *matrix, float angle);
extern void func_122250(Matrix *matrix, float angle);
extern void func_123310(Matrix *out, Matrix *a, Matrix *b);
extern void func_08C590(void);
extern void func_0A0820(float a, float b);
extern void func_0881A8(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0C0D38(void)
{
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    float zoom;
    float scale;

    if (D_00343E88 == 0)
        return;
    if (D_00217568 == 0 && D_0021756C == 0)
        return;
    func_088DB8(D_00343E90, 0, 0, 0.03333333507180214f);
    func_08BA30();
    func_089E80(D_00343E88->model->animator);
    func_08BA80();
    func_0A0940(0);
    func_0A0800(1, 1);
    func_0A0808(0, 1);
    func_0A0810(0, 0);
    func_0A0690(9);
    func_0A0690(4);
    func_0A0690(0);
    func_0A0928(6, 0, 0xFF);
    func_0A0948(0, 2, 3, 0, 0);
    if (D_00217598) {
        func_0A1D70(1, 0, 1);
        func_0A1E90(1, 1);
        func_0A21E8(1);
        func_0A2398(1);
        func_0A5140(240, 0, 240, 272, 0xFF0000, 0);
        func_0A1E90(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    model = D_00343E48;
    scratch.build.pivot = D_00230CC0;
    scratch.build.place = D_00230CC0;
    D_002175A0 += D_0021759C;
    model = D_00230CC0;
    scratch.build.pivot.position.x = D_002175A4;
    scratch.build.pivot.position.y = D_00217438[D_002174DC].items[D_002174D8].pivot;
    scratch.build.pivot.position.z = D_002175A8;
    scratch.build.place.position.x = D_00217438[D_002174DC].items[D_002174D8].x;
    scratch.build.place.position.y = D_00217438[D_002174DC].items[D_002174D8].y;
    scratch.build.place.position.z = D_002175AC;
    if (D_00217438[D_002174DC].items[D_002174D8].turned) {
        func_1221C0(&scratch.build.rotation, D_002175A0);
        func_122250(&scratch.build.quarter, 1.5707963705062866f);
        func_123310(&model, &model, &scratch.build.pivot);
        func_123310(&model, &model, &scratch.build.quarter);
        func_123310(&model, &model, &scratch.build.rotation);
    } else {
        func_1221C0(&scratch.build.rotation, D_002175A0);
        func_123310(&model, &model, &scratch.build.pivot);
        func_123310(&model, &model, &scratch.build.rotation);
    }
    func_123310(&model, &model, &scratch.build.place);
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
    if (D_002175B0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_002175B1)
            Gum_Ortho(D_00217580.left, D_00217580.right, D_00217580.bottom, D_00217580.top, D_00217580.near, D_00217580.far);
        Gum_StoreMatrix(&D_00343E08);
    }
    if (D_002175B2 && !D_002175B0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_00217570, D_00217574, D_00217578, D_0021757C);
    }
    func_08C590();
    bounds = D_00343E88->model->bounds;
    zoom = 1.0f;
    if (D_00217438[D_002174DC].items[D_002174D8].scale != 0.0f)
        zoom = D_00217438[D_002174DC].items[D_002174D8].scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_0020C62C->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_0A0820(bounds->center, -bounds->height);
    scale = 1.0f / sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_0881A8(D_00343E88->model, D_00256660, 0.0f, 0, 0, 1, 0, 0.0f, scale, 0, 0);
    func_0A5140(0, 0, 1, 1, 0xFF0000, 0);
    if (D_002175B0 || D_002175B2)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
