/* RAC5 role
 * Symbol: func_0D0F08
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
 *   Perspective and Scale show the camera setup, func_0868B8 advances the
 *   model D_00318C00, D_001F3A90 holds the placement records by D_001F3D28,
 *   D_001F3D24 and the variant from func_023E38, and func_085CA8 draws the
 *   mesh. The menu itself is not named.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0D0F08; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0D0F08 */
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

extern Entry *D_00318BF8;
extern int D_001F3D98;
extern int D_001F3D9C;
extern char D_00318C00[];
extern u8 D_001F3DCC;
extern int D_001F3CE8[][5];
extern int D_001F3D24;
extern int D_001F3D28;
extern Placement D_001F3A90[][5][2];
extern Matrix D_00318BB8;
extern Matrix D_00206CC0;
extern Matrix D_00318B78;
extern float D_001F3DD0;
extern float D_001F3DD4;
extern float D_001F3DD8;
extern float D_001F3DDC;
extern float D_001F3DC8;
extern u8 D_001F3DE0;
extern u8 D_001F3DE1;
extern u8 D_001F3DE2;
extern float D_001F3DB0[];
extern float D_001F3DA0;
extern float D_001F3DA4;
extern float D_001F3DA8;
extern float D_001F3DAC;
extern Display *D_001E332C;
extern int D_002276A0;

extern void func_0868B8(void *, int, int, float);
extern void func_089530(void);
extern void func_087980(int);
extern void func_089580(void);
extern void func_09F180(int);
extern void func_09F038(int, int);
extern void func_09F040(int, int);
extern void func_09F048(int, int);
extern void func_09EEC0(int);
extern void func_09EEE0(int);
extern void func_09F160(int, int, int);
extern void func_09F188(int, int, int, int, int);
extern void func_0A05B0(int, int, int);
extern void func_0A06D0(int, int);
extern void func_0A0A28(int);
extern void func_0A0BD8(int);
extern void func_0A3980(int, int, int, int, int, int);
extern int func_023E38(int slot, int bank);
extern void func_11FB48(Matrix *, float);
extern void func_11FBD8(Matrix *, float);
extern void func_120DF0(Matrix *, Matrix *, Matrix *);
extern void func_08A058(void);
extern void func_09F058(float, float);
extern void func_0227D0(void *record, int id, int variant, int index);
extern void func_085CA8(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0D0F08(void)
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

    if (D_00318BF8 == 0 || (D_001F3D98 == 0 && D_001F3D9C == 0))
        return;

    func_0868B8(D_00318C00, 0, 0, 0.033333335f);
    func_089530();
    func_087980(D_00318BF8->mesh->animator);
    func_089580();
    func_09F180(0);
    func_09F038(1, 1);
    func_09F040(0, 1);
    func_09F048(0, 0);
    func_09EEC0(9);
    func_09EEC0(4);
    func_09EEC0(0);
    func_09F160(6, 0, 255);
    func_09F188(0, 2, 3, 0, 0);
    if (D_001F3DCC) {
        func_0A05B0(1, 0, 1);
        func_0A06D0(1, 1);
        func_0A0A28(1);
        func_0A0BD8(1);
        func_0A3980(240, 0, 240, 272, 0xff0000, 0);
        func_0A06D0(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    id = D_001F3CE8[D_001F3D28][D_001F3D24];
    variant = func_023E38(id, -1);
    matrix = D_00318BB8;
    work.lift = D_00206CC0;
    offset = D_00206CC0;
    matrix = D_00206CC0;
    D_001F3DD4 += D_001F3DD0;
    work.lift.m[12] = D_001F3DD8;
    work.lift.m[13] = D_001F3A90[D_001F3D28][D_001F3D24][variant].height;
    work.lift.m[14] = D_001F3DDC;
    offset.m[12] = D_001F3A90[D_001F3D28][D_001F3D24][variant].x;
    offset.m[13] = D_001F3A90[D_001F3D28][D_001F3D24][variant].y;
    offset.m[14] = D_001F3DC8;
    if (D_001F3A90[D_001F3D28][D_001F3D24][variant].upright) {
        func_11FB48(&rotation, D_001F3DD4);
        func_11FBD8(&quarter, 1.5707963705062866f);
        func_120DF0(&matrix, &matrix, &work.lift);
        func_120DF0(&matrix, &matrix, &quarter);
        func_120DF0(&matrix, &matrix, &rotation);
    } else {
        func_11FB48(&rotation, D_001F3DD4);
        func_120DF0(&matrix, &matrix, &work.lift);
        func_120DF0(&matrix, &matrix, &rotation);
    }
    func_120DF0(&matrix, &matrix, &offset);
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

    if (D_001F3DE0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001F3DE1)
            Gum_Ortho(D_001F3DB0[0], D_001F3DB0[1], D_001F3DB0[2], D_001F3DB0[3], D_001F3DB0[4], D_001F3DB0[5]);
        Gum_StoreMatrix(&D_00318B78);
    }
    if (D_001F3DE2 && !D_001F3DE0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001F3DA0, D_001F3DA4, D_001F3DA8, D_001F3DAC);
    }
    func_08A058();

    {
        Texture *t = D_00318BF8->mesh->texture;
        float size = 1.0f;

        if (D_001F3A90[D_001F3D28][D_001F3D24][variant].size != 0.0f)
            size = D_001F3A90[D_001F3D28][D_001F3D24][variant].size;
        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_001E332C->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_09F058(t->scale_u, -t->scale_v);
    }
    skipped = 0;
    func_0227D0(&skipped, id, -1, -1);
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_085CA8(D_00318BF8->mesh, D_002276A0, 0, skipped, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    func_0A3980(0, 0, 1, 1, 0xff0000, 0);
    if (D_001F3DE0 || D_001F3DE2) {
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
    func_09EEE0(10);
}
