/* RAC5 role
 * Symbol: func_0C7860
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
 * Evidence: D_00213D78 holds layouts of 20 bytes, four per page, chosen by
 *   D_00213E1C and D_00213E18. func_12A118 and func_12A1A8 make rotation
 *   matrices, func_12B268 multiplies matrices and func_08EC80 draws a model
 *   with a light; the Gum calls are named imports. func_08F890 steps the
 *   animation of D_00340510 by one thirtieth of a second. Which menu page this
 *   is, is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0C7860; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0C7860 */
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

extern Preview *D_00340508;
extern char D_00340510[];
extern Matrix D_003404C8;
extern Matrix D_00340488;
extern Matrix D_0022CD40;
extern Display *D_00208C2C;
extern void *D_00252CE0;
extern int D_00213EA8;
extern int D_00213EAC;
extern int D_00213E18;
extern int D_00213E1C;
extern Page D_00213D78[];
extern OrthoRange D_00213EC0;
extern float D_00213EB0;
extern float D_00213EB4;
extern float D_00213EB8;
extern float D_00213EBC;
extern unsigned char D_00213ED8;
extern float D_00213EDC;
extern float D_00213EE0;
extern float D_00213EE4;
extern float D_00213EE8;
extern float D_00213EEC;
extern unsigned char D_00213EF0;
extern unsigned char D_00213EF1;
extern unsigned char D_00213EF2;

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
extern void func_08F890(void *animator, int a, int b, float dt);
extern void func_092508(void);
extern void func_090958(void *animator);
extern void func_092558(void);
extern void func_0A74D0(int a);
extern void func_0A7390(int a, int b);
extern void func_0A7398(int a, int b);
extern void func_0A73A0(int a, int b);
extern void func_0A7220(int a);
extern void func_0A74B8(int a, int b, int c);
extern void func_0A74D8(int a, int b, int c, int d, int e);
extern void func_0A8900(int a, int b, int c);
extern void func_0A8A20(int a, int b);
extern void func_0A8D78(int a);
extern void func_0A8F28(int a);
extern void func_0ABCD0(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_12A118(Matrix *matrix, float angle);
extern void func_12A1A8(Matrix *matrix, float angle);
extern void func_12B268(Matrix *out, Matrix *a, Matrix *b);
extern void func_093030(void);
extern void func_0A73B0(float a, float b);
extern void func_08EC80(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0C7860(void)
{
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    float zoom;
    float scale;

    if (D_00340508 == 0)
        return;
    if (D_00213EA8 == 0 && D_00213EAC == 0)
        return;
    func_08F890(D_00340510, 0, 0, 0.03333333507180214f);
    func_092508();
    func_090958(D_00340508->model->animator);
    func_092558();
    func_0A74D0(0);
    func_0A7390(1, 1);
    func_0A7398(0, 1);
    func_0A73A0(0, 0);
    func_0A7220(9);
    func_0A7220(4);
    func_0A7220(0);
    func_0A74B8(6, 0, 0xFF);
    func_0A74D8(0, 2, 3, 0, 0);
    if (D_00213ED8) {
        func_0A8900(1, 0, 1);
        func_0A8A20(1, 1);
        func_0A8D78(1);
        func_0A8F28(1);
        func_0ABCD0(240, 0, 240, 272, 0xFF0000, 0);
        func_0A8A20(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    model = D_003404C8;
    scratch.build.pivot = D_0022CD40;
    scratch.build.place = D_0022CD40;
    D_00213EE0 += D_00213EDC;
    model = D_0022CD40;
    scratch.build.pivot.position.x = D_00213EE4;
    scratch.build.pivot.position.y = D_00213D78[D_00213E1C].items[D_00213E18].pivot;
    scratch.build.pivot.position.z = D_00213EE8;
    scratch.build.place.position.x = D_00213D78[D_00213E1C].items[D_00213E18].x;
    scratch.build.place.position.y = D_00213D78[D_00213E1C].items[D_00213E18].y;
    scratch.build.place.position.z = D_00213EEC;
    if (D_00213D78[D_00213E1C].items[D_00213E18].turned) {
        func_12A118(&scratch.build.rotation, D_00213EE0);
        func_12A1A8(&scratch.build.quarter, 1.5707963705062866f);
        func_12B268(&model, &model, &scratch.build.pivot);
        func_12B268(&model, &model, &scratch.build.quarter);
        func_12B268(&model, &model, &scratch.build.rotation);
    } else {
        func_12A118(&scratch.build.rotation, D_00213EE0);
        func_12B268(&model, &model, &scratch.build.pivot);
        func_12B268(&model, &model, &scratch.build.rotation);
    }
    func_12B268(&model, &model, &scratch.build.place);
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
    if (D_00213EF0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_00213EF1)
            Gum_Ortho(D_00213EC0.left, D_00213EC0.right, D_00213EC0.bottom, D_00213EC0.top, D_00213EC0.near, D_00213EC0.far);
        Gum_StoreMatrix(&D_00340488);
    }
    if (D_00213EF2 && !D_00213EF0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_00213EB0, D_00213EB4, D_00213EB8, D_00213EBC);
    }
    func_093030();
    bounds = D_00340508->model->bounds;
    zoom = 1.0f;
    if (D_00213D78[D_00213E1C].items[D_00213E18].scale != 0.0f)
        zoom = D_00213D78[D_00213E1C].items[D_00213E18].scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_00208C2C->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_0A73B0(bounds->center, -bounds->height);
    scale = 1.0f / sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_08EC80(D_00340508->model, D_00252CE0, 0.0f, 0, 0, 1, 0, 0.0f, scale, 0, 0);
    func_0ABCD0(0, 0, 1, 1, 0xFF0000, 0);
    if (D_00213EF0 || D_00213EF2)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
