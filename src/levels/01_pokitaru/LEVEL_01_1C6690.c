/* RAC5 role
 * Symbol: func_1C6690
 * Name: DrawModelField
 * Kind: descriptive
 * Subsystem: Rendering / Scenery
 * Confidence: medium
 * Behavior: Draws a field of six by six copies of the actor's model on a
 *   grid around the player. It finds the grid cell of the player, sets the
 *   drawing states, sends three light directions, the light colors and three
 *   constant vectors to the vector unit, shifts the texture with time, and
 *   then for every cell inside the view builds a scaled matrix at the cell and
 *   queues the geometry blocks of the first part near the player or of the
 *   second part further away. The height scale follows a sine of the time.
 * Evidence: The cell is floor(position / (100 * 0.7) + 0.5) of the player
 *   record D_00235140, the loops run from three cells before to two after, the
 *   test is a squared cell distance above 2, and func_07B3A8 is the accepted
 *   test of a sphere against the view planes. The light packets are the ones
 *   of the accepted LEVEL_01:0x07F2C0. The kind of model is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1C6690; one complete USA placement
 */

/* LEVEL_01.REL:0x1C6690 */
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix;

typedef struct Tag {
    int word[4];
} Tag;

typedef struct DisplayList {
    int pad00;
    char *next;
    char *tag;
} DisplayList;

typedef struct DisplayDouble {
    char pad00[0x54];
    DisplayList *list;
} DisplayDouble;

typedef struct Block {
    int pad00;
    unsigned int bytes;
    void *data;
} Block;

typedef struct Part {
    char pad00[4];
    float scale;
    char pad08[4];
    unsigned int count;
    Block *blocks;
    char pad14[0x10];
} Part;

typedef struct PartTable {
    char pad00[8];
    Part parts[1];
} PartTable;

typedef struct Mesh {
    char pad00[0xC];
    void *materials;
    char pad10[0xC];
    PartTable *table;
} Mesh;

typedef struct Model {
    int pad00;
    Mesh *mesh;
    char pad08[0x2C];
} Model;

typedef struct Asset {
    int pad00;
    Model *models;
} Asset;

typedef struct FieldState {
    float height;
    float speed;
} FieldState;

typedef struct Actor {
    char pad00[0x30];
    Vec3 position;
    int pad3C;
    Asset *asset;
    unsigned char model;
    char pad45[0xF];
    FieldState *state;
} Actor;

extern DisplayDouble db_dlist;
extern Tag g_cntTag;
extern Actor D_00235140;
extern float D_00208F7C;
extern float D_00208F80;
extern float D_00208F84;
extern float D_00208F88;
extern float D_00208F90;
extern float D_00208F94;
extern float D_00208F98;
extern float D_00208F9C;
extern const Matrix D_00217DC0;
extern const Vec3 D_00229D90;
extern const Vec3 D_00229DA0;
extern const Vec3 D_00229DB0;
extern const Vec4 D_00229DC0;
extern const Vec4 D_00229DD0;

extern float sinf(float angle);
extern float cosf(float angle);
extern float floorf(float value);
extern float fmodf(float value, float divisor);
extern float sqrtf(float value);
extern void *memset(void *p, int c, unsigned int n);
extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_PushMatrix(void) __asm__("PushMatrix__Q34scee3Psp3Gumv");
extern void Gum_PopMatrix(void) __asm__("PopMatrix__Q34scee3Psp3Gumv");
extern void Gum_LoadMatrix(const Matrix *matrix) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_Scale(const Vec3 *scale) __asm__("Scale__Q34scee3Psp3GumPC14ScePspFVector3");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void Gum_DirtyAllMatrices(void) __asm__("DirtyAllMatricies__Q34scee3Psp3Gumv");
extern void List_AddWords(DisplayList *list, int address, const void *data, int count) __asm__("dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai");
extern void List_AddReference(DisplayList *list, void *data, int count) __asm__("dlib_displist_add_ref__FP13DLIB_DISPLISTP6QWdatai");
extern void List_SetClamp(DisplayList *list, int u, int v) __asm__("dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1");
extern void func_0A0908(int state);
extern void func_0A0928(int state);
extern void func_0A0A20(unsigned int color);
extern void func_0A0A68(unsigned int color);
extern void func_0A0A70(int value);
extern void func_0A0A80(int mode, int reference);
extern void func_0A0A88(int enable, int value);
extern void func_0A0A90(int enable, int value);
extern void func_0A0AA0(float u, float v);
extern void func_0A0B78(float u, float v);
extern void func_0A0AC0(void);
extern void func_0A0BC8(int mode, int source, int destination, int fix_source, int fix_destination);
extern void func_0A1C30(void);
extern int func_0A1D08(int program);
extern int func_07B3A8(const Vec4 *sphere);
extern int func_0941B0(void *materials, int index, int frame, int upload_color);
extern void func_126598(Vec4 *right, Vec4 *up, Vec4 *front, float x, float y, float z);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ void SendVector(DisplayList *list, unsigned int command, const Vec4 *v)
{
    *(Tag *)list->tag = g_cntTag;
    *(u128 *)list->next = 0;
    ((unsigned int *)list->next)[3] = command;
    *(u128 *)(list->next + 0x10) = *(const u128 *)v;
    *(unsigned short *)list->tag = 2;
    list->next += 0x20;
    list->tag = list->next;
    list->next += 0x10;
}

static __inline__ void SetPosition(Vec4 *position, Matrix *m, float x, float y, float z, float w)
{
    position->x = x;
    position->y = y;
    position->z = z;
    m->front.w = 0.0f;
    m->up.w = 0.0f;
    m->right.w = 0.0f;
    position->w = w;
}

static __inline__ void SetScale(Matrix *m, float x, float y, float z)
{
    func_126598(&m->right, &m->up, &m->front, x, y, z);
}

static __inline__ int IsFar(int distance)
{
    int near = 2;

    return distance > near;
}

static __inline__ void Move(Vec4 *v, const Vec3 *delta)
{
    v->x += delta->x;
    v->y += delta->y;
    v->z += delta->z;
}

static __inline__ void ClearVec4(Vec4 *v)
{
    memset(v, 0, sizeof(*v));
}

void func_1C6690(Actor *actor)
{
    FieldState *state = actor->state;
    DisplayDouble *lists;
    Vec3 scale;
    Vec4 sphere;
    Matrix directions;
    Matrix colors;
    Vec3 first;
    Vec3 second;
    Vec3 third;
    Vec4 ambient;
    Vec4 white;
    Vec4 color;
    Vec3 size;
    Mesh *mesh;
    Actor *hero;

    scale.z = scale.x = D_00208F80 + 0.0001f;
    scale.y = (sinf(D_00208F84 * state->speed) * 0.5f + 1.0f) * state->height;
    mesh = actor->asset->models[actor->model].mesh;
    if (mesh != 0) {
        hero = &D_00235140;
        if (hero != 0) {
            int x;
            int column = (int)floorf(hero->position.x / (D_00208F7C * D_00208F80) + 0.5f);
            int row = (int)floorf(hero->position.z / (D_00208F7C * D_00208F80) + 0.5f);
            float half = D_00208F7C * 0.5f * D_00208F80;
            float u;
            float v;
            DisplayList *list;
            PartTable *table;

            sphere.w = Sqrt(2.0f * half * half);
            func_0A0908(9);
            func_0A0A80(1, 1);
            func_0A0A88(0, 1);
            func_0A0A90(0, 0);
            func_0A0908(4);
            func_0A0908(0);
            func_0A0908(1);
            func_0A0A20(0xFFFFFFFF);
            func_0A0A68(0xFFCFCFCF);
            func_0A0A70(0);
            directions = D_00217DC0;
            colors = D_00217DC0;
            first = D_00229D90;
            second = D_00229DA0;
            third = D_00229DB0;
            directions.right.x = first.x;
            directions.up.x = first.y;
            directions.front.x = first.z;
            directions.right.y = second.x;
            directions.up.y = second.y;
            directions.front.y = second.z;
            directions.right.z = third.x;
            directions.up.z = third.y;
            directions.front.z = third.z;
            colors.right.x = 0.0f;
            colors.right.y = 0.0f;
            colors.right.z = 0.0f;
            colors.right.w = 0.0f;
            colors.up.x = 0.0f;
            colors.up.y = 0.0f;
            colors.up.z = 0.0f;
            colors.up.w = 0.0f;
            colors.front.x = 0.0f;
            colors.front.y = 0.0f;
            colors.front.z = 0.0f;
            colors.front.w = 0.0f;
            colors.position.x = 128.0f;
            colors.position.y = 128.0f;
            colors.position.z = 128.0f;
            colors.position.w = 64.0f;
            lists = &db_dlist;
            list = lists->list;
            List_AddWords(list, 0x15, &directions, 3);
            List_AddWords(list, 0x18, &colors, 4);
            ClearVec4(&ambient);
            ambient.w = 1.0f;
            white = D_00229DC0;
            color = D_00229DD0;
            SendVector(list, 0x6C01001C, &ambient);
            SendVector(list, 0x6C01001D, &white);
            SendVector(list, 0x6C01001B, &color);
            func_0A0928(10);
            func_0A0BC8(0, 2, 3, 0, 0);
            u = fmodf(D_00208F84 / 10.0f / D_00208F90 + cosf(D_00208F84 / 10.0f / D_00208F94), 1.0f);
            v = fmodf(D_00208F84 / 10.0f / D_00208F98 + sinf(D_00208F84 / 10.0f / D_00208F9C), 1.0f);
            func_0941B0(mesh->materials, 0, 1, 0);
            Gum_MatrixMode(2);
            Gum_PushMatrix();
            table = mesh->table;
            size.x = table->parts[0].scale * 0.01f;
            size.y = table->parts[0].scale * 0.01f;
            size.z = table->parts[0].scale * 0.01f;
            func_0A0AA0(1.0f, 1.0f);
            func_0A0B78(u, v);
            func_0A0AC0();
            List_SetClamp(lists->list, 0, 0);
            Gum_DirtyAllMatrices();
            for (x = column - 3; x < column + 3; x++) {
                int z;

                for (z = row - 3; z < row + 3; z++) {
                    Vec3 place;
                    Matrix matrix;
                    int distance;
                    unsigned int level;

                    place.x = D_00208F80 * D_00208F7C * ((float)x + cosf(D_00208F88 / 40.0f) * 0.0f);
                    place.y = actor->position.y;
                    place.z = D_00208F80 * D_00208F7C * ((float)z + sinf(D_00208F84 / 50.0f) * 0.0f);
                    sphere.x = place.x;
                    sphere.y = place.y;
                    sphere.z = place.z;
                    distance = (x - column) * (x - column) + (z - row) * (z - row);
                    level = IsFar(distance);
                    if (level == 0)
                        func_0A1D08(0x14);
                    else
                        func_0A1D08(0x12);
                    place.y -= (float)level * 0.5f;
                    if (func_07B3A8(&sphere)) {
                        Part *part;
                        unsigned int i;

                        SetScale(&matrix, scale.x, scale.y, scale.z);
                        SetPosition(&matrix.position, &matrix, 0.0f, 0.0f, 0.0f, 1.0f);
                        part = &table->parts[level];
                        Move(&matrix.position, &place);
                        Gum_LoadMatrix(&matrix);
                        Gum_Scale(&size);
                        Gum_UpdateMatrix();
                        func_0A1C30();
                        for (i = 0; i < part->count; i++) {
                            Block *block = &part->blocks[i];

                            List_AddReference(lists->list, block->data, block->bytes >> 4);
                        }
                    }
                }
            }
            Gum_PopMatrix();
        }
    }
}
