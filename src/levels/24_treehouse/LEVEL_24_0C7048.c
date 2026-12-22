/* RAC5 role
 * Symbol: func_0C7048
 * Name: DrawArmorPreview
 * Kind: inferred
 * Subsystem: Menu / Player preview
 * Confidence: medium
 * Behavior: Draws the player model of a menu page. It returns at once when
 *   D_001D38C8 is 1 or no preview model is loaded. It sets the render state,
 *   turns the preview model by the angle argument, animates it, poses the six
 *   armor parts of the player, sets a camera four units from the origin with
 *   an optional orthographic or perspective projection, then draws the model
 *   and the matching mesh of each present part and restores the matrix stacks.
 * Evidence: The matrix stack imports LookAt, Ortho and Perspective set the
 *   camera, func_119D90 builds the rotation, func_031F70 places the six parts,
 *   and func_0815F0 receives a mesh, a texture value and the inverse length of
 *   a matrix row. The meaning of D_001D38C8 and of the flag at +0x2E0 of
 *   D_001FD2A8 is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0C7048; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0C7048 */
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

extern int D_001D38C8;
extern u8 D_001D391C;
extern float D_001D3920;
extern Vec3 D_001D3908;
extern int D_001D3928[];
extern u8 D_001D3940;
extern u8 D_001D3941;
extern u8 D_001D3942;
extern float D_001D38E0[];
extern float D_001D38F8;
extern float D_001D38FC;
extern float D_001D3900;
extern float D_001D3904;
extern u32 D_001DC1F8[];
extern Player D_00201040;
extern Menu *D_001FD2A8;
extern int D_002076E0;
extern Matrix D_002F8100;
extern Matrix D_002F8140;
extern Body *D_002F8180;
extern Entry *D_002F8184;
extern char D_002F81C0[];
extern float D_002F7FD0;
extern Display *D_001C4C2C;

extern void func_09A438(int);
extern void func_09A2F8(int, int);
extern void func_09A300(int, int);
extern void func_09A308(int, int);
extern void func_09A188(int);
extern void func_09A420(int, int, int);
extern void func_09A440(int, int, int, int, int);
extern void func_09B868(u8, u8, u32);
extern void func_09B988(int, int);
extern void func_09BCE0(int);
extern void func_09BE90(int);
extern void func_09EC38(int, int, int, int, int, int);
extern void func_119D90(Matrix *, float);
extern void func_11AEE0(Matrix *, Matrix *, Matrix *);
extern void func_084E78(void);
extern void func_082200(void *, void *, void *, float);
extern void func_082440(void *);
extern void func_032C50(Player *, Body *);
extern void func_084EC8(void);
extern void func_031F70(Player *, Body *, Matrix *);
extern void func_0350C0(int);
extern void func_032C10(Body *, Player *);
extern void func_0859A0(void);
extern void func_09A318(float, float);
extern void func_0815F0(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0C7048(float angle)
{
    Matrix matrix;
    PreviewWork work;
    Player *player = &D_00201040;
    int texture;
    float length;

    if (D_001D38C8 == 1 || D_002F8184 == 0)
        return;

    func_09A438(0);
    func_09A2F8(1, 1);
    func_09A300(0, 1);
    func_09A308(0, 0);
    func_09A188(9);
    func_09A188(4);
    func_09A188(0);
    func_09A420(6, 0, 255);
    func_09A440(0, 2, 3, 0, 0);
    if (D_001D391C) {
        func_09B868(1, 0, 1);
        func_09B988(1, 1);
        func_09BCE0(1);
        func_09BE90(1);
        func_09EC38(240, 0, 240, 272, 0xff0000, 0);
        func_09B988(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    D_001D3920 += 0.025f;
    matrix = D_002F8140;
    func_119D90(&work.rotation, angle);
    func_11AEE0(&matrix, &matrix, &work.rotation);
    matrix.m[12] = D_001D3908.x;
    matrix.m[14] = D_001D3908.z;
    matrix.m[13] = D_001D3908.y;
    Gum_LoadMatrix4(&matrix);

    func_084E78();
    func_082200(D_002F81C0, 0, 0, 0.033333335f);
    func_082440(D_002F81C0);
    func_032C50(player, player->body);
    func_084EC8();
    func_031F70(player, player->body, &matrix);

    texture = D_002076E0;
    if (D_001FD2A8->hidden == 0) {
        u32 i;

        player->flags &= ~0x0004000000000000UL;
        player->body->alpha = player->alpha;
        func_0350C0(1);
        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                func_032C10(player->parts[i], player);
                D_001D3928[i] = D_002076E0;
            }
        }
    } else {
        D_002F8180->alpha = 0;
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

    if (D_001D3940) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001D3941)
            Gum_Ortho(D_001D38E0[0], D_001D38E0[1], D_001D38E0[2], D_001D38E0[3], D_001D38E0[4], D_001D38E0[5]);
        Gum_StoreMatrix(&D_002F8100);
    }
    if (D_001D3942 && !D_001D3940) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001D38F8, D_001D38FC, D_001D3900, D_001D3904);
    }
    func_0859A0();

    {
        Texture *t = D_002F8184->mesh->texture;
        float size = D_002F7FD0;

        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_001C4C2C->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_09A318(t->scale_u, -t->scale_v);
    }
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_0815F0(D_002F8184->mesh, texture, 0, D_002F8180->alpha, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    Gum_MatrixMode(2);

    if (D_001FD2A8->hidden == 0) {
        int i;

        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                u32 id = D_001DC1F8[func_0002D8(i)];
                u32 j;

                for (j = 0; j < 8; j++) {
                    if (player->parts[i]->model->entries[j].id == id) {
                        float len;

                        Gum_LoadMatrix(&player->parts[i]->matrix);
                        len = sqrtf(player->parts[i]->matrix.m[8] * player->parts[i]->matrix.m[8]
                                   + player->parts[i]->matrix.m[9] * player->parts[i]->matrix.m[9]
                                   + player->parts[i]->matrix.m[10] * player->parts[i]->matrix.m[10]);
                        func_0815F0(player->parts[i]->model->entries[j].mesh, D_001D3928[i], 0, 0, 1, 0, 0.0f, 0.0f, 1.0f / len, 0, 0);
                        break;
                    }
                }
            }
        }
    }
    func_09EC38(0, 0, 1, 1, 0xff0000, 0);
    if (D_001D3940 || D_001D3942) {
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
