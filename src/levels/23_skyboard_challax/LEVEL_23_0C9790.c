/* RAC5 role
 * Symbol: func_0C9790
 * Name: DrawPartPreview
 * Kind: descriptive
 * Subsystem: Menu / Preview
 * Confidence: medium
 * Behavior: Draws the turning preview of the selected part in a menu. It
 *   advances the preview animation, optionally clears a separate depth area,
 *   advances the turn angle, builds the model matrix from the placement record
 *   of the selected slot, sets a fixed camera and either an orthographic or a
 *   perspective projection, scales the model for the display format and draws
 *   it, and then restores the matrix stacks. Nothing is drawn when no model is
 *   loaded or the preview is off.
 * Evidence: The matrix stack imports MatrixMode, PushMatrix, LookAt, Ortho,
 *   Perspective and Scale show the camera setup, func_07EE20 advances the
 *   model D_002FE180, D_001D7B10 holds the placement records by D_001D7DA8,
 *   D_001D7DA4 and the variant from func_022F40, and func_07E210 draws the
 *   mesh. The menu itself is not named.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0C9790; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0C9790 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct { float x, y, z; } Vec3;
typedef struct { float m[16]; } Matrix;

typedef struct {
    char pad00[0x08];
    float scale_u;
    float scale_v;
} Texture;

typedef struct {
    char pad00[0x1C];
    Texture *texture;
    int animator;
} Mesh;

typedef struct {
    char pad00[0x04];
    Mesh *mesh;
} Entry;

typedef struct {
    float x;
    float y;
    float size;
    float height;
    u8 upright;
} Placement;

typedef struct { char pad00[0x20]; int wide; } Display;

extern Entry *D_002FE178;
extern int D_001D7E18;
extern int D_001D7E1C;
extern char D_002FE180[];
extern u8 D_001D7E4C;
extern int D_001D7D68[][5];
extern int D_001D7DA4;
extern int D_001D7DA8;
extern Placement D_001D7B10[][5][2];
extern Matrix D_002FE138;
extern Matrix D_001EAF40;
extern Matrix D_002FE0F8;
extern float D_001D7E50;
extern float D_001D7E54;
extern float D_001D7E58;
extern float D_001D7E5C;
extern float D_001D7E48;
extern u8 D_001D7E60;
extern u8 D_001D7E61;
extern u8 D_001D7E62;
extern float D_001D7E30[];
extern float D_001D7E20;
extern float D_001D7E24;
extern float D_001D7E28;
extern float D_001D7E2C;
extern Display *D_001C73AC;
extern int D_0020CC60;

extern void func_07EE20(void *, int, int, float);
extern void func_081A98(void);
extern void func_07FEE8(int);
extern void func_081AE8(void);
extern void func_097900(int);
extern void func_0977C0(int, int);
extern void func_0977C8(int, int);
extern void func_0977D0(int, int);
extern void func_097650(int);
extern void func_097670(int);
extern void func_0978E8(int, int, int);
extern void func_097908(int, int, int, int, int);
extern void func_098D30(int, int, int);
extern void func_098E50(int, int);
extern void func_0991A8(int);
extern void func_099358(int);
extern void func_09C100(int, int, int, int, int, int);
extern int func_022F40(int slot, int bank);
extern void func_114C88(Matrix *, float);
extern void func_114D18(Matrix *, float);
extern void func_115DD8(Matrix *, Matrix *, Matrix *);
extern void func_0825C0(void);
extern void func_0977E0(float, float);
extern void func_0219E0(void *record, int id, int variant, int index);
extern void func_07E210(Mesh *, int, int, int, int, int, float, float, float, int, int);
extern float sqrtf(float);
extern void *memset(void *, int, u32);

extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_PushMatrix(void) __asm__("PushMatrix__Q34scee3Psp3Gumv");
extern void Gum_PopMatrix(void) __asm__("PopMatrix__Q34scee3Psp3Gumv");
extern void Gum_LoadIdentity(void) __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void Gum_LoadMatrix4(const Matrix *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_LoadMatrix(const Matrix *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4");
extern void Gum_StoreMatrix(Matrix *m) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void Gum_LookAt(const Vec3 *eye, const Vec3 *at, const Vec3 *up) __asm__("LookAt__Q34scee3Psp3GumPC14ScePspFVector3N21");
extern void Gum_Ortho(float, float, float, float, float, float) __asm__("Ortho__Q34scee3Psp3Gumffffff");
extern void Gum_Perspective(float, float, float, float) __asm__("Perspective__Q34scee3Psp3Gumffff");
extern void Gum_Scale(const Vec3 *v) __asm__("Scale__Q34scee3Psp3GumPC14ScePspFVector3");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");

/* Matrix and vectors that the steps of the preview build one after the other. */
typedef union {
    Matrix lift;
    struct {
        Vec3 eye;
        int pad0C;
        Vec3 at;
        int pad1C;
        Vec3 up;
    } view;
    Vec3 scale;
} PreviewWork;

void func_0C9790(void)
{
    Matrix matrix;
    PreviewWork work;
    Matrix offset;
    Matrix rotation;
    Matrix quarter;
    u16 skipped;
    int id;
    int variant;
    float length;

    if (D_002FE178 == 0 || (D_001D7E18 == 0 && D_001D7E1C == 0))
        return;

    func_07EE20(D_002FE180, 0, 0, 0.033333335f);
    func_081A98();
    func_07FEE8(D_002FE178->mesh->animator);
    func_081AE8();
    func_097900(0);
    func_0977C0(1, 1);
    func_0977C8(0, 1);
    func_0977D0(0, 0);
    func_097650(9);
    func_097650(4);
    func_097650(0);
    func_0978E8(6, 0, 255);
    func_097908(0, 2, 3, 0, 0);
    if (D_001D7E4C) {
        func_098D30(1, 0, 1);
        func_098E50(1, 1);
        func_0991A8(1);
        func_099358(1);
        func_09C100(240, 0, 240, 272, 0xff0000, 0);
        func_098E50(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    id = D_001D7D68[D_001D7DA8][D_001D7DA4];
    variant = func_022F40(id, -1);
    matrix = D_002FE138;
    work.lift = D_001EAF40;
    offset = D_001EAF40;
    matrix = D_001EAF40;
    D_001D7E54 += D_001D7E50;
    work.lift.m[12] = D_001D7E58;
    work.lift.m[13] = D_001D7B10[D_001D7DA8][D_001D7DA4][variant].height;
    work.lift.m[14] = D_001D7E5C;
    offset.m[12] = D_001D7B10[D_001D7DA8][D_001D7DA4][variant].x;
    offset.m[13] = D_001D7B10[D_001D7DA8][D_001D7DA4][variant].y;
    offset.m[14] = D_001D7E48;
    if (D_001D7B10[D_001D7DA8][D_001D7DA4][variant].upright) {
        func_114C88(&rotation, D_001D7E54);
        func_114D18(&quarter, 1.5707963705062866f);
        func_115DD8(&matrix, &matrix, &work.lift);
        func_115DD8(&matrix, &matrix, &quarter);
        func_115DD8(&matrix, &matrix, &rotation);
    } else {
        func_114C88(&rotation, D_001D7E54);
        func_115DD8(&matrix, &matrix, &work.lift);
        func_115DD8(&matrix, &matrix, &rotation);
    }
    func_115DD8(&matrix, &matrix, &offset);
    Gum_LoadMatrix4(&matrix);

    Gum_MatrixMode(1);
    Gum_PushMatrix();
    Gum_LoadIdentity();
    work.view.eye.x = 0.0f;
    work.view.eye.y = 0.0f;
    work.view.eye.z = 4.0f;
    work.view.at.x = 0.0f;
    work.view.at.y = 0.0f;
    work.view.at.z = 0.0f;
    work.view.up.x = 0.0f;
    work.view.up.y = 1.0f;
    work.view.up.z = 0.0f;
    Gum_LookAt(&work.view.eye, &work.view.at, &work.view.up);

    if (D_001D7E60) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001D7E61)
            Gum_Ortho(D_001D7E30[0], D_001D7E30[1], D_001D7E30[2], D_001D7E30[3], D_001D7E30[4], D_001D7E30[5]);
        Gum_StoreMatrix(&D_002FE0F8);
    }
    if (D_001D7E62 && !D_001D7E60) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001D7E20, D_001D7E24, D_001D7E28, D_001D7E2C);
    }
    func_0825C0();

    {
        Texture *t = D_002FE178->mesh->texture;
        float size = 1.0f;

        if (D_001D7B10[D_001D7DA8][D_001D7DA4][variant].size != 0.0f)
            size = D_001D7B10[D_001D7DA8][D_001D7DA4][variant].size;
        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_001C73AC->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_0977E0(t->scale_u, -t->scale_v);
    }
    skipped = 0;
    func_0219E0(&skipped, id, -1, -1);
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_07E210(D_002FE178->mesh, D_0020CC60, 0, skipped, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    func_09C100(0, 0, 1, 1, 0xff0000, 0);
    if (D_001D7E60 || D_001D7E62) {
        Gum_MatrixMode(0);
        Gum_PopMatrix();
        Gum_UpdateMatrix();
    }
    Gum_MatrixMode(1);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
    Gum_MatrixMode(2);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
    func_097670(10);
}
