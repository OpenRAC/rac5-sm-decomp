/* RAC5 role
 * Symbol: func_0CEB40
 * Name: DrawArmorPreview
 * Kind: inferred
 * Subsystem: Menu / Player preview
 * Confidence: medium
 * Behavior: Draws the player model of a menu page. It returns at once when
 *   D_0020BC48 is 1 or no preview model is loaded. It sets the render state,
 *   turns the preview model by the angle argument, animates it, poses the six
 *   armor parts of the player, sets a camera four units from the origin with
 *   an optional orthographic or perspective projection, then draws the model
 *   and the matching mesh of each present part and restores the matrix stacks.
 * Evidence: The matrix stack imports LookAt, Ortho and Perspective set the
 *   camera, func_1220E8 builds the rotation, func_037828 places the six parts,
 *   and func_0886B8 receives a mesh, a texture value and the inverse length of
 *   a matrix row. The meaning of D_0020BC48 and of the flag at +0x2E0 of
 *   D_0023A7A8 is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0CEB40; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0CEB40 */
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

extern int D_0020BC48;
extern u8 D_0020BC9C;
extern float D_0020BCA0;
extern Vec3 D_0020BC88;
extern int D_0020BCA8[];
extern u8 D_0020BCC0;
extern u8 D_0020BCC1;
extern u8 D_0020BCC2;
extern float D_0020BC60[];
extern float D_0020BC78;
extern float D_0020BC7C;
extern float D_0020BC80;
extern float D_0020BC84;
extern u32 D_002143F8[];
extern Player D_0023E540;
extern Menu *D_0023A7A8;
extern int D_00244BE0;
extern Matrix D_00335640;
extern Matrix D_00335680;
extern Body *D_003356C0;
extern Entry *D_003356C4;
extern char D_00335700[];
extern float D_00335510;
extern Display *D_001FCFAC;

extern void func_0A1CD8(int);
extern void func_0A1B98(int, int);
extern void func_0A1BA0(int, int);
extern void func_0A1BA8(int, int);
extern void func_0A1A28(int);
extern void func_0A1CC0(int, int, int);
extern void func_0A1CE0(int, int, int, int, int);
extern void func_0A3108(u8, u8, u32);
extern void func_0A3228(int, int);
extern void func_0A3580(int);
extern void func_0A3730(int);
extern void func_0A64D8(int, int, int, int, int, int);
extern void func_1220E8(Matrix *, float);
extern void func_123238(Matrix *, Matrix *, Matrix *);
extern void func_08BFA8(void);
extern void func_089330(void *, void *, void *, float);
extern void func_089570(void *);
extern void func_038508(Player *, Body *);
extern void func_08BFF8(void);
extern void func_037828(Player *, Body *, Matrix *);
extern void func_03A720(int);
extern void func_0384C8(Body *, Player *);
extern void func_08CCD0(void);
extern void func_0A1BB8(float, float);
extern void func_0886B8(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0CEB40(float angle)
{
    Matrix matrix;
    PreviewWork work;
    Player *player = &D_0023E540;
    int texture;
    float length;

    if (D_0020BC48 == 1 || D_003356C4 == 0)
        return;

    func_0A1CD8(0);
    func_0A1B98(1, 1);
    func_0A1BA0(0, 1);
    func_0A1BA8(0, 0);
    func_0A1A28(9);
    func_0A1A28(4);
    func_0A1A28(0);
    func_0A1CC0(6, 0, 255);
    func_0A1CE0(0, 2, 3, 0, 0);
    if (D_0020BC9C) {
        func_0A3108(1, 0, 1);
        func_0A3228(1, 1);
        func_0A3580(1);
        func_0A3730(1);
        func_0A64D8(240, 0, 240, 272, 0xff0000, 0);
        func_0A3228(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    D_0020BCA0 += 0.025f;
    matrix = D_00335680;
    func_1220E8(&work.rotation, angle);
    func_123238(&matrix, &matrix, &work.rotation);
    matrix.m[12] = D_0020BC88.x;
    matrix.m[14] = D_0020BC88.z;
    matrix.m[13] = D_0020BC88.y;
    Gum_LoadMatrix4(&matrix);

    func_08BFA8();
    func_089330(D_00335700, 0, 0, 0.033333335f);
    func_089570(D_00335700);
    func_038508(player, player->body);
    func_08BFF8();
    func_037828(player, player->body, &matrix);

    texture = D_00244BE0;
    if (D_0023A7A8->hidden == 0) {
        u32 i;

        player->flags &= ~0x0004000000000000UL;
        player->body->alpha = player->alpha;
        func_03A720(1);
        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                func_0384C8(player->parts[i], player);
                D_0020BCA8[i] = D_00244BE0;
            }
        }
    } else {
        D_003356C0->alpha = 0;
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

    if (D_0020BCC0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_0020BCC1)
            Gum_Ortho(D_0020BC60[0], D_0020BC60[1], D_0020BC60[2], D_0020BC60[3], D_0020BC60[4], D_0020BC60[5]);
        Gum_StoreMatrix(&D_00335640);
    }
    if (D_0020BCC2 && !D_0020BCC0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_0020BC78, D_0020BC7C, D_0020BC80, D_0020BC84);
    }
    func_08CCD0();

    {
        Texture *t = D_003356C4->mesh->texture;
        float size = D_00335510;

        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_001FCFAC->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_0A1BB8(t->scale_u, -t->scale_v);
    }
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_0886B8(D_003356C4->mesh, texture, 0, D_003356C0->alpha, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    Gum_MatrixMode(2);

    if (D_0023A7A8->hidden == 0) {
        int i;

        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                u32 id = D_002143F8[func_0002D8(i)];
                u32 j;

                for (j = 0; j < 8; j++) {
                    if (player->parts[i]->model->entries[j].id == id) {
                        float len;

                        Gum_LoadMatrix(&player->parts[i]->matrix);
                        len = sqrtf(player->parts[i]->matrix.m[8] * player->parts[i]->matrix.m[8]
                                   + player->parts[i]->matrix.m[9] * player->parts[i]->matrix.m[9]
                                   + player->parts[i]->matrix.m[10] * player->parts[i]->matrix.m[10]);
                        func_0886B8(player->parts[i]->model->entries[j].mesh, D_0020BCA8[i], 0, 0, 1, 0, 0.0f, 0.0f, 1.0f / len, 0, 0);
                        break;
                    }
                }
            }
        }
    }
    func_0A64D8(0, 0, 1, 1, 0xff0000, 0);
    if (D_0020BCC0 || D_0020BCC2) {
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
