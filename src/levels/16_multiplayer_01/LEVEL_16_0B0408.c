/* RAC5 role
 * Symbol: func_0B0408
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
 * Evidence: D_001ACE30 holds layouts of 20 bytes, four per page, chosen by
 *   D_001ACED4 and D_001ACED0. func_1036B0 and func_103740 make rotation
 *   matrices, func_103D78 multiplies matrices and func_079928 draws a model
 *   with a light; the Gum calls are named imports. func_07A538 steps the
 *   animation of D_00276F50 by one thirtieth of a second. Which menu page this
 *   is, is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0B0408; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0B0408 */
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

extern Preview *D_00276F48;
extern char D_00276F50[];
extern Matrix D_00276F08;
extern Matrix D_00276EC8;
extern Matrix D_001CCC80;
extern Display *D_001A1AB4;
extern void *D_001F1C60;
extern int D_001ACF60;
extern int D_001ACF64;
extern int D_001ACED0;
extern int D_001ACED4;
extern Page D_001ACE30[];
extern OrthoRange D_001ACF78;
extern float D_001ACF68;
extern float D_001ACF6C;
extern float D_001ACF70;
extern float D_001ACF74;
extern unsigned char D_001ACF90;
extern float D_001ACF94;
extern float D_001ACF98;
extern float D_001ACF9C;
extern float D_001ACFA0;
extern float D_001ACFA4;
extern unsigned char D_001ACFA8;
extern unsigned char D_001ACFA9;
extern unsigned char D_001ACFAA;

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
extern void func_07A538(void *animator, int a, int b, float dt);
extern void func_07D1B8(void);
extern void func_07B608(void *animator);
extern void func_07D208(void);
extern void func_08FE88(int a);
extern void func_08FD48(int a, int b);
extern void func_08FD50(int a, int b);
extern void func_08FD58(int a, int b);
extern void func_08FBC8(int a);
extern void func_08FE70(int a, int b, int c);
extern void func_08FE90(int a, int b, int c, int d, int e);
extern void func_091250(int a, int b, int c);
extern void func_091370(int a, int b);
extern void func_0916C8(int a);
extern void func_091878(int a);
extern void func_094530(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_1036B0(Matrix *matrix, float angle);
extern void func_103740(Matrix *matrix, float angle);
extern void func_103D78(Matrix *out, Matrix *a, Matrix *b);
extern void func_07DB70(void);
extern void func_08FD68(float a, float b);
extern void func_079928(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0B0408(void)
{
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    float zoom;
    float scale;

    if (D_00276F48 == 0)
        return;
    if (D_001ACF60 == 0 && D_001ACF64 == 0)
        return;
    func_07A538(D_00276F50, 0, 0, 0.03333333507180214f);
    func_07D1B8();
    func_07B608(D_00276F48->model->animator);
    func_07D208();
    func_08FE88(0);
    func_08FD48(1, 1);
    func_08FD50(0, 1);
    func_08FD58(0, 0);
    func_08FBC8(9);
    func_08FBC8(4);
    func_08FBC8(0);
    func_08FE70(6, 0, 0xFF);
    func_08FE90(0, 2, 3, 0, 0);
    if (D_001ACF90) {
        func_091250(1, 0, 1);
        func_091370(1, 1);
        func_0916C8(1);
        func_091878(1);
        func_094530(240, 0, 240, 272, 0xFF0000, 0);
        func_091370(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    model = D_00276F08;
    scratch.build.pivot = D_001CCC80;
    scratch.build.place = D_001CCC80;
    D_001ACF98 += D_001ACF94;
    model = D_001CCC80;
    scratch.build.pivot.position.x = D_001ACF9C;
    scratch.build.pivot.position.y = D_001ACE30[D_001ACED4].items[D_001ACED0].pivot;
    scratch.build.pivot.position.z = D_001ACFA0;
    scratch.build.place.position.x = D_001ACE30[D_001ACED4].items[D_001ACED0].x;
    scratch.build.place.position.y = D_001ACE30[D_001ACED4].items[D_001ACED0].y;
    scratch.build.place.position.z = D_001ACFA4;
    if (D_001ACE30[D_001ACED4].items[D_001ACED0].turned) {
        func_1036B0(&scratch.build.rotation, D_001ACF98);
        func_103740(&scratch.build.quarter, 1.5707963705062866f);
        func_103D78(&model, &model, &scratch.build.pivot);
        func_103D78(&model, &model, &scratch.build.quarter);
        func_103D78(&model, &model, &scratch.build.rotation);
    } else {
        func_1036B0(&scratch.build.rotation, D_001ACF98);
        func_103D78(&model, &model, &scratch.build.pivot);
        func_103D78(&model, &model, &scratch.build.rotation);
    }
    func_103D78(&model, &model, &scratch.build.place);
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
    if (D_001ACFA8) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001ACFA9)
            Gum_Ortho(D_001ACF78.left, D_001ACF78.right, D_001ACF78.bottom, D_001ACF78.top, D_001ACF78.near, D_001ACF78.far);
        Gum_StoreMatrix(&D_00276EC8);
    }
    if (D_001ACFAA && !D_001ACFA8) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001ACF68, D_001ACF6C, D_001ACF70, D_001ACF74);
    }
    func_07DB70();
    bounds = D_00276F48->model->bounds;
    zoom = 1.0f;
    if (D_001ACE30[D_001ACED4].items[D_001ACED0].scale != 0.0f)
        zoom = D_001ACE30[D_001ACED4].items[D_001ACED0].scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_001A1AB4->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_08FD68(bounds->center, -bounds->height);
    scale = 1.0f / sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_079928(D_00276F48->model, D_001F1C60, 0.0f, 0, 0, 1, 0, 0.0f, scale, 0, 0);
    func_094530(0, 0, 1, 1, 0xFF0000, 0);
    if (D_001ACFA8 || D_001ACFAA)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
