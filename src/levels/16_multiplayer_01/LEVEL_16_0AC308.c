/* RAC5 role
 * Symbol: func_0AC308
 * Name: DrawPlayerPreview
 * Kind: descriptive
 * Subsystem: Menu / Model preview
 * Confidence: medium
 * Behavior: Draws the player model on a menu page, turned by the first
 *   parameter and, unless the second is 0, raised to that height. It poses the
 *   animation, refreshes the six attached objects and remembers the light of
 *   each. After setting the camera, the projection and a uniform scale it
 *   draws the main model, then for every attached object the entry of its
 *   model table whose id matches a value looked up for that place, with the
 *   light stored before. The matrices are restored at the end.
 * Evidence: D_001E4090 is the player record; its words at +0x5B8 are the six
 *   attached objects. func_035E88 is called for each object and func_035200
 *   places six parts from bones. D_001C03F8 maps the result of func_0002D8 to
 *   a model id, and func_079928 draws a model with a light. What func_07A778
 *   and func_035EC8 do to the pose is not described here.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0AC308; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0AC308 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad00[8];
    float center;
    float height;
} Bounds;

typedef struct {
    char pad00[0x1C];
    Bounds *bounds;
} Model;

typedef struct {
    int pad00;
    Model *model;
} Preview;

typedef struct {
    int pad00;
    Model *model;
    char pad08[0x18];
    int id;
    char pad24[0x10];
} ModelEntry;

typedef struct {
    int pad00;
    ModelEntry *entries;
} ModelTable;

typedef struct {
    Matrix matrix;
    ModelTable *table;
    char pad44[0x74 - 0x44];
    unsigned short light_mask;
} Object;

typedef struct {
    char pad00[0x59C];
    int animation;
    char pad5A0[0x5B8 - 0x5A0];
    Object *attached[6];
} Player;

typedef struct {
    char pad00[0x20];
    int widescreen;
} Display;

typedef struct {
    float x, y, z, scale;
} Placement;

typedef struct {
    float left, right, bottom, top, near, far;
} OrthoRange;

typedef union {
    Matrix turn;
    struct {
        Vec4 eye;
        Vec4 target;
        Vec4 up;
    } view;
    Vec3 scale;
} Scratch;

extern Preview *D_00276AB4;
extern Object *D_00276AB0;
extern char D_00276AC0[];
extern Matrix D_00276A70;
extern Matrix D_00276A30;
extern Player D_001E4090;
extern Display *D_001A1AB4;
extern void *D_001F1C60;
extern void *D_001AABB0[6];
extern int D_001C03F8[];
extern int D_001AAB64;
extern int D_001AAB68;
extern Placement D_001AAB80;
extern OrthoRange D_001AAB90;
extern float D_001AAB6C;
extern float D_001AAB70;
extern float D_001AAB74;
extern float D_001AAB78;
extern unsigned char D_001AABA8;
extern float D_001AABAC;
extern unsigned char D_001AABC8;
extern unsigned char D_001AABC9;
extern unsigned char D_001AABCA;

extern float sqrtf(float x);
extern void *memset(void *p, int c, unsigned int n);
extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_PushMatrix(void) __asm__("PushMatrix__Q34scee3Psp3Gumv");
extern void Gum_PopMatrix(void) __asm__("PopMatrix__Q34scee3Psp3Gumv");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void Gum_LoadIdentity(void) __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void Gum_LoadMatrix(Matrix *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_LoadObjectMatrix(Matrix *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4");
extern void Gum_StoreMatrix(Matrix *m) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void Gum_LookAt(Vec4 *eye, Vec4 *target, Vec4 *up) __asm__("LookAt__Q34scee3Psp3GumPC14ScePspFVector3N21");
extern void Gum_Ortho(float left, float right, float bottom, float top, float near, float far) __asm__("Ortho__Q34scee3Psp3Gumffffff");
extern void Gum_Perspective(float fovy, float aspect, float near, float far) __asm__("Perspective__Q34scee3Psp3Gumffff");
extern void Gum_Scale(Vec3 *v) __asm__("Scale__Q34scee3Psp3GumPC14ScePspFVector3");
extern void func_07A538(void *animator, int a, int b, float dt);
extern void func_07D1B8(void);
extern void func_07A778(void *animator);
extern void func_035EC8(Player *player, int animation);
extern void func_035200(Player *player, int animation, Matrix *matrix);
extern void func_035E88(Object *object, Player *player);
extern unsigned int func_0002D8(int index);
extern void func_07D208(void);
extern void func_08FE88(int a);
extern void func_08FD48(int a, int b);
extern void func_08FD50(int a, int b);
extern void func_08FD58(int a, int b);
extern void func_08FBC8(int a);
extern void func_08FE70(int a, int b, int c);
extern void func_08FE90(int a, int b, int c, int d, int e);
extern void func_091250(int a, int b, int c);
extern void func_091370(int a, int b);
extern void func_0916C8(int a);
extern void func_091878(int a);
extern void func_094530(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_1036B0(Matrix *matrix, float angle);
extern void func_103D78(Matrix *out, Matrix *a, Matrix *b);
extern void func_07DB70(void);
extern void func_08FD68(float a, float b);
extern void func_079928(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0AC308(float angle, float height)
{
    Player *player = &D_001E4090;
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    void *light;
    float zoom;
    float length;
    unsigned int i;
    unsigned int j;
    int k;

    if (D_00276AB4 == 0)
        return;
    if (D_001AAB64 == 0 && D_001AAB68 == 0)
        return;
    func_08FE88(0);
    func_08FD48(1, 1);
    func_08FD50(0, 1);
    func_08FD58(0, 0);
    func_08FBC8(9);
    func_08FBC8(4);
    func_08FBC8(0);
    func_08FE70(6, 0, 0xFF);
    func_08FE90(0, 2, 3, 0, 0);
    if (D_001AABA8) {
        func_091250(1, 0, 1);
        func_091370(1, 1);
        func_0916C8(1);
        func_091878(1);
        func_094530(240, 0, 240, 272, 0xFF0000, 0);
        func_091370(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    D_001AABAC += 0.02500000037252903f;
    model = D_00276A70;
    func_1036B0(&scratch.turn, angle);
    func_103D78(&model, &model, &scratch.turn);
    model.position.x = D_001AAB80.x;
    model.position.z = D_001AAB80.z;
    if (height != 0.0f)
        model.position.y = height;
    else
        model.position.y = D_001AAB80.y;
    Gum_LoadMatrix(&model);
    func_07D1B8();
    func_07A538(D_00276AC0, 0, 0, 0.03333333507180214f);
    func_07A778(D_00276AC0);
    func_035EC8(player, player->animation);
    func_07D208();
    func_035200(player, player->animation, &model);
    light = D_001F1C60;
    for (i = 0; i < 6; i++) {
        if (player->attached[i]) {
            func_035E88(player->attached[i], player);
            D_001AABB0[i] = D_001F1C60;
        }
    }
    Gum_MatrixMode(1);
    Gum_PushMatrix();
    Gum_LoadIdentity();
    scratch.view.eye.x = 0.0f;
    scratch.view.eye.y = 0.0f;
    scratch.view.eye.z = 4.0f;
    scratch.view.target.x = 0.0f;
    scratch.view.target.y = 0.0f;
    scratch.view.target.z = 0.0f;
    scratch.view.up.x = 0.0f;
    scratch.view.up.y = 1.0f;
    scratch.view.up.z = 0.0f;
    Gum_LookAt(&scratch.view.eye, &scratch.view.target, &scratch.view.up);
    if (D_001AABC8) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001AABC9)
            Gum_Ortho(D_001AAB90.left, D_001AAB90.right, D_001AAB90.bottom, D_001AAB90.top, D_001AAB90.near, D_001AAB90.far);
        Gum_StoreMatrix(&D_00276A30);
    }
    if (D_001AABCA && !D_001AABC8) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001AAB6C, D_001AAB70, D_001AAB74, D_001AAB78);
    }
    func_07DB70();
    bounds = D_00276AB4->model->bounds;
    zoom = 1.0f;
    if (D_001AAB80.scale != 0.0f)
        zoom = D_001AAB80.scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_001A1AB4->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_08FD68(bounds->center, -bounds->height);
    length = sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_079928(D_00276AB4->model, light, 0.0f, 0, D_00276AB0->light_mask, 1, 0, 0.0f, 1.0f / length, 0, 0);
    Gum_MatrixMode(2);
    for (k = 0; k < 6; k++) {
        if (player->attached[k]) {
            int id = D_001C03F8[func_0002D8(k)];

            for (j = 0; j < 8; j++) {
                if (player->attached[k]->table->entries[j].id == id) {
                    Gum_LoadObjectMatrix(&player->attached[k]->matrix);
                    length = sqrtf(player->attached[k]->matrix.forward.x * player->attached[k]->matrix.forward.x + player->attached[k]->matrix.forward.y * player->attached[k]->matrix.forward.y + player->attached[k]->matrix.forward.z * player->attached[k]->matrix.forward.z);
                    func_079928(player->attached[k]->table->entries[j].model, D_001AABB0[k], 0.0f, 0, player->attached[k]->light_mask, 1, 0, 0.0f, 1.0f / length, 0, 0);
                    break;
                }
            }
        }
    }
    func_094530(0, 0, 1, 1, 0xFF0000, 0);
    if (D_001AABC8 || D_001AABCA)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
