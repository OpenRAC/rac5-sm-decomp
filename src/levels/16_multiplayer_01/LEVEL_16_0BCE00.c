/* RAC5 role
 * Symbol: func_0BCE00
 * Name: DrawArmorPreview
 * Kind: inferred
 * Subsystem: Menu / Player preview
 * Confidence: medium
 * Behavior: Draws the player model of a menu page. It returns at once when
 *   D_001B0AF8 is 1 or no preview model is loaded. It sets the render state,
 *   turns the preview model by the angle argument, animates it, poses the six
 *   armor parts of the player, sets a camera four units from the origin with
 *   an optional orthographic or perspective projection, then draws the model
 *   and the matching mesh of each present part and restores the matrix stacks.
 * Evidence: The matrix stack imports LookAt, Ortho and Perspective set the
 *   camera, func_1036B0 builds the rotation, func_035200 places the six parts,
 *   and func_079928 receives a mesh, a texture value and the inverse length of
 *   a matrix row. The meaning of D_001B0AF8 and of the flag at +0x2E0 of
 *   D_001E00A8 is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0BCE00; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0BCE00 */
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

extern int D_001B0AF8;
extern u8 D_001B0B4C;
extern float D_001B0B50;
extern Vec3 D_001B0B38;
extern int D_001B0B58[];
extern u8 D_001B0B70;
extern u8 D_001B0B71;
extern u8 D_001B0B72;
extern float D_001B0B10[];
extern float D_001B0B28;
extern float D_001B0B2C;
extern float D_001B0B30;
extern float D_001B0B34;
extern u32 D_001C03F8[];
extern Player D_001E4090;
extern Menu *D_001E00A8;
extern int D_001F1C60;
extern Matrix D_0027A2C0;
extern Matrix D_0027A300;
extern Body *D_0027A340;
extern Entry *D_0027A344;
extern char D_0027A380[];
extern float D_0027A190;
extern Display *D_001A1AB4;

extern void func_08FE88(int);
extern void func_08FD48(int, int);
extern void func_08FD50(int, int);
extern void func_08FD58(int, int);
extern void func_08FBC8(int);
extern void func_08FE70(int, int, int);
extern void func_08FE90(int, int, int, int, int);
extern void func_091250(u8, u8, u32);
extern void func_091370(int, int);
extern void func_0916C8(int);
extern void func_091878(int);
extern void func_094530(int, int, int, int, int, int);
extern void func_1036B0(Matrix *, float);
extern void func_103D78(Matrix *, Matrix *, Matrix *);
extern void func_07D1B8(void);
extern void func_07A538(void *, void *, void *, float);
extern void func_07A778(void *);
extern void func_035EC8(Player *, Body *);
extern void func_07D208(void);
extern void func_035200(Player *, Body *, Matrix *);
extern void func_037FA0(int);
extern void func_035E88(Body *, Player *);
extern void func_07DB70(void);
extern void func_08FD68(float, float);
extern void func_079928(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0BCE00(float angle)
{
    Matrix matrix;
    PreviewWork work;
    Player *player = &D_001E4090;
    int texture;
    float length;

    if (D_001B0AF8 == 1 || D_0027A344 == 0)
        return;

    func_08FE88(0);
    func_08FD48(1, 1);
    func_08FD50(0, 1);
    func_08FD58(0, 0);
    func_08FBC8(9);
    func_08FBC8(4);
    func_08FBC8(0);
    func_08FE70(6, 0, 255);
    func_08FE90(0, 2, 3, 0, 0);
    if (D_001B0B4C) {
        func_091250(1, 0, 1);
        func_091370(1, 1);
        func_0916C8(1);
        func_091878(1);
        func_094530(240, 0, 240, 272, 0xff0000, 0);
        func_091370(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    D_001B0B50 += 0.025f;
    matrix = D_0027A300;
    func_1036B0(&work.rotation, angle);
    func_103D78(&matrix, &matrix, &work.rotation);
    matrix.m[12] = D_001B0B38.x;
    matrix.m[14] = D_001B0B38.z;
    matrix.m[13] = D_001B0B38.y;
    Gum_LoadMatrix4(&matrix);

    func_07D1B8();
    func_07A538(D_0027A380, 0, 0, 0.033333335f);
    func_07A778(D_0027A380);
    func_035EC8(player, player->body);
    func_07D208();
    func_035200(player, player->body, &matrix);

    texture = D_001F1C60;
    if (D_001E00A8->hidden == 0) {
        u32 i;

        player->flags &= ~0x0004000000000000UL;
        player->body->alpha = player->alpha;
        func_037FA0(1);
        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                func_035E88(player->parts[i], player);
                D_001B0B58[i] = D_001F1C60;
            }
        }
    } else {
        D_0027A340->alpha = 0;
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

    if (D_001B0B70) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001B0B71)
            Gum_Ortho(D_001B0B10[0], D_001B0B10[1], D_001B0B10[2], D_001B0B10[3], D_001B0B10[4], D_001B0B10[5]);
        Gum_StoreMatrix(&D_0027A2C0);
    }
    if (D_001B0B72 && !D_001B0B70) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001B0B28, D_001B0B2C, D_001B0B30, D_001B0B34);
    }
    func_07DB70();

    {
        Texture *t = D_0027A344->mesh->texture;
        float size = D_0027A190;

        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_001A1AB4->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_08FD68(t->scale_u, -t->scale_v);
    }
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_079928(D_0027A344->mesh, texture, 0, D_0027A340->alpha, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    Gum_MatrixMode(2);

    if (D_001E00A8->hidden == 0) {
        int i;

        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                u32 id = D_001C03F8[func_0002D8(i)];
                u32 j;

                for (j = 0; j < 8; j++) {
                    if (player->parts[i]->model->entries[j].id == id) {
                        float len;

                        Gum_LoadMatrix(&player->parts[i]->matrix);
                        len = sqrtf(player->parts[i]->matrix.m[8] * player->parts[i]->matrix.m[8]
                                   + player->parts[i]->matrix.m[9] * player->parts[i]->matrix.m[9]
                                   + player->parts[i]->matrix.m[10] * player->parts[i]->matrix.m[10]);
                        func_079928(player->parts[i]->model->entries[j].mesh, D_001B0B58[i], 0, 0, 1, 0, 0.0f, 0.0f, 1.0f / len, 0, 0);
                        break;
                    }
                }
            }
        }
    }
    func_094530(0, 0, 1, 1, 0xff0000, 0);
    if (D_001B0B70 || D_001B0B72) {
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
