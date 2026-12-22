/* RAC5 role
 * Symbol: func_0BA818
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
 * Evidence: D_001CFA38 holds layouts of 20 bytes, four per page, chosen by
 *   D_001CFADC and D_001CFAD8. func_119D90 and func_119E20 make rotation
 *   matrices, func_11AEE0 multiplies matrices and func_0815F0 draws a model
 *   with a light; the Gum calls are named imports. func_082200 steps the
 *   animation of D_002F4ED0 by one thirtieth of a second. Which menu page this
 *   is, is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0BA818; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0BA818 */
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

extern Preview *D_002F4EC8;
extern char D_002F4ED0[];
extern Matrix D_002F4E88;
extern Matrix D_002F4E48;
extern Matrix D_001E8B40;
extern Display *D_001C4C2C;
extern void *D_002076E0;
extern int D_001CFB68;
extern int D_001CFB6C;
extern int D_001CFAD8;
extern int D_001CFADC;
extern Page D_001CFA38[];
extern OrthoRange D_001CFB80;
extern float D_001CFB70;
extern float D_001CFB74;
extern float D_001CFB78;
extern float D_001CFB7C;
extern unsigned char D_001CFB98;
extern float D_001CFB9C;
extern float D_001CFBA0;
extern float D_001CFBA4;
extern float D_001CFBA8;
extern float D_001CFBAC;
extern unsigned char D_001CFBB0;
extern unsigned char D_001CFBB1;
extern unsigned char D_001CFBB2;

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
extern void func_082200(void *animator, int a, int b, float dt);
extern void func_084E78(void);
extern void func_0832C8(void *animator);
extern void func_084EC8(void);
extern void func_09A438(int a);
extern void func_09A2F8(int a, int b);
extern void func_09A300(int a, int b);
extern void func_09A308(int a, int b);
extern void func_09A188(int a);
extern void func_09A420(int a, int b, int c);
extern void func_09A440(int a, int b, int c, int d, int e);
extern void func_09B868(int a, int b, int c);
extern void func_09B988(int a, int b);
extern void func_09BCE0(int a);
extern void func_09BE90(int a);
extern void func_09EC38(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_119D90(Matrix *matrix, float angle);
extern void func_119E20(Matrix *matrix, float angle);
extern void func_11AEE0(Matrix *out, Matrix *a, Matrix *b);
extern void func_0859A0(void);
extern void func_09A318(float a, float b);
extern void func_0815F0(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0BA818(void)
{
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    float zoom;
    float scale;

    if (D_002F4EC8 == 0)
        return;
    if (D_001CFB68 == 0 && D_001CFB6C == 0)
        return;
    func_082200(D_002F4ED0, 0, 0, 0.03333333507180214f);
    func_084E78();
    func_0832C8(D_002F4EC8->model->animator);
    func_084EC8();
    func_09A438(0);
    func_09A2F8(1, 1);
    func_09A300(0, 1);
    func_09A308(0, 0);
    func_09A188(9);
    func_09A188(4);
    func_09A188(0);
    func_09A420(6, 0, 0xFF);
    func_09A440(0, 2, 3, 0, 0);
    if (D_001CFB98) {
        func_09B868(1, 0, 1);
        func_09B988(1, 1);
        func_09BCE0(1);
        func_09BE90(1);
        func_09EC38(240, 0, 240, 272, 0xFF0000, 0);
        func_09B988(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    model = D_002F4E88;
    scratch.build.pivot = D_001E8B40;
    scratch.build.place = D_001E8B40;
    D_001CFBA0 += D_001CFB9C;
    model = D_001E8B40;
    scratch.build.pivot.position.x = D_001CFBA4;
    scratch.build.pivot.position.y = D_001CFA38[D_001CFADC].items[D_001CFAD8].pivot;
    scratch.build.pivot.position.z = D_001CFBA8;
    scratch.build.place.position.x = D_001CFA38[D_001CFADC].items[D_001CFAD8].x;
    scratch.build.place.position.y = D_001CFA38[D_001CFADC].items[D_001CFAD8].y;
    scratch.build.place.position.z = D_001CFBAC;
    if (D_001CFA38[D_001CFADC].items[D_001CFAD8].turned) {
        func_119D90(&scratch.build.rotation, D_001CFBA0);
        func_119E20(&scratch.build.quarter, 1.5707963705062866f);
        func_11AEE0(&model, &model, &scratch.build.pivot);
        func_11AEE0(&model, &model, &scratch.build.quarter);
        func_11AEE0(&model, &model, &scratch.build.rotation);
    } else {
        func_119D90(&scratch.build.rotation, D_001CFBA0);
        func_11AEE0(&model, &model, &scratch.build.pivot);
        func_11AEE0(&model, &model, &scratch.build.rotation);
    }
    func_11AEE0(&model, &model, &scratch.build.place);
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
    if (D_001CFBB0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001CFBB1)
            Gum_Ortho(D_001CFB80.left, D_001CFB80.right, D_001CFB80.bottom, D_001CFB80.top, D_001CFB80.near, D_001CFB80.far);
        Gum_StoreMatrix(&D_002F4E48);
    }
    if (D_001CFBB2 && !D_001CFBB0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001CFB70, D_001CFB74, D_001CFB78, D_001CFB7C);
    }
    func_0859A0();
    bounds = D_002F4EC8->model->bounds;
    zoom = 1.0f;
    if (D_001CFA38[D_001CFADC].items[D_001CFAD8].scale != 0.0f)
        zoom = D_001CFA38[D_001CFADC].items[D_001CFAD8].scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_001C4C2C->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_09A318(bounds->center, -bounds->height);
    scale = 1.0f / sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_0815F0(D_002F4EC8->model, D_002076E0, 0.0f, 0, 0, 1, 0, 0.0f, scale, 0, 0);
    func_09EC38(0, 0, 1, 1, 0xFF0000, 0);
    if (D_001CFBB0 || D_001CFBB2)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
