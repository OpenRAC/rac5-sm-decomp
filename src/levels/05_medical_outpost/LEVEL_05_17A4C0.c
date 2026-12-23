/* RAC5 role
 * Symbol: func_17A4C0
 * Name: DrawWaterfall
 * Kind: descriptive
 * Subsystem: Moby classes / Level01Waterfall
 * Confidence: high
 * Behavior: Draw callback of the level 1 waterfall. It sets the blend, depth
 *   and texture state, sends an ambient color, a tint, a light matrix and a
 *   color matrix to the display list, and draws the mesh of the object twice,
 *   once with the scrolled offset of the state record and once with the second
 *   offset of the object. Then it restores the texture offset and the depth
 *   write.
 * Evidence: The accepted update function of the waterfall queues this
 *   function as its draw callback and scrolls the same two offsets.
 *   func_083448 is the accepted mesh renderer; its mask is the complement of
 *   the hidden parts. What the first parameter holds is not known, the body
 *   does not read it.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x17A4C0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x17A4C0 */
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix;

typedef struct {
    int word[4];
} Tag;

typedef struct {
    int pad00;
    char *next;
    char *tag;
} DisplayList;

typedef struct {
    char pad00[0x54];
    DisplayList *list;
} DisplayDouble;

typedef struct Mesh Mesh;

typedef struct {
    char pad00[4];
    Mesh *mesh;
    char pad08[0x2C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
} Model;

typedef struct {
    char pad00[4];
    float offset;
} State;

typedef struct {
    char pad00[0x40];
    Model *model;
    unsigned char part;
    char pad45[0x13];
    State *state;
    char pad5C[0x14];
    float offset;
    unsigned short hidden;
} Object;

extern DisplayDouble db_dlist;
extern Tag g_cntTag;
extern unsigned int D_001E5750;
extern unsigned int D_001E5754;
extern unsigned int D_001F7514;
extern Matrix D_00206CC0;
extern Vec4 D_00210150;
extern Vec4 D_00210160;
extern Vec3 D_00210170;
extern Vec3 D_00210180;
extern Vec3 D_00210190;

extern void *memset(void *p, int c, unsigned int n);
extern void List_AddWords(DisplayList *list, int address, void *data, int count) __asm__("dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai");
extern void func_083448(Object *object, Mesh *mesh, unsigned char index, unsigned int mask, int materials, int special, int lights);
extern void func_09EEC0(int state);
extern void func_09EEE0(int state);
extern void func_09EFD8(unsigned int color);
extern void func_09F020(unsigned int color);
extern void func_09F028(int mode);
extern void func_09F038(int a, int b);
extern void func_09F040(int a, int b);
extern void func_09F048(int a, int b);
extern void func_09F058(float a, float b);
extern void func_09F078(void);
extern void func_09F130(float a, float b);
extern void func_09F160(int a, int b, int c);
extern void func_09F180(int enable);
extern void func_09F188(int a, int b, int c, int d, int e);
extern void func_0A0A28(int enable);
extern void func_0A14E0(unsigned int id);

static __inline__ void Clear(Vec4 *v)
{
    memset(v, 0, sizeof(*v));
}

static __inline__ void SendVector(DisplayList *list, unsigned int command, Vec4 *v)
{
    *(Tag *)list->tag = g_cntTag;
    *(u128 *)list->next = 0;
    ((unsigned int *)list->next)[3] = command;
    *(u128 *)(list->next + 0x10) = *(u128 *)v;
    *(unsigned short *)list->tag = 2;
    list->next += 0x20;
    list->tag = list->next;
    list->next += 0x10;
}

void func_17A4C0(int layer, Object *object)
{
    State *state = object->state;
    Mesh *mesh = object->model->parts[object->part].mesh;
    DisplayList *list;
    Vec4 ambient;
    Vec4 tint;
    Vec4 color;
    Matrix lights;
    Matrix colors;
    Vec3 first;
    Vec3 second;
    Vec3 third;

    func_09EEE0(5);
    func_09EFD8(0xFFFFFFFF);
    func_09F020(0xFF7F7F7F);
    func_09F028(0);
    func_09EEC0(4);
    func_09F188(0, 2, 3, 0, 0);
    func_09EEC0(0);
    func_09EEC0(9);
    func_09F038(1, 1);
    func_09F040(0, 1);
    func_09F048(0, 0);
    func_09EEE0(10);
    func_09F058(1.0f, 1.0f);
    func_09EEC0(1);
    func_09F180(1);
    func_0A0A28(0);
    func_09F160(6, 0, 0xFF);
    list = db_dlist.list;
    D_001E5754 = 0xFFFFFFFF;
    D_001E5750 = 0xFFFFFFFF;
    Clear(&ambient);
    ambient.w = 1.0f;
    tint = D_00210150;
    color = D_00210160;
    SendVector(list, 0x6C01001C, &ambient);
    SendVector(list, 0x6C01001D, &tint);
    SendVector(list, 0x6C01001B, &color);
    lights = D_00206CC0;
    colors = D_00206CC0;
    first = D_00210170;
    second = D_00210180;
    third = D_00210190;
    lights.right.x = first.x;
    lights.up.x = first.y;
    lights.front.x = first.z;
    lights.right.y = second.x;
    lights.up.y = second.y;
    lights.front.y = second.z;
    lights.right.z = third.x;
    lights.up.z = third.y;
    lights.front.z = third.z;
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
    colors.position.w = 80.0f;
    List_AddWords(list, 0x15, &lights, 3);
    List_AddWords(list, 0x18, &colors, 4);
    func_09F130(0.0f, state->offset);
    func_09F078();
    func_0A14E0(D_001F7514);
    func_083448(object, mesh, 0, ~object->hidden, 0, 1, 0);
    func_09F130(0.0f, object->offset);
    func_09F078();
    func_083448(object, mesh, 0, ~object->hidden, 1, 1, 0);
    func_09F130(0.0f, 0.0f);
    func_09F180(0);
    func_0A0A28(1);
}
