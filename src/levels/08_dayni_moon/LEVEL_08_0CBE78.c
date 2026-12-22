/* RAC5 role
 * Symbol: func_0CBE78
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
 * Evidence: D_00247C78 holds layouts of 20 bytes, four per page, chosen by
 *   D_00247D1C and D_00247D18. func_135110 and func_1351A0 make rotation
 *   matrices, func_1363B8 multiplies matrices and func_0904B8 draws a model
 *   with a light; the Gum calls are named imports. func_0910C8 steps the
 *   animation of D_00378290 by one thirtieth of a second. Which menu page this
 *   is, is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0CBE78; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0CBE78 */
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

extern Preview *D_00378288;
extern char D_00378290[];
extern Matrix D_00378248;
extern Matrix D_00378208;
extern Matrix D_00261A40;
extern Display *D_0023CB2C;
extern void *D_0028AA60;
extern int D_00247DA8;
extern int D_00247DAC;
extern int D_00247D18;
extern int D_00247D1C;
extern Page D_00247C78[];
extern OrthoRange D_00247DC0;
extern float D_00247DB0;
extern float D_00247DB4;
extern float D_00247DB8;
extern float D_00247DBC;
extern unsigned char D_00247DD8;
extern float D_00247DDC;
extern float D_00247DE0;
extern float D_00247DE4;
extern float D_00247DE8;
extern float D_00247DEC;
extern unsigned char D_00247DF0;
extern unsigned char D_00247DF1;
extern unsigned char D_00247DF2;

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
extern void func_0910C8(void *animator, int a, int b, float dt);
extern void func_093D40(void);
extern void func_092190(void *animator);
extern void func_093D90(void);
extern void func_0AB4B8(int a);
extern void func_0AB378(int a, int b);
extern void func_0AB380(int a, int b);
extern void func_0AB388(int a, int b);
extern void func_0AB208(int a);
extern void func_0AB4A0(int a, int b, int c);
extern void func_0AB4C0(int a, int b, int c, int d, int e);
extern void func_0AC8E8(int a, int b, int c);
extern void func_0ACA08(int a, int b);
extern void func_0ACD60(int a);
extern void func_0ACF10(int a);
extern void func_0AFCB8(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_135110(Matrix *matrix, float angle);
extern void func_1351A0(Matrix *matrix, float angle);
extern void func_1363B8(Matrix *out, Matrix *a, Matrix *b);
extern void func_094880(void);
extern void func_0AB398(float a, float b);
extern void func_0904B8(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0CBE78(void)
{
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    float zoom;
    float scale;

    if (D_00378288 == 0)
        return;
    if (D_00247DA8 == 0 && D_00247DAC == 0)
        return;
    func_0910C8(D_00378290, 0, 0, 0.03333333507180214f);
    func_093D40();
    func_092190(D_00378288->model->animator);
    func_093D90();
    func_0AB4B8(0);
    func_0AB378(1, 1);
    func_0AB380(0, 1);
    func_0AB388(0, 0);
    func_0AB208(9);
    func_0AB208(4);
    func_0AB208(0);
    func_0AB4A0(6, 0, 0xFF);
    func_0AB4C0(0, 2, 3, 0, 0);
    if (D_00247DD8) {
        func_0AC8E8(1, 0, 1);
        func_0ACA08(1, 1);
        func_0ACD60(1);
        func_0ACF10(1);
        func_0AFCB8(240, 0, 240, 272, 0xFF0000, 0);
        func_0ACA08(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    model = D_00378248;
    scratch.build.pivot = D_00261A40;
    scratch.build.place = D_00261A40;
    D_00247DE0 += D_00247DDC;
    model = D_00261A40;
    scratch.build.pivot.position.x = D_00247DE4;
    scratch.build.pivot.position.y = D_00247C78[D_00247D1C].items[D_00247D18].pivot;
    scratch.build.pivot.position.z = D_00247DE8;
    scratch.build.place.position.x = D_00247C78[D_00247D1C].items[D_00247D18].x;
    scratch.build.place.position.y = D_00247C78[D_00247D1C].items[D_00247D18].y;
    scratch.build.place.position.z = D_00247DEC;
    if (D_00247C78[D_00247D1C].items[D_00247D18].turned) {
        func_135110(&scratch.build.rotation, D_00247DE0);
        func_1351A0(&scratch.build.quarter, 1.5707963705062866f);
        func_1363B8(&model, &model, &scratch.build.pivot);
        func_1363B8(&model, &model, &scratch.build.quarter);
        func_1363B8(&model, &model, &scratch.build.rotation);
    } else {
        func_135110(&scratch.build.rotation, D_00247DE0);
        func_1363B8(&model, &model, &scratch.build.pivot);
        func_1363B8(&model, &model, &scratch.build.rotation);
    }
    func_1363B8(&model, &model, &scratch.build.place);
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
    if (D_00247DF0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_00247DF1)
            Gum_Ortho(D_00247DC0.left, D_00247DC0.right, D_00247DC0.bottom, D_00247DC0.top, D_00247DC0.near, D_00247DC0.far);
        Gum_StoreMatrix(&D_00378208);
    }
    if (D_00247DF2 && !D_00247DF0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_00247DB0, D_00247DB4, D_00247DB8, D_00247DBC);
    }
    func_094880();
    bounds = D_00378288->model->bounds;
    zoom = 1.0f;
    if (D_00247C78[D_00247D1C].items[D_00247D18].scale != 0.0f)
        zoom = D_00247C78[D_00247D1C].items[D_00247D18].scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_0023CB2C->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_0AB398(bounds->center, -bounds->height);
    scale = 1.0f / sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_0904B8(D_00378288->model, D_0028AA60, 0.0f, 0, 0, 1, 0, 0.0f, scale, 0, 0);
    func_0AFCB8(0, 0, 1, 1, 0xFF0000, 0);
    if (D_00247DF0 || D_00247DF2)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
