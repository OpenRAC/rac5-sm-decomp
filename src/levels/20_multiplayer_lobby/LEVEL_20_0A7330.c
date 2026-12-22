/* RAC5 role
 * Symbol: func_0A7330
 * Name: DrawArmorPreview
 * Kind: inferred
 * Subsystem: Menu / Player preview
 * Confidence: medium
 * Behavior: Draws the player model of a menu page. It returns at once when
 *   D_001131D8 is 1 or no preview model is loaded. It sets the render state,
 *   turns the preview model by the angle argument, animates it, poses the six
 *   armor parts of the player, sets a camera four units from the origin with
 *   an optional orthographic or perspective projection, then draws the model
 *   and the matching mesh of each present part and restores the matrix stacks.
 * Evidence: The matrix stack imports LookAt, Ortho and Perspective set the
 *   camera, func_0DBD40 builds the rotation, func_02F5E8 places the six parts,
 *   and func_067598 receives a mesh, a texture value and the inverse length of
 *   a matrix row. The meaning of D_001131D8 and of the flag at +0x2E0 of
 *   D_00137A28 is not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0A7330; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0A7330 */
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

extern int D_001131D8;
extern u8 D_0011322C;
extern float D_00113230;
extern Vec3 D_00113218;
extern int D_00113238[];
extern u8 D_00113250;
extern u8 D_00113251;
extern u8 D_00113252;
extern float D_001131F0[];
extern float D_00113208;
extern float D_0011320C;
extern float D_00113210;
extern float D_00113214;
extern u32 D_00121478[];
extern Player D_0013BA10;
extern Menu *D_00137A28;
extern int D_001454E0;
extern Matrix D_0019DB00;
extern Matrix D_0019DB40;
extern Body *D_0019DB80;
extern Entry *D_0019DB84;
extern char D_0019DBC0[];
extern float D_0019D9D0;
extern Display *D_00104194;

extern void func_07A580(int);
extern void func_07A440(int, int);
extern void func_07A448(int, int);
extern void func_07A450(int, int);
extern void func_07A2C8(int);
extern void func_07A568(int, int, int);
extern void func_07A588(int, int, int, int, int);
extern void func_07B948(u8, u8, u32);
extern void func_07BA68(int, int);
extern void func_07BDC0(int);
extern void func_07BF70(int);
extern void func_07EC28(int, int, int, int, int, int);
extern void func_0DBD40(Matrix *, float);
extern void func_0DC2B0(Matrix *, Matrix *, Matrix *);
extern void func_06AE28(void);
extern void func_0681A8(void *, void *, void *, float);
extern void func_0683E8(void *);
extern void func_0302B0(Player *, Body *);
extern void func_06AE78(void);
extern void func_02F5E8(Player *, Body *, Matrix *);
extern void func_032288(int);
extern void func_030270(Body *, Player *);
extern void func_06B7A8(void);
extern void func_07A460(float, float);
extern void func_067598(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0A7330(float angle)
{
    Matrix matrix;
    PreviewWork work;
    Player *player = &D_0013BA10;
    int texture;
    float length;

    if (D_001131D8 == 1 || D_0019DB84 == 0)
        return;

    func_07A580(0);
    func_07A440(1, 1);
    func_07A448(0, 1);
    func_07A450(0, 0);
    func_07A2C8(9);
    func_07A2C8(4);
    func_07A2C8(0);
    func_07A568(6, 0, 255);
    func_07A588(0, 2, 3, 0, 0);
    if (D_0011322C) {
        func_07B948(1, 0, 1);
        func_07BA68(1, 1);
        func_07BDC0(1);
        func_07BF70(1);
        func_07EC28(240, 0, 240, 272, 0xff0000, 0);
        func_07BA68(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    D_00113230 += 0.025f;
    matrix = D_0019DB40;
    func_0DBD40(&work.rotation, angle);
    func_0DC2B0(&matrix, &matrix, &work.rotation);
    matrix.m[12] = D_00113218.x;
    matrix.m[14] = D_00113218.z;
    matrix.m[13] = D_00113218.y;
    Gum_LoadMatrix4(&matrix);

    func_06AE28();
    func_0681A8(D_0019DBC0, 0, 0, 0.033333335f);
    func_0683E8(D_0019DBC0);
    func_0302B0(player, player->body);
    func_06AE78();
    func_02F5E8(player, player->body, &matrix);

    texture = D_001454E0;
    if (D_00137A28->hidden == 0) {
        u32 i;

        player->flags &= ~0x0004000000000000UL;
        player->body->alpha = player->alpha;
        func_032288(1);
        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                func_030270(player->parts[i], player);
                D_00113238[i] = D_001454E0;
            }
        }
    } else {
        D_0019DB80->alpha = 0;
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

    if (D_00113250) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_00113251)
            Gum_Ortho(D_001131F0[0], D_001131F0[1], D_001131F0[2], D_001131F0[3], D_001131F0[4], D_001131F0[5]);
        Gum_StoreMatrix(&D_0019DB00);
    }
    if (D_00113252 && !D_00113250) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_00113208, D_0011320C, D_00113210, D_00113214);
    }
    func_06B7A8();

    {
        Texture *t = D_0019DB84->mesh->texture;
        float size = D_0019D9D0;

        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_00104194->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_07A460(t->scale_u, -t->scale_v);
    }
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_067598(D_0019DB84->mesh, texture, 0, D_0019DB80->alpha, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    Gum_MatrixMode(2);

    if (D_00137A28->hidden == 0) {
        int i;

        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                u32 id = D_00121478[func_0002D8(i)];
                u32 j;

                for (j = 0; j < 8; j++) {
                    if (player->parts[i]->model->entries[j].id == id) {
                        float len;

                        Gum_LoadMatrix(&player->parts[i]->matrix);
                        len = sqrtf(player->parts[i]->matrix.m[8] * player->parts[i]->matrix.m[8]
                                   + player->parts[i]->matrix.m[9] * player->parts[i]->matrix.m[9]
                                   + player->parts[i]->matrix.m[10] * player->parts[i]->matrix.m[10]);
                        func_067598(player->parts[i]->model->entries[j].mesh, D_00113238[i], 0, 0, 1, 0, 0.0f, 0.0f, 1.0f / len, 0, 0);
                        break;
                    }
                }
            }
        }
    }
    func_07EC28(0, 0, 1, 1, 0xff0000, 0);
    if (D_00113250 || D_00113252) {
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
