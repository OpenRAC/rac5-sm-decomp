/* RAC5 role
 * Symbol: func_0BB850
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
 * Evidence: D_001EDCB8 holds layouts of 20 bytes, four per page, chosen by
 *   D_001EDD5C and D_001EDD58. func_11A4E8 and func_11A578 make rotation
 *   matrices, func_11B638 multiplies matrices and func_0811C8 draws a model
 *   with a light; the Gum calls are named imports. func_081DD8 steps the
 *   animation of D_00315D90 by one thirtieth of a second. Which menu page this
 *   is, is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0BB850; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0BB850 */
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

extern Preview *D_00315D88;
extern char D_00315D90[];
extern Matrix D_00315D48;
extern Matrix D_00315D08;
extern Matrix D_00206C40;
extern Display *D_001E2EAC;
extern void *D_00228560;
extern int D_001EDDE8;
extern int D_001EDDEC;
extern int D_001EDD58;
extern int D_001EDD5C;
extern Page D_001EDCB8[];
extern OrthoRange D_001EDE00;
extern float D_001EDDF0;
extern float D_001EDDF4;
extern float D_001EDDF8;
extern float D_001EDDFC;
extern unsigned char D_001EDE18;
extern float D_001EDE1C;
extern float D_001EDE20;
extern float D_001EDE24;
extern float D_001EDE28;
extern float D_001EDE2C;
extern unsigned char D_001EDE30;
extern unsigned char D_001EDE31;
extern unsigned char D_001EDE32;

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
extern void func_081DD8(void *animator, int a, int b, float dt);
extern void func_084A50(void);
extern void func_082EA0(void *animator);
extern void func_084AA0(void);
extern void func_09B390(int a);
extern void func_09B250(int a, int b);
extern void func_09B258(int a, int b);
extern void func_09B260(int a, int b);
extern void func_09B0E0(int a);
extern void func_09B378(int a, int b, int c);
extern void func_09B398(int a, int b, int c, int d, int e);
extern void func_09C7C0(int a, int b, int c);
extern void func_09C8E0(int a, int b);
extern void func_09CC38(int a);
extern void func_09CDE8(int a);
extern void func_09FB90(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_11A4E8(Matrix *matrix, float angle);
extern void func_11A578(Matrix *matrix, float angle);
extern void func_11B638(Matrix *out, Matrix *a, Matrix *b);
extern void func_0855B0(void);
extern void func_09B270(float a, float b);
extern void func_0811C8(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0BB850(void)
{
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    float zoom;
    float scale;

    if (D_00315D88 == 0)
        return;
    if (D_001EDDE8 == 0 && D_001EDDEC == 0)
        return;
    func_081DD8(D_00315D90, 0, 0, 0.03333333507180214f);
    func_084A50();
    func_082EA0(D_00315D88->model->animator);
    func_084AA0();
    func_09B390(0);
    func_09B250(1, 1);
    func_09B258(0, 1);
    func_09B260(0, 0);
    func_09B0E0(9);
    func_09B0E0(4);
    func_09B0E0(0);
    func_09B378(6, 0, 0xFF);
    func_09B398(0, 2, 3, 0, 0);
    if (D_001EDE18) {
        func_09C7C0(1, 0, 1);
        func_09C8E0(1, 1);
        func_09CC38(1);
        func_09CDE8(1);
        func_09FB90(240, 0, 240, 272, 0xFF0000, 0);
        func_09C8E0(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    model = D_00315D48;
    scratch.build.pivot = D_00206C40;
    scratch.build.place = D_00206C40;
    D_001EDE20 += D_001EDE1C;
    model = D_00206C40;
    scratch.build.pivot.position.x = D_001EDE24;
    scratch.build.pivot.position.y = D_001EDCB8[D_001EDD5C].items[D_001EDD58].pivot;
    scratch.build.pivot.position.z = D_001EDE28;
    scratch.build.place.position.x = D_001EDCB8[D_001EDD5C].items[D_001EDD58].x;
    scratch.build.place.position.y = D_001EDCB8[D_001EDD5C].items[D_001EDD58].y;
    scratch.build.place.position.z = D_001EDE2C;
    if (D_001EDCB8[D_001EDD5C].items[D_001EDD58].turned) {
        func_11A4E8(&scratch.build.rotation, D_001EDE20);
        func_11A578(&scratch.build.quarter, 1.5707963705062866f);
        func_11B638(&model, &model, &scratch.build.pivot);
        func_11B638(&model, &model, &scratch.build.quarter);
        func_11B638(&model, &model, &scratch.build.rotation);
    } else {
        func_11A4E8(&scratch.build.rotation, D_001EDE20);
        func_11B638(&model, &model, &scratch.build.pivot);
        func_11B638(&model, &model, &scratch.build.rotation);
    }
    func_11B638(&model, &model, &scratch.build.place);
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
    if (D_001EDE30) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001EDE31)
            Gum_Ortho(D_001EDE00.left, D_001EDE00.right, D_001EDE00.bottom, D_001EDE00.top, D_001EDE00.near, D_001EDE00.far);
        Gum_StoreMatrix(&D_00315D08);
    }
    if (D_001EDE32 && !D_001EDE30) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001EDDF0, D_001EDDF4, D_001EDDF8, D_001EDDFC);
    }
    func_0855B0();
    bounds = D_00315D88->model->bounds;
    zoom = 1.0f;
    if (D_001EDCB8[D_001EDD5C].items[D_001EDD58].scale != 0.0f)
        zoom = D_001EDCB8[D_001EDD5C].items[D_001EDD58].scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_001E2EAC->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_09B270(bounds->center, -bounds->height);
    scale = 1.0f / sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_0811C8(D_00315D88->model, D_00228560, 0.0f, 0, 0, 1, 0, 0.0f, scale, 0, 0);
    func_09FB90(0, 0, 1, 1, 0xFF0000, 0);
    if (D_001EDE30 || D_001EDE32)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
