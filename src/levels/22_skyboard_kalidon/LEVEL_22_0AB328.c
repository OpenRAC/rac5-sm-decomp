/* RAC5 role
 * Symbol: func_0AB328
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
 * Evidence: D_00186D40 is the player record; its words at +0x5B8 are the six
 *   attached objects. func_02FA68 is called for each object and func_02EDC8
 *   places six parts from bones. D_001688F8 maps the result of func_0002D8 to
 *   a model id, and func_079768 draws a model with a light. What func_07A5B8
 *   and func_02FAA8 do to the pose is not described here.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0AB328; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0AB328 */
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

extern Preview *D_0027E734;
extern Object *D_0027E730;
extern char D_0027E740[];
extern Matrix D_0027E6F0;
extern Matrix D_0027E6B0;
extern Player D_00186D40;
extern Display *D_0015332C;
extern void *D_001913E0;
extern void *D_0015BEB0[6];
extern int D_001688F8[];
extern int D_0015BE64;
extern int D_0015BE68;
extern Placement D_0015BE80;
extern OrthoRange D_0015BE90;
extern float D_0015BE6C;
extern float D_0015BE70;
extern float D_0015BE74;
extern float D_0015BE78;
extern unsigned char D_0015BEA8;
extern float D_0015BEAC;
extern unsigned char D_0015BEC8;
extern unsigned char D_0015BEC9;
extern unsigned char D_0015BECA;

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
extern void func_07A378(void *animator, int a, int b, float dt);
extern void func_07CFF0(void);
extern void func_07A5B8(void *animator);
extern void func_02FAA8(Player *player, int animation);
extern void func_02EDC8(Player *player, int animation, Matrix *matrix);
extern void func_02FA68(Object *object, Player *player);
extern unsigned int func_0002D8(int index);
extern void func_07D040(void);
extern void func_08F238(int a);
extern void func_08F0F8(int a, int b);
extern void func_08F100(int a, int b);
extern void func_08F108(int a, int b);
extern void func_08EF88(int a);
extern void func_08F220(int a, int b, int c);
extern void func_08F240(int a, int b, int c, int d, int e);
extern void func_090600(int a, int b, int c);
extern void func_090720(int a, int b);
extern void func_090A78(int a);
extern void func_090C28(int a);
extern void func_0939D0(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_0FD030(Matrix *matrix, float angle);
extern void func_0FD6F8(Matrix *out, Matrix *a, Matrix *b);
extern void func_07D970(void);
extern void func_08F118(float a, float b);
extern void func_079768(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0AB328(float angle, float height)
{
    Player *player = &D_00186D40;
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    void *light;
    float zoom;
    float length;
    unsigned int i;
    unsigned int j;
    int k;

    if (D_0027E734 == 0)
        return;
    if (D_0015BE64 == 0 && D_0015BE68 == 0)
        return;
    func_08F238(0);
    func_08F0F8(1, 1);
    func_08F100(0, 1);
    func_08F108(0, 0);
    func_08EF88(9);
    func_08EF88(4);
    func_08EF88(0);
    func_08F220(6, 0, 0xFF);
    func_08F240(0, 2, 3, 0, 0);
    if (D_0015BEA8) {
        func_090600(1, 0, 1);
        func_090720(1, 1);
        func_090A78(1);
        func_090C28(1);
        func_0939D0(240, 0, 240, 272, 0xFF0000, 0);
        func_090720(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    D_0015BEAC += 0.02500000037252903f;
    model = D_0027E6F0;
    func_0FD030(&scratch.turn, angle);
    func_0FD6F8(&model, &model, &scratch.turn);
    model.position.x = D_0015BE80.x;
    model.position.z = D_0015BE80.z;
    if (height != 0.0f)
        model.position.y = height;
    else
        model.position.y = D_0015BE80.y;
    Gum_LoadMatrix(&model);
    func_07CFF0();
    func_07A378(D_0027E740, 0, 0, 0.03333333507180214f);
    func_07A5B8(D_0027E740);
    func_02FAA8(player, player->animation);
    func_07D040();
    func_02EDC8(player, player->animation, &model);
    light = D_001913E0;
    for (i = 0; i < 6; i++) {
        if (player->attached[i]) {
            func_02FA68(player->attached[i], player);
            D_0015BEB0[i] = D_001913E0;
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
    if (D_0015BEC8) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_0015BEC9)
            Gum_Ortho(D_0015BE90.left, D_0015BE90.right, D_0015BE90.bottom, D_0015BE90.top, D_0015BE90.near, D_0015BE90.far);
        Gum_StoreMatrix(&D_0027E6B0);
    }
    if (D_0015BECA && !D_0015BEC8) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_0015BE6C, D_0015BE70, D_0015BE74, D_0015BE78);
    }
    func_07D970();
    bounds = D_0027E734->model->bounds;
    zoom = 1.0f;
    if (D_0015BE80.scale != 0.0f)
        zoom = D_0015BE80.scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_0015332C->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_08F118(bounds->center, -bounds->height);
    length = sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_079768(D_0027E734->model, light, 0.0f, 0, D_0027E730->light_mask, 1, 0, 0.0f, 1.0f / length, 0, 0);
    Gum_MatrixMode(2);
    for (k = 0; k < 6; k++) {
        if (player->attached[k]) {
            int id = D_001688F8[func_0002D8(k)];

            for (j = 0; j < 8; j++) {
                if (player->attached[k]->table->entries[j].id == id) {
                    Gum_LoadObjectMatrix(&player->attached[k]->matrix);
                    length = sqrtf(player->attached[k]->matrix.forward.x * player->attached[k]->matrix.forward.x + player->attached[k]->matrix.forward.y * player->attached[k]->matrix.forward.y + player->attached[k]->matrix.forward.z * player->attached[k]->matrix.forward.z);
                    func_079768(player->attached[k]->table->entries[j].model, D_0015BEB0[k], 0.0f, 0, player->attached[k]->light_mask, 1, 0, 0.0f, 1.0f / length, 0, 0);
                    break;
                }
            }
        }
    }
    func_0939D0(0, 0, 1, 1, 0xFF0000, 0);
    if (D_0015BEC8 || D_0015BECA)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
