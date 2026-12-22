/* RAC5 role
 * Symbol: func_0B7CF0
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
 * Evidence: D_001D21B8 holds layouts of 20 bytes, four per page, chosen by
 *   D_001D225C and D_001D2258. func_114C88 and func_114D18 make rotation
 *   matrices, func_115DD8 multiplies matrices and func_07E210 draws a model
 *   with a light; the Gum calls are named imports. func_07EE20 steps the
 *   animation of D_002FA450 by one thirtieth of a second. Which menu page this
 *   is, is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0B7CF0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0B7CF0 */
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

extern Preview *D_002FA448;
extern char D_002FA450[];
extern Matrix D_002FA408;
extern Matrix D_002FA3C8;
extern Matrix D_001EAF40;
extern Display *D_001C73AC;
extern void *D_0020CC60;
extern int D_001D22E8;
extern int D_001D22EC;
extern int D_001D2258;
extern int D_001D225C;
extern Page D_001D21B8[];
extern OrthoRange D_001D2300;
extern float D_001D22F0;
extern float D_001D22F4;
extern float D_001D22F8;
extern float D_001D22FC;
extern unsigned char D_001D2318;
extern float D_001D231C;
extern float D_001D2320;
extern float D_001D2324;
extern float D_001D2328;
extern float D_001D232C;
extern unsigned char D_001D2330;
extern unsigned char D_001D2331;
extern unsigned char D_001D2332;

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
extern void func_07EE20(void *animator, int a, int b, float dt);
extern void func_081A98(void);
extern void func_07FEE8(void *animator);
extern void func_081AE8(void);
extern void func_097900(int a);
extern void func_0977C0(int a, int b);
extern void func_0977C8(int a, int b);
extern void func_0977D0(int a, int b);
extern void func_097650(int a);
extern void func_0978E8(int a, int b, int c);
extern void func_097908(int a, int b, int c, int d, int e);
extern void func_098D30(int a, int b, int c);
extern void func_098E50(int a, int b);
extern void func_0991A8(int a);
extern void func_099358(int a);
extern void func_09C100(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_114C88(Matrix *matrix, float angle);
extern void func_114D18(Matrix *matrix, float angle);
extern void func_115DD8(Matrix *out, Matrix *a, Matrix *b);
extern void func_0825C0(void);
extern void func_0977E0(float a, float b);
extern void func_07E210(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0B7CF0(void)
{
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    float zoom;
    float scale;

    if (D_002FA448 == 0)
        return;
    if (D_001D22E8 == 0 && D_001D22EC == 0)
        return;
    func_07EE20(D_002FA450, 0, 0, 0.03333333507180214f);
    func_081A98();
    func_07FEE8(D_002FA448->model->animator);
    func_081AE8();
    func_097900(0);
    func_0977C0(1, 1);
    func_0977C8(0, 1);
    func_0977D0(0, 0);
    func_097650(9);
    func_097650(4);
    func_097650(0);
    func_0978E8(6, 0, 0xFF);
    func_097908(0, 2, 3, 0, 0);
    if (D_001D2318) {
        func_098D30(1, 0, 1);
        func_098E50(1, 1);
        func_0991A8(1);
        func_099358(1);
        func_09C100(240, 0, 240, 272, 0xFF0000, 0);
        func_098E50(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    model = D_002FA408;
    scratch.build.pivot = D_001EAF40;
    scratch.build.place = D_001EAF40;
    D_001D2320 += D_001D231C;
    model = D_001EAF40;
    scratch.build.pivot.position.x = D_001D2324;
    scratch.build.pivot.position.y = D_001D21B8[D_001D225C].items[D_001D2258].pivot;
    scratch.build.pivot.position.z = D_001D2328;
    scratch.build.place.position.x = D_001D21B8[D_001D225C].items[D_001D2258].x;
    scratch.build.place.position.y = D_001D21B8[D_001D225C].items[D_001D2258].y;
    scratch.build.place.position.z = D_001D232C;
    if (D_001D21B8[D_001D225C].items[D_001D2258].turned) {
        func_114C88(&scratch.build.rotation, D_001D2320);
        func_114D18(&scratch.build.quarter, 1.5707963705062866f);
        func_115DD8(&model, &model, &scratch.build.pivot);
        func_115DD8(&model, &model, &scratch.build.quarter);
        func_115DD8(&model, &model, &scratch.build.rotation);
    } else {
        func_114C88(&scratch.build.rotation, D_001D2320);
        func_115DD8(&model, &model, &scratch.build.pivot);
        func_115DD8(&model, &model, &scratch.build.rotation);
    }
    func_115DD8(&model, &model, &scratch.build.place);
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
    if (D_001D2330) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001D2331)
            Gum_Ortho(D_001D2300.left, D_001D2300.right, D_001D2300.bottom, D_001D2300.top, D_001D2300.near, D_001D2300.far);
        Gum_StoreMatrix(&D_002FA3C8);
    }
    if (D_001D2332 && !D_001D2330) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001D22F0, D_001D22F4, D_001D22F8, D_001D22FC);
    }
    func_0825C0();
    bounds = D_002FA448->model->bounds;
    zoom = 1.0f;
    if (D_001D21B8[D_001D225C].items[D_001D2258].scale != 0.0f)
        zoom = D_001D21B8[D_001D225C].items[D_001D2258].scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_001C73AC->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_0977E0(bounds->center, -bounds->height);
    scale = 1.0f / sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_07E210(D_002FA448->model, D_0020CC60, 0.0f, 0, 0, 1, 0, 0.0f, scale, 0, 0);
    func_09C100(0, 0, 1, 1, 0xFF0000, 0);
    if (D_001D2330 || D_001D2332)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
