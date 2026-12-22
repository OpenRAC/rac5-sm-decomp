/* RAC5 role
 * Symbol: func_0CD4E8
 * Name: DrawArmorPreview
 * Kind: inferred
 * Subsystem: Menu / Player preview
 * Confidence: medium
 * Behavior: Draws the player model of a menu page. It returns at once when
 *   D_0021B2C8 is 1 or no preview model is loaded. It sets the render state,
 *   turns the preview model by the angle argument, animates it, poses the six
 *   armor parts of the player, sets a camera four units from the origin with
 *   an optional orthographic or perspective projection, then draws the model
 *   and the matching mesh of each present part and restores the matrix stacks.
 * Evidence: The matrix stack imports LookAt, Ortho and Perspective set the
 *   camera, func_1221C0 builds the rotation, func_0370B8 places the six parts,
 *   and func_0881A8 receives a mesh, a texture value and the inverse length of
 *   a matrix row. The meaning of D_0021B2C8 and of the flag at +0x2E0 of
 *   D_0024C228 is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0CD4E8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0CD4E8 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;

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
} Mesh;

typedef struct {
    char pad00[0x04];
    Mesh *mesh;
    char pad08[0x20 - 0x08];
    u32 id;
    char pad24[0x34 - 0x24];
} Entry;

typedef struct {
    char pad00[0x04];
    Entry *entries;
} Model;

typedef struct {
    Matrix matrix;
    Model *model;
    char pad44[0x74 - 0x44];
    u16 alpha;
} Body;

typedef struct {
    char pad000[0x10C];
    u16 alpha;
    char pad10E[0x59C - 0x10E];
    Body *body;
    char pad5A0[0x5B8 - 0x5A0];
    Body *parts[6];
    char pad5D0[0x960 - 0x5D0];
    u64 flags;
} Player;

typedef struct { char pad000[0x2E0]; char hidden; } Menu;
typedef struct { char pad00[0x20]; int wide; } Display;

extern int D_0021B2C8;
extern u8 D_0021B31C;
extern float D_0021B320;
extern Vec3 D_0021B308;
extern int D_0021B328[];
extern u8 D_0021B340;
extern u8 D_0021B341;
extern u8 D_0021B342;
extern float D_0021B2E0[];
extern float D_0021B2F8;
extern float D_0021B2FC;
extern float D_0021B300;
extern float D_0021B304;
extern u32 D_00224378[];
extern Player D_0024FFC0;
extern Menu *D_0024C228;
extern int D_00256660;
extern Matrix D_003470C0;
extern Matrix D_00347100;
extern Body *D_00347140;
extern Entry *D_00347144;
extern char D_00347180[];
extern float D_00346F90;
extern Display *D_0020C62C;

extern void func_0A0940(int);
extern void func_0A0800(int, int);
extern void func_0A0808(int, int);
extern void func_0A0810(int, int);
extern void func_0A0690(int);
extern void func_0A0928(int, int, int);
extern void func_0A0948(int, int, int, int, int);
extern void func_0A1D70(u8, u8, u32);
extern void func_0A1E90(int, int);
extern void func_0A21E8(int);
extern void func_0A2398(int);
extern void func_0A5140(int, int, int, int, int, int);
extern void func_1221C0(Matrix *, float);
extern void func_123310(Matrix *, Matrix *, Matrix *);
extern void func_08BA30(void);
extern void func_088DB8(void *, void *, void *, float);
extern void func_088FF8(void *);
extern void func_037D98(Player *, Body *);
extern void func_08BA80(void);
extern void func_0370B8(Player *, Body *, Matrix *);
extern void func_03A2D8(int);
extern void func_037D58(Body *, Player *);
extern void func_08C590(void);
extern void func_0A0820(float, float);
extern void func_0881A8(Mesh *, int, int, int, int, int, float, float, float, int, int);
extern u32 func_0002D8(int);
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
    Matrix rotation;
    struct {
        Vec3 eye;
        int pad0C;
        Vec3 at;
        int pad1C;
        Vec3 up;
    } view;
    Vec3 scale;
} PreviewWork;

void func_0CD4E8(float angle)
{
    Matrix matrix;
    PreviewWork work;
    Player *player = &D_0024FFC0;
    int texture;
    float length;

    if (D_0021B2C8 == 1 || D_00347144 == 0)
        return;

    func_0A0940(0);
    func_0A0800(1, 1);
    func_0A0808(0, 1);
    func_0A0810(0, 0);
    func_0A0690(9);
    func_0A0690(4);
    func_0A0690(0);
    func_0A0928(6, 0, 255);
    func_0A0948(0, 2, 3, 0, 0);
    if (D_0021B31C) {
        func_0A1D70(1, 0, 1);
        func_0A1E90(1, 1);
        func_0A21E8(1);
        func_0A2398(1);
        func_0A5140(240, 0, 240, 272, 0xff0000, 0);
        func_0A1E90(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    D_0021B320 += 0.025f;
    matrix = D_00347100;
    func_1221C0(&work.rotation, angle);
    func_123310(&matrix, &matrix, &work.rotation);
    matrix.m[12] = D_0021B308.x;
    matrix.m[14] = D_0021B308.z;
    matrix.m[13] = D_0021B308.y;
    Gum_LoadMatrix4(&matrix);

    func_08BA30();
    func_088DB8(D_00347180, 0, 0, 0.033333335f);
    func_088FF8(D_00347180);
    func_037D98(player, player->body);
    func_08BA80();
    func_0370B8(player, player->body, &matrix);

    texture = D_00256660;
    if (D_0024C228->hidden == 0) {
        u32 i;

        player->flags &= ~0x0004000000000000UL;
        player->body->alpha = player->alpha;
        func_03A2D8(1);
        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                func_037D58(player->parts[i], player);
                D_0021B328[i] = D_00256660;
            }
        }
    } else {
        D_00347140->alpha = 0;
    }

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

    if (D_0021B340) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_0021B341)
            Gum_Ortho(D_0021B2E0[0], D_0021B2E0[1], D_0021B2E0[2], D_0021B2E0[3], D_0021B2E0[4], D_0021B2E0[5]);
        Gum_StoreMatrix(&D_003470C0);
    }
    if (D_0021B342 && !D_0021B340) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_0021B2F8, D_0021B2FC, D_0021B300, D_0021B304);
    }
    func_08C590();

    {
        Texture *t = D_00347144->mesh->texture;
        float size = D_00346F90;

        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_0020C62C->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_0A0820(t->scale_u, -t->scale_v);
    }
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_0881A8(D_00347144->mesh, texture, 0, D_00347140->alpha, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    Gum_MatrixMode(2);

    if (D_0024C228->hidden == 0) {
        int i;

        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                u32 id = D_00224378[func_0002D8(i)];
                u32 j;

                for (j = 0; j < 8; j++) {
                    if (player->parts[i]->model->entries[j].id == id) {
                        float len;

                        Gum_LoadMatrix(&player->parts[i]->matrix);
                        len = sqrtf(player->parts[i]->matrix.m[8] * player->parts[i]->matrix.m[8]
                                   + player->parts[i]->matrix.m[9] * player->parts[i]->matrix.m[9]
                                   + player->parts[i]->matrix.m[10] * player->parts[i]->matrix.m[10]);
                        func_0881A8(player->parts[i]->model->entries[j].mesh, D_0021B328[i], 0, 0, 1, 0, 0.0f, 0.0f, 1.0f / len, 0, 0);
                        break;
                    }
                }
            }
        }
    }
    func_0A5140(0, 0, 1, 1, 0xff0000, 0);
    if (D_0021B340 || D_0021B342) {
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
}
