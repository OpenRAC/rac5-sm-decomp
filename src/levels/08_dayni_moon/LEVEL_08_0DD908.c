/* RAC5 role
 * Symbol: func_0DD908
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
 *   Perspective and Scale show the camera setup, func_0910C8 advances the
 *   model D_0037BFC0, D_0024D5D0 holds the placement records by D_0024D868,
 *   D_0024D864 and the variant from func_025720, and func_0904B8 draws the
 *   mesh. The menu itself is not named.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0DD908; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0DD908 */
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

extern Entry *D_0037BFB8;
extern int D_0024D8D8;
extern int D_0024D8DC;
extern char D_0037BFC0[];
extern u8 D_0024D90C;
extern int D_0024D828[][5];
extern int D_0024D864;
extern int D_0024D868;
extern Placement D_0024D5D0[][5][2];
extern Matrix D_0037BF78;
extern Matrix D_00261A40;
extern Matrix D_0037BF38;
extern float D_0024D910;
extern float D_0024D914;
extern float D_0024D918;
extern float D_0024D91C;
extern float D_0024D908;
extern u8 D_0024D920;
extern u8 D_0024D921;
extern u8 D_0024D922;
extern float D_0024D8F0[];
extern float D_0024D8E0;
extern float D_0024D8E4;
extern float D_0024D8E8;
extern float D_0024D8EC;
extern Display *D_0023CB2C;
extern int D_0028AA60;

extern void func_0910C8(void *, int, int, float);
extern void func_093D40(void);
extern void func_092190(int);
extern void func_093D90(void);
extern void func_0AB4B8(int);
extern void func_0AB378(int, int);
extern void func_0AB380(int, int);
extern void func_0AB388(int, int);
extern void func_0AB208(int);
extern void func_0AB228(int);
extern void func_0AB4A0(int, int, int);
extern void func_0AB4C0(int, int, int, int, int);
extern void func_0AC8E8(int, int, int);
extern void func_0ACA08(int, int);
extern void func_0ACD60(int);
extern void func_0ACF10(int);
extern void func_0AFCB8(int, int, int, int, int, int);
extern int func_025720(int slot, int bank);
extern void func_135110(Matrix *, float);
extern void func_1351A0(Matrix *, float);
extern void func_1363B8(Matrix *, Matrix *, Matrix *);
extern void func_094880(void);
extern void func_0AB398(float, float);
extern void func_023F50(void *record, int id, int variant, int index);
extern void func_0904B8(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0DD908(void)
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

    if (D_0037BFB8 == 0 || (D_0024D8D8 == 0 && D_0024D8DC == 0))
        return;

    func_0910C8(D_0037BFC0, 0, 0, 0.033333335f);
    func_093D40();
    func_092190(D_0037BFB8->mesh->animator);
    func_093D90();
    func_0AB4B8(0);
    func_0AB378(1, 1);
    func_0AB380(0, 1);
    func_0AB388(0, 0);
    func_0AB208(9);
    func_0AB208(4);
    func_0AB208(0);
    func_0AB4A0(6, 0, 255);
    func_0AB4C0(0, 2, 3, 0, 0);
    if (D_0024D90C) {
        func_0AC8E8(1, 0, 1);
        func_0ACA08(1, 1);
        func_0ACD60(1);
        func_0ACF10(1);
        func_0AFCB8(240, 0, 240, 272, 0xff0000, 0);
        func_0ACA08(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    id = D_0024D828[D_0024D868][D_0024D864];
    variant = func_025720(id, -1);
    matrix = D_0037BF78;
    work.lift = D_00261A40;
    offset = D_00261A40;
    matrix = D_00261A40;
    D_0024D914 += D_0024D910;
    work.lift.m[12] = D_0024D918;
    work.lift.m[13] = D_0024D5D0[D_0024D868][D_0024D864][variant].height;
    work.lift.m[14] = D_0024D91C;
    offset.m[12] = D_0024D5D0[D_0024D868][D_0024D864][variant].x;
    offset.m[13] = D_0024D5D0[D_0024D868][D_0024D864][variant].y;
    offset.m[14] = D_0024D908;
    if (D_0024D5D0[D_0024D868][D_0024D864][variant].upright) {
        func_135110(&rotation, D_0024D914);
        func_1351A0(&quarter, 1.5707963705062866f);
        func_1363B8(&matrix, &matrix, &work.lift);
        func_1363B8(&matrix, &matrix, &quarter);
        func_1363B8(&matrix, &matrix, &rotation);
    } else {
        func_135110(&rotation, D_0024D914);
        func_1363B8(&matrix, &matrix, &work.lift);
        func_1363B8(&matrix, &matrix, &rotation);
    }
    func_1363B8(&matrix, &matrix, &offset);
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

    if (D_0024D920) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_0024D921)
            Gum_Ortho(D_0024D8F0[0], D_0024D8F0[1], D_0024D8F0[2], D_0024D8F0[3], D_0024D8F0[4], D_0024D8F0[5]);
        Gum_StoreMatrix(&D_0037BF38);
    }
    if (D_0024D922 && !D_0024D920) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_0024D8E0, D_0024D8E4, D_0024D8E8, D_0024D8EC);
    }
    func_094880();

    {
        Texture *t = D_0037BFB8->mesh->texture;
        float size = 1.0f;

        if (D_0024D5D0[D_0024D868][D_0024D864][variant].size != 0.0f)
            size = D_0024D5D0[D_0024D868][D_0024D864][variant].size;
        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_0023CB2C->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_0AB398(t->scale_u, -t->scale_v);
    }
    skipped = 0;
    func_023F50(&skipped, id, -1, -1);
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_0904B8(D_0037BFB8->mesh, D_0028AA60, 0, skipped, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    func_0AFCB8(0, 0, 1, 1, 0xff0000, 0);
    if (D_0024D920 || D_0024D922) {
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
    func_0AB228(10);
}
