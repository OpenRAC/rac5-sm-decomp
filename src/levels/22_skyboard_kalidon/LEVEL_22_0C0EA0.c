/* RAC5 role
 * Symbol: func_0C0EA0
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
 *   Perspective and Scale show the camera setup, func_07A378 advances the
 *   model D_00282900, D_00163A90 holds the placement records by D_00163D28,
 *   D_00163D24 and the variant from func_01FCD8, and func_079768 draws the
 *   mesh. The menu itself is not named.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0C0EA0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0C0EA0 */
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

extern Entry *D_002828F8;
extern int D_00163D98;
extern int D_00163D9C;
extern char D_00282900[];
extern u8 D_00163DCC;
extern int D_00163CE8[][5];
extern int D_00163D24;
extern int D_00163D28;
extern Placement D_00163A90[][5][2];
extern Matrix D_002828B8;
extern Matrix D_00175240;
extern Matrix D_00282878;
extern float D_00163DD0;
extern float D_00163DD4;
extern float D_00163DD8;
extern float D_00163DDC;
extern float D_00163DC8;
extern u8 D_00163DE0;
extern u8 D_00163DE1;
extern u8 D_00163DE2;
extern float D_00163DB0[];
extern float D_00163DA0;
extern float D_00163DA4;
extern float D_00163DA8;
extern float D_00163DAC;
extern Display *D_0015332C;
extern int D_001913E0;

extern void func_07A378(void *, int, int, float);
extern void func_07CFF0(void);
extern void func_07B440(int);
extern void func_07D040(void);
extern void func_08F238(int);
extern void func_08F0F8(int, int);
extern void func_08F100(int, int);
extern void func_08F108(int, int);
extern void func_08EF88(int);
extern void func_08EFA8(int);
extern void func_08F220(int, int, int);
extern void func_08F240(int, int, int, int, int);
extern void func_090600(int, int, int);
extern void func_090720(int, int);
extern void func_090A78(int);
extern void func_090C28(int);
extern void func_0939D0(int, int, int, int, int, int);
extern int func_01FCD8(int slot, int bank);
extern void func_0FD030(Matrix *, float);
extern void func_0FD0C0(Matrix *, float);
extern void func_0FD6F8(Matrix *, Matrix *, Matrix *);
extern void func_07D970(void);
extern void func_08F118(float, float);
extern void func_01E778(void *record, int id, int variant, int index);
extern void func_079768(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0C0EA0(void)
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

    if (D_002828F8 == 0 || (D_00163D98 == 0 && D_00163D9C == 0))
        return;

    func_07A378(D_00282900, 0, 0, 0.033333335f);
    func_07CFF0();
    func_07B440(D_002828F8->mesh->animator);
    func_07D040();
    func_08F238(0);
    func_08F0F8(1, 1);
    func_08F100(0, 1);
    func_08F108(0, 0);
    func_08EF88(9);
    func_08EF88(4);
    func_08EF88(0);
    func_08F220(6, 0, 255);
    func_08F240(0, 2, 3, 0, 0);
    if (D_00163DCC) {
        func_090600(1, 0, 1);
        func_090720(1, 1);
        func_090A78(1);
        func_090C28(1);
        func_0939D0(240, 0, 240, 272, 0xff0000, 0);
        func_090720(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    id = D_00163CE8[D_00163D28][D_00163D24];
    variant = func_01FCD8(id, -1);
    matrix = D_002828B8;
    work.lift = D_00175240;
    offset = D_00175240;
    matrix = D_00175240;
    D_00163DD4 += D_00163DD0;
    work.lift.m[12] = D_00163DD8;
    work.lift.m[13] = D_00163A90[D_00163D28][D_00163D24][variant].height;
    work.lift.m[14] = D_00163DDC;
    offset.m[12] = D_00163A90[D_00163D28][D_00163D24][variant].x;
    offset.m[13] = D_00163A90[D_00163D28][D_00163D24][variant].y;
    offset.m[14] = D_00163DC8;
    if (D_00163A90[D_00163D28][D_00163D24][variant].upright) {
        func_0FD030(&rotation, D_00163DD4);
        func_0FD0C0(&quarter, 1.5707963705062866f);
        func_0FD6F8(&matrix, &matrix, &work.lift);
        func_0FD6F8(&matrix, &matrix, &quarter);
        func_0FD6F8(&matrix, &matrix, &rotation);
    } else {
        func_0FD030(&rotation, D_00163DD4);
        func_0FD6F8(&matrix, &matrix, &work.lift);
        func_0FD6F8(&matrix, &matrix, &rotation);
    }
    func_0FD6F8(&matrix, &matrix, &offset);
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

    if (D_00163DE0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_00163DE1)
            Gum_Ortho(D_00163DB0[0], D_00163DB0[1], D_00163DB0[2], D_00163DB0[3], D_00163DB0[4], D_00163DB0[5]);
        Gum_StoreMatrix(&D_00282878);
    }
    if (D_00163DE2 && !D_00163DE0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_00163DA0, D_00163DA4, D_00163DA8, D_00163DAC);
    }
    func_07D970();

    {
        Texture *t = D_002828F8->mesh->texture;
        float size = 1.0f;

        if (D_00163A90[D_00163D28][D_00163D24][variant].size != 0.0f)
            size = D_00163A90[D_00163D28][D_00163D24][variant].size;
        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_0015332C->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_08F118(t->scale_u, -t->scale_v);
    }
    skipped = 0;
    func_01E778(&skipped, id, -1, -1);
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_079768(D_002828F8->mesh, D_001913E0, 0, skipped, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    func_0939D0(0, 0, 1, 1, 0xff0000, 0);
    if (D_00163DE0 || D_00163DE2) {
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
    func_08EFA8(10);
}
