/* RAC5 role
 * Symbol: func_0D3DA0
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
 *   Perspective and Scale show the camera setup, func_089330 advances the
 *   model D_00336140, D_0020D710 holds the placement records by D_0020D9A8,
 *   D_0020D9A4 and the variant from func_024808, and func_0886B8 draws the
 *   mesh. The menu itself is not named.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0D3DA0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0D3DA0 */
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

extern Entry *D_00336138;
extern int D_0020DA18;
extern int D_0020DA1C;
extern char D_00336140[];
extern u8 D_0020DA4C;
extern int D_0020D968[][5];
extern int D_0020D9A4;
extern int D_0020D9A8;
extern Placement D_0020D710[][5][2];
extern Matrix D_003360F8;
extern Matrix D_00220D40;
extern Matrix D_003360B8;
extern float D_0020DA50;
extern float D_0020DA54;
extern float D_0020DA58;
extern float D_0020DA5C;
extern float D_0020DA48;
extern u8 D_0020DA60;
extern u8 D_0020DA61;
extern u8 D_0020DA62;
extern float D_0020DA30[];
extern float D_0020DA20;
extern float D_0020DA24;
extern float D_0020DA28;
extern float D_0020DA2C;
extern Display *D_001FCFAC;
extern int D_00244BE0;

extern void func_089330(void *, int, int, float);
extern void func_08BFA8(void);
extern void func_08A3F8(int);
extern void func_08BFF8(void);
extern void func_0A1CD8(int);
extern void func_0A1B98(int, int);
extern void func_0A1BA0(int, int);
extern void func_0A1BA8(int, int);
extern void func_0A1A28(int);
extern void func_0A1A48(int);
extern void func_0A1CC0(int, int, int);
extern void func_0A1CE0(int, int, int, int, int);
extern void func_0A3108(int, int, int);
extern void func_0A3228(int, int);
extern void func_0A3580(int);
extern void func_0A3730(int);
extern void func_0A64D8(int, int, int, int, int, int);
extern int func_024808(int slot, int bank);
extern void func_1220E8(Matrix *, float);
extern void func_122178(Matrix *, float);
extern void func_123238(Matrix *, Matrix *, Matrix *);
extern void func_08CCD0(void);
extern void func_0A1BB8(float, float);
extern void func_023038(void *record, int id, int variant, int index);
extern void func_0886B8(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0D3DA0(void)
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

    if (D_00336138 == 0 || (D_0020DA18 == 0 && D_0020DA1C == 0))
        return;

    func_089330(D_00336140, 0, 0, 0.033333335f);
    func_08BFA8();
    func_08A3F8(D_00336138->mesh->animator);
    func_08BFF8();
    func_0A1CD8(0);
    func_0A1B98(1, 1);
    func_0A1BA0(0, 1);
    func_0A1BA8(0, 0);
    func_0A1A28(9);
    func_0A1A28(4);
    func_0A1A28(0);
    func_0A1CC0(6, 0, 255);
    func_0A1CE0(0, 2, 3, 0, 0);
    if (D_0020DA4C) {
        func_0A3108(1, 0, 1);
        func_0A3228(1, 1);
        func_0A3580(1);
        func_0A3730(1);
        func_0A64D8(240, 0, 240, 272, 0xff0000, 0);
        func_0A3228(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    id = D_0020D968[D_0020D9A8][D_0020D9A4];
    variant = func_024808(id, -1);
    matrix = D_003360F8;
    work.lift = D_00220D40;
    offset = D_00220D40;
    matrix = D_00220D40;
    D_0020DA54 += D_0020DA50;
    work.lift.m[12] = D_0020DA58;
    work.lift.m[13] = D_0020D710[D_0020D9A8][D_0020D9A4][variant].height;
    work.lift.m[14] = D_0020DA5C;
    offset.m[12] = D_0020D710[D_0020D9A8][D_0020D9A4][variant].x;
    offset.m[13] = D_0020D710[D_0020D9A8][D_0020D9A4][variant].y;
    offset.m[14] = D_0020DA48;
    if (D_0020D710[D_0020D9A8][D_0020D9A4][variant].upright) {
        func_1220E8(&rotation, D_0020DA54);
        func_122178(&quarter, 1.5707963705062866f);
        func_123238(&matrix, &matrix, &work.lift);
        func_123238(&matrix, &matrix, &quarter);
        func_123238(&matrix, &matrix, &rotation);
    } else {
        func_1220E8(&rotation, D_0020DA54);
        func_123238(&matrix, &matrix, &work.lift);
        func_123238(&matrix, &matrix, &rotation);
    }
    func_123238(&matrix, &matrix, &offset);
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

    if (D_0020DA60) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_0020DA61)
            Gum_Ortho(D_0020DA30[0], D_0020DA30[1], D_0020DA30[2], D_0020DA30[3], D_0020DA30[4], D_0020DA30[5]);
        Gum_StoreMatrix(&D_003360B8);
    }
    if (D_0020DA62 && !D_0020DA60) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_0020DA20, D_0020DA24, D_0020DA28, D_0020DA2C);
    }
    func_08CCD0();

    {
        Texture *t = D_00336138->mesh->texture;
        float size = 1.0f;

        if (D_0020D710[D_0020D9A8][D_0020D9A4][variant].size != 0.0f)
            size = D_0020D710[D_0020D9A8][D_0020D9A4][variant].size;
        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_001FCFAC->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_0A1BB8(t->scale_u, -t->scale_v);
    }
    skipped = 0;
    func_023038(&skipped, id, -1, -1);
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_0886B8(D_00336138->mesh, D_00244BE0, 0, skipped, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    func_0A64D8(0, 0, 1, 1, 0xff0000, 0);
    if (D_0020DA60 || D_0020DA62) {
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
    func_0A1A48(10);
}
