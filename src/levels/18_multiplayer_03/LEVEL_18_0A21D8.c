/* RAC5 role
 * Symbol: func_0A21D8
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
 *   func_033AD0 places the six parts of the player D_001E4410, and func_0792A8
 *   receives a mesh, a texture value and the inverse length of a matrix row.
 *   The names of the preview fields are not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0A21D8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0A21D8 */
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
} D_001A5884;
extern float D_001AB7F0[];
extern float D_001AB808;
extern float D_001AB80C;
extern float D_001AB810;
extern float D_001AB814;
extern Vec3 D_001AB818;
extern Vec3 D_001AB828;
extern int D_001AB838[];
extern unsigned char D_001AB850;
extern unsigned char D_001AB851;
extern unsigned char D_001AB852;
extern Player D_001E4410;
extern int D_001F1FE0;
extern Matrix D_00276700;

extern float sqrtf(float x);
extern void func_033AD0(Player *player, Body *body, Matrix *matrix);
extern void func_034758(Body *part, Player *player);
extern void func_0792A8(Mesh *mesh, int texture, int pose, int alpha, int a, int b, float u, float v, float scale, int c, int d);
extern void func_079EB8(Preview *preview, void *a, void *b, float step);
extern void func_07A0F8(Preview *preview);
extern void func_07CB38(void);
extern void func_07CB88(void);
extern void func_07D4B8(void);
extern void func_08EBE0(int);
extern void func_08ED58(int, int);
extern void func_08ED60(int, int);
extern void func_08ED68(int, int);
extern void func_08ED78(float u, float v);
extern void func_08EE80(int, int, int);
extern void func_08EE98(int);
extern void func_08EEA0(int, int, int, int, int);
extern void func_090260(int, int, int);
extern void func_090380(int, int);
extern void func_0906D8(int);
extern void func_090888(int);
extern void func_093540(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_0967A8(void);
extern void func_096828(int *box);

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

void func_0A21D8(Preview *preview, int *rect, const Vec3 *eye, const Vec3 *at)
{
    PreviewWork work;
    Player *player = &D_001E4410;
    int texture;
    float length;

    if (eye == 0)
        eye = &D_001AB818;
    if (at == 0)
        at = &D_001AB828;
    if (preview->entry == 0 || preview->entry->id == 0)
        return;

    func_08EE98(0);
    func_08ED58(1, 1);
    func_08ED60(0, 1);
    func_08ED68(0, 0);
    func_08EBE0(9);
    func_08EBE0(4);
    func_08EBE0(0);
    func_08EE80(6, 0, 255);
    func_08EEA0(0, 2, 3, 0, 0);
    func_090260(1, 0, 1);
    func_090380(1, 1);
    func_0906D8(1);
    func_090888(1);
    func_093540(0, 0, 480, 272, 0xFF0000, 0);
    func_090380(1, 2);
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    Gum_LoadMatrix4(&preview->matrix);
    Gum_UpdateMatrix();
    func_07CB38();
    func_079EB8(preview, 0, 0, 0.033333335f);
    func_07A0F8(preview);
    func_07CB88();
    if (preview->isHero)
        func_033AD0(player, player->body, &preview->matrix);
    texture = D_001F1FE0;
    if (preview->isHero) {
        unsigned int i;

        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                func_034758(player->parts[i], player);
                D_001AB838[i] = D_001F1FE0;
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
    if (D_001AB850) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001AB851)
            Gum_Ortho(D_001AB7F0[0], D_001AB7F0[1], D_001AB7F0[2], D_001AB7F0[3], D_001AB7F0[4], D_001AB7F0[5]);
    }
    if (D_001AB852 && !D_001AB850) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001AB808, D_001AB80C, D_001AB810, D_001AB814);
    }
    work.box[0] = rect[0] + 16.0f;
    work.box[2] = rect[2] + 16.0f;
    work.box[1] = rect[1] + 72.0f;
    work.box[3] = rect[3] + 72.0f;
    dlib_ms_screen_matrix(&D_00276700, work.box[0], work.box[1], work.box[2] - work.box[0], work.box[1] - work.box[3], 0xFFFFFF, 0);
    Gum_MatrixMode(4);
    Gum_PushMatrix();
    Gum_LoadMatrix4(&D_00276700);
    func_07D4B8();
    func_08ED78(preview->entry->mesh->texture->scaleU, -preview->entry->mesh->texture->scaleV);
    if (rect)
        func_096828(rect);
    D_001A5884.palette = preview->palette;
    length = sqrtf(preview->matrix.m[8] * preview->matrix.m[8] + preview->matrix.m[9] * preview->matrix.m[9] + preview->matrix.m[10] * preview->matrix.m[10]);
    func_0792A8(preview->entry->mesh, texture, preview->pose, preview->alpha, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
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
                func_0792A8(player->parts[i]->model->entries->mesh, D_001AB838[i], 0, 0, 1, 0, 0.0f, 0.0f, 1.0f / size, 0, 0);
            }
        }
    }
    if (D_001AB850 || D_001AB852) {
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
        func_0967A8();
}
