/* RAC5 role
 * Symbol: func_18C030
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
 *   func_085AF0 is the accepted mesh renderer; its mask is the complement of
 *   the hidden parts. What the first parameter holds is not known, the body
 *   does not read it.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x18C030; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x18C030 */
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
extern unsigned int D_001F63D0;
extern unsigned int D_001F63D4;
extern unsigned int D_002085D4;
extern Matrix D_00217DC0;
extern Vec4 D_00223660;
extern Vec4 D_00223670;
extern Vec3 D_00223680;
extern Vec3 D_00223690;
extern Vec3 D_002236A0;

extern void *memset(void *p, int c, unsigned int n);
extern void List_AddWords(DisplayList *list, int address, void *data, int count) __asm__("dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai");
extern void func_085AF0(Object *object, Mesh *mesh, unsigned char index, unsigned int mask, int materials, int special, int lights);
extern void func_0A0908(int state);
extern void func_0A0928(int state);
extern void func_0A0A20(unsigned int color);
extern void func_0A0A68(unsigned int color);
extern void func_0A0A70(int mode);
extern void func_0A0A80(int a, int b);
extern void func_0A0A88(int a, int b);
extern void func_0A0A90(int a, int b);
extern void func_0A0AA0(float a, float b);
extern void func_0A0AC0(void);
extern void func_0A0B78(float a, float b);
extern void func_0A0BA8(int a, int b, int c);
extern void func_0A0BC0(int enable);
extern void func_0A0BC8(int a, int b, int c, int d, int e);
extern void func_0A2468(int enable);
extern void func_0A2F20(unsigned int id);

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

void func_18C030(int layer, Object *object)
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

    func_0A0928(5);
    func_0A0A20(0xFFFFFFFF);
    func_0A0A68(0xFF7F7F7F);
    func_0A0A70(0);
    func_0A0908(4);
    func_0A0BC8(0, 2, 3, 0, 0);
    func_0A0908(0);
    func_0A0908(9);
    func_0A0A80(1, 1);
    func_0A0A88(0, 1);
    func_0A0A90(0, 0);
    func_0A0928(10);
    func_0A0AA0(1.0f, 1.0f);
    func_0A0908(1);
    func_0A0BC0(1);
    func_0A2468(0);
    func_0A0BA8(6, 0, 0xFF);
    list = db_dlist.list;
    D_001F63D4 = 0xFFFFFFFF;
    D_001F63D0 = 0xFFFFFFFF;
    Clear(&ambient);
    ambient.w = 1.0f;
    tint = D_00223660;
    color = D_00223670;
    SendVector(list, 0x6C01001C, &ambient);
    SendVector(list, 0x6C01001D, &tint);
    SendVector(list, 0x6C01001B, &color);
    lights = D_00217DC0;
    colors = D_00217DC0;
    first = D_00223680;
    second = D_00223690;
    third = D_002236A0;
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
    func_0A0B78(0.0f, state->offset);
    func_0A0AC0();
    func_0A2F20(D_002085D4);
    func_085AF0(object, mesh, 0, ~object->hidden, 0, 1, 0);
    func_0A0B78(0.0f, object->offset);
    func_0A0AC0();
    func_085AF0(object, mesh, 0, ~object->hidden, 1, 1, 0);
    func_0A0B78(0.0f, 0.0f);
    func_0A0BC0(0);
    func_0A2468(1);
}
