/* RAC5 role
 * Symbol: func_08D8C0
 * Name: DrawModelPreview
 * Kind: inferred
 * Subsystem: Multiplayer menu / Model preview
 * Confidence: medium
 * Behavior: Draws an animated model in a box of a menu page. It returns when
 *   the preview has no model entry or its id is 0. It sets the render state,
 *   clears the depth of the screen, loads the preview matrix and animates the
 *   model. For a hero preview it also poses the six armor parts of the player.
 *   It sets a camera from the two given points or from default points, an
 *   optional orthographic or perspective projection and a screen matrix for
 *   the box, then draws the model and the parts and restores the matrix
 *   stacks.
 * Evidence: The matrix stack imports LookAt, Ortho and Perspective set the
 *   camera, dlib_ms_screen_matrix builds the screen matrix from the box,
 *   func_02F5E8 places the six parts of the player D_0013BA10, and func_067598
 *   receives a mesh, a texture value and the inverse length of a matrix row.
 *   The names of the preview fields are not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x08D8C0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x08D8C0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    char pad00[8];
    float scaleU;
    float scaleV;
} Texture;

typedef struct {
    char pad00[0x1C];
    Texture *texture;
} Mesh;

typedef struct {
    char pad00[4];
    Mesh *mesh;
    char pad08[0x18];
    int id;
} Entry;

typedef struct {
    char pad00[4];
    Entry *entries;
} Model;

typedef struct {
    Matrix matrix;
    Model *model;
} Body;

typedef struct {
    char pad000[0x59C];
    Body *body;
    char pad5A0[0x18];
    Body *parts[6];
} Player;

typedef struct {
    char pad00[0xC];
    int pose;
    char pad10[0x4C];
    Matrix matrix;
    char pad9C[4];
    int palette;
    char padA4[4];
    unsigned char isHero;
    char padA9;
    unsigned short alpha;
    Entry *entry;
} Preview;

extern struct {
    int palette;
} D_00106AE4;
extern float D_0010CA50[];
extern float D_0010CA68;
extern float D_0010CA6C;
extern float D_0010CA70;
extern float D_0010CA74;
extern Vec3 D_0010CA78;
extern Vec3 D_0010CA88;
extern int D_0010CA98[];
extern unsigned char D_0010CAB0;
extern unsigned char D_0010CAB1;
extern unsigned char D_0010CAB2;
extern Player D_0013BA10;
extern int D_001454E0;
extern Matrix D_00199BC0;

extern float sqrtf(float x);
extern void func_02F5E8(Player *player, Body *body, Matrix *matrix);
extern void func_030270(Body *part, Player *player);
extern void func_067598(Mesh *mesh, int texture, int pose, int alpha, int a, int b, float u, float v, float scale, int c, int d);
extern void func_0681A8(Preview *preview, void *a, void *b, float step);
extern void func_0683E8(Preview *preview);
extern void func_06AE28(void);
extern void func_06AE78(void);
extern void func_06B7A8(void);
extern void func_07A2C8(int);
extern void func_07A440(int, int);
extern void func_07A448(int, int);
extern void func_07A450(int, int);
extern void func_07A460(float u, float v);
extern void func_07A568(int, int, int);
extern void func_07A580(int);
extern void func_07A588(int, int, int, int, int);
extern void func_07B948(int, int, int);
extern void func_07BA68(int, int);
extern void func_07BDC0(int);
extern void func_07BF70(int);
extern void func_07EC28(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_081E90(void);
extern void func_081F10(int *box);

extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_PushMatrix(void) __asm__("PushMatrix__Q34scee3Psp3Gumv");
extern void Gum_PopMatrix(void) __asm__("PopMatrix__Q34scee3Psp3Gumv");
extern void Gum_LoadIdentity(void) __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void Gum_LoadMatrix4(const Matrix *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_LoadMatrix(const Matrix *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void Gum_LookAt(const Vec3 *eye, const Vec3 *at, const Vec3 *up) __asm__("LookAt__Q34scee3Psp3GumPC14ScePspFVector3N21");
extern void Gum_Ortho(float, float, float, float, float, float) __asm__("Ortho__Q34scee3Psp3Gumffffff");
extern void Gum_Perspective(float, float, float, float) __asm__("Perspective__Q34scee3Psp3Gumffff");
extern void dlib_ms_screen_matrix(Matrix *m, int x, int y, int w, int h, int far, int near) __asm__("dlib_ms_screen_matrix__FPfiiiiii");

/* View vectors and screen box that the steps of the drawing build one after the other. */
typedef union {
    struct {
        Vec3 eye;
        int pad0C;
        Vec3 at;
        int pad1C;
        Vec3 up;
    } view;
    int box[4];
} PreviewWork;

void func_08D8C0(Preview *preview, int *rect, const Vec3 *eye, const Vec3 *at)
{
    PreviewWork work;
    Player *player = &D_0013BA10;
    int texture;
    float length;

    if (eye == 0)
        eye = &D_0010CA78;
    if (at == 0)
        at = &D_0010CA88;
    if (preview->entry == 0 || preview->entry->id == 0)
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
    func_07B948(1, 0, 1);
    func_07BA68(1, 1);
    func_07BDC0(1);
    func_07BF70(1);
    func_07EC28(0, 0, 480, 272, 0xFF0000, 0);
    func_07BA68(1, 2);
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    Gum_LoadMatrix4(&preview->matrix);
    Gum_UpdateMatrix();
    func_06AE28();
    func_0681A8(preview, 0, 0, 0.033333335f);
    func_0683E8(preview);
    func_06AE78();
    if (preview->isHero)
        func_02F5E8(player, player->body, &preview->matrix);
    texture = D_001454E0;
    if (preview->isHero) {
        unsigned int i;

        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                func_030270(player->parts[i], player);
                D_0010CA98[i] = D_001454E0;
            }
        }
    }
    Gum_MatrixMode(1);
    Gum_PushMatrix();
    Gum_LoadIdentity();
    work.view.eye = *eye;
    work.view.at = *at;
    work.view.up.x = 0.0f;
    work.view.up.y = 1.0f;
    work.view.up.z = 0.0f;
    Gum_LookAt(&work.view.eye, &work.view.at, &work.view.up);
    if (D_0010CAB0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_0010CAB1)
            Gum_Ortho(D_0010CA50[0], D_0010CA50[1], D_0010CA50[2], D_0010CA50[3], D_0010CA50[4], D_0010CA50[5]);
    }
    if (D_0010CAB2 && !D_0010CAB0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_0010CA68, D_0010CA6C, D_0010CA70, D_0010CA74);
    }
    work.box[0] = rect[0] + 16.0f;
    work.box[2] = rect[2] + 16.0f;
    work.box[1] = rect[1] + 72.0f;
    work.box[3] = rect[3] + 72.0f;
    dlib_ms_screen_matrix(&D_00199BC0, work.box[0], work.box[1], work.box[2] - work.box[0], work.box[1] - work.box[3], 0xFFFFFF, 0);
    Gum_MatrixMode(4);
    Gum_PushMatrix();
    Gum_LoadMatrix4(&D_00199BC0);
    func_06B7A8();
    func_07A460(preview->entry->mesh->texture->scaleU, -preview->entry->mesh->texture->scaleV);
    if (rect)
        func_081F10(rect);
    D_00106AE4.palette = preview->palette;
    length = sqrtf(preview->matrix.m[8] * preview->matrix.m[8] + preview->matrix.m[9] * preview->matrix.m[9] + preview->matrix.m[10] * preview->matrix.m[10]);
    func_067598(preview->entry->mesh, texture, preview->pose, preview->alpha, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    Gum_MatrixMode(2);
    if (preview->isHero) {
        unsigned int i;

        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                float size;

                Gum_LoadMatrix(&player->parts[i]->matrix);
                size = sqrtf(player->parts[i]->matrix.m[8] * player->parts[i]->matrix.m[8]
                             + player->parts[i]->matrix.m[9] * player->parts[i]->matrix.m[9]
                             + player->parts[i]->matrix.m[10] * player->parts[i]->matrix.m[10]);
                func_067598(player->parts[i]->model->entries->mesh, D_0010CA98[i], 0, 0, 1, 0, 0.0f, 0.0f, 1.0f / size, 0, 0);
            }
        }
    }
    if (D_0010CAB0 || D_0010CAB2) {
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
    Gum_MatrixMode(4);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
    if (rect)
        func_081E90();
}
