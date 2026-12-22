/* RAC5 role
 * Symbol: func_0B6740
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
 * Evidence: D_00201040 is the player record; its words at +0x5B8 are the six
 *   attached objects. func_032C10 is called for each object and func_031F70
 *   places six parts from bones. D_001DC1F8 maps the result of func_0002D8 to
 *   a model id, and func_0815F0 draws a model with a light. What func_082440
 *   and func_032C50 do to the pose is not described here.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0B6740; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0B6740 */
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

extern Preview *D_002F4A34;
extern Object *D_002F4A30;
extern char D_002F4A40[];
extern Matrix D_002F49F0;
extern Matrix D_002F49B0;
extern Player D_00201040;
extern Display *D_001C4C2C;
extern void *D_002076E0;
extern void *D_001CD7B0[6];
extern int D_001DC1F8[];
extern int D_001CD764;
extern int D_001CD768;
extern Placement D_001CD780;
extern OrthoRange D_001CD790;
extern float D_001CD76C;
extern float D_001CD770;
extern float D_001CD774;
extern float D_001CD778;
extern unsigned char D_001CD7A8;
extern float D_001CD7AC;
extern unsigned char D_001CD7C8;
extern unsigned char D_001CD7C9;
extern unsigned char D_001CD7CA;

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
extern void func_082200(void *animator, int a, int b, float dt);
extern void func_084E78(void);
extern void func_082440(void *animator);
extern void func_032C50(Player *player, int animation);
extern void func_031F70(Player *player, int animation, Matrix *matrix);
extern void func_032C10(Object *object, Player *player);
extern unsigned int func_0002D8(int index);
extern void func_084EC8(void);
extern void func_09A438(int a);
extern void func_09A2F8(int a, int b);
extern void func_09A300(int a, int b);
extern void func_09A308(int a, int b);
extern void func_09A188(int a);
extern void func_09A420(int a, int b, int c);
extern void func_09A440(int a, int b, int c, int d, int e);
extern void func_09B868(int a, int b, int c);
extern void func_09B988(int a, int b);
extern void func_09BCE0(int a);
extern void func_09BE90(int a);
extern void func_09EC38(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_119D90(Matrix *matrix, float angle);
extern void func_11AEE0(Matrix *out, Matrix *a, Matrix *b);
extern void func_0859A0(void);
extern void func_09A318(float a, float b);
extern void func_0815F0(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0B6740(float angle, float height)
{
    Player *player = &D_00201040;
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    void *light;
    float zoom;
    float length;
    unsigned int i;
    unsigned int j;
    int k;

    if (D_002F4A34 == 0)
        return;
    if (D_001CD764 == 0 && D_001CD768 == 0)
        return;
    func_09A438(0);
    func_09A2F8(1, 1);
    func_09A300(0, 1);
    func_09A308(0, 0);
    func_09A188(9);
    func_09A188(4);
    func_09A188(0);
    func_09A420(6, 0, 0xFF);
    func_09A440(0, 2, 3, 0, 0);
    if (D_001CD7A8) {
        func_09B868(1, 0, 1);
        func_09B988(1, 1);
        func_09BCE0(1);
        func_09BE90(1);
        func_09EC38(240, 0, 240, 272, 0xFF0000, 0);
        func_09B988(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    D_001CD7AC += 0.02500000037252903f;
    model = D_002F49F0;
    func_119D90(&scratch.turn, angle);
    func_11AEE0(&model, &model, &scratch.turn);
    model.position.x = D_001CD780.x;
    model.position.z = D_001CD780.z;
    if (height != 0.0f)
        model.position.y = height;
    else
        model.position.y = D_001CD780.y;
    Gum_LoadMatrix(&model);
    func_084E78();
    func_082200(D_002F4A40, 0, 0, 0.03333333507180214f);
    func_082440(D_002F4A40);
    func_032C50(player, player->animation);
    func_084EC8();
    func_031F70(player, player->animation, &model);
    light = D_002076E0;
    for (i = 0; i < 6; i++) {
        if (player->attached[i]) {
            func_032C10(player->attached[i], player);
            D_001CD7B0[i] = D_002076E0;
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
    if (D_001CD7C8) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001CD7C9)
            Gum_Ortho(D_001CD790.left, D_001CD790.right, D_001CD790.bottom, D_001CD790.top, D_001CD790.near, D_001CD790.far);
        Gum_StoreMatrix(&D_002F49B0);
    }
    if (D_001CD7CA && !D_001CD7C8) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001CD76C, D_001CD770, D_001CD774, D_001CD778);
    }
    func_0859A0();
    bounds = D_002F4A34->model->bounds;
    zoom = 1.0f;
    if (D_001CD780.scale != 0.0f)
        zoom = D_001CD780.scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_001C4C2C->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_09A318(bounds->center, -bounds->height);
    length = sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_0815F0(D_002F4A34->model, light, 0.0f, 0, D_002F4A30->light_mask, 1, 0, 0.0f, 1.0f / length, 0, 0);
    Gum_MatrixMode(2);
    for (k = 0; k < 6; k++) {
        if (player->attached[k]) {
            int id = D_001DC1F8[func_0002D8(k)];

            for (j = 0; j < 8; j++) {
                if (player->attached[k]->table->entries[j].id == id) {
                    Gum_LoadObjectMatrix(&player->attached[k]->matrix);
                    length = sqrtf(player->attached[k]->matrix.forward.x * player->attached[k]->matrix.forward.x + player->attached[k]->matrix.forward.y * player->attached[k]->matrix.forward.y + player->attached[k]->matrix.forward.z * player->attached[k]->matrix.forward.z);
                    func_0815F0(player->attached[k]->table->entries[j].model, D_001CD7B0[k], 0.0f, 0, player->attached[k]->light_mask, 1, 0, 0.0f, 1.0f / length, 0, 0);
                    break;
                }
            }
        }
    }
    func_09EC38(0, 0, 1, 1, 0xFF0000, 0);
    if (D_001CD7C8 || D_001CD7CA)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
