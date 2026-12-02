/*
 * Builds a display packet and draws two mesh passes with complementary masks.
 *
 * The pinned route emits 1360 of 1496 bytes.
 * Linked comparisons differ by 361 to 362 words starting at +0x8.
 *
 * Recover the packet write ordering and compare the packed render helper
 * bindings and named upload sites in both placements.
 */

typedef unsigned int Quadword __attribute__((mode(TI), aligned(16)));

typedef struct {
    float x, y, z;
} Vec3;

typedef union {
    unsigned int words[4];
    unsigned short halves[8];
} Tag;

typedef struct {
    float value[4];
} Row;

typedef struct {
    Row row[4];
} Matrix;

typedef union {
    Quadword value;
    Row row;
    unsigned int words[4];
} Packet;

typedef struct {
    unsigned int reserved;
    Packet *cursor;
    Tag *tag;
} DisplayList;

typedef struct {
    unsigned char reserved00[0x54];
    DisplayList *list;
} DisplayContext;

typedef struct Mesh Mesh;

typedef struct {
    unsigned char reserved00[4];
    Mesh *mesh;
    unsigned char reserved08[0x2c];
} ModelSlot;

typedef struct {
    unsigned char reserved00[4];
    ModelSlot *slots;
} ModelClass;

typedef struct {
    unsigned char reserved00[4];
    float texture_offset;
} DrawState;

typedef struct {
    unsigned char reserved00[0x40];
    ModelClass *model;
    unsigned char slot;
    unsigned char reserved45[0x13];
    DrawState *draw;
    unsigned char reserved5c[0x14];
    float texture_offset;
    unsigned short mesh_mask;
} Actor;

extern DisplayContext db_dlist;
extern Tag g_cntTag;
extern unsigned int D_001F63D0, D_001F63D4;
extern unsigned int D_002085D4;
extern const Row D_00223660, D_00223670;
extern const Vec3 D_00223680, D_00223690, D_002236A0;
extern const Matrix D_00217DC0;

extern void func_0A0928(unsigned int bit);
extern void func_0A0A20(int color);
extern void func_0A0A68(unsigned int color);
extern void func_0A0A70(int value);
extern void func_0A0908(int bit);
extern void func_0A0BC8(int a, int b, int c, int d, int e);
extern void func_0A0A80(int a, int b);
extern void func_0A0A88(int a, int b);
extern void func_0A0A90(int a, int b);
extern void func_0A0AA0(float x, float y);
extern void func_0A0BC0(int enabled);
extern void func_0A2468(int enabled);
extern void func_0A0BA8(int a, int b, int c);
extern void func_0A0B78(float x, float y);
extern void func_0A0AC0(void);
extern void func_0A2F20(unsigned int index);
extern void func_085AF0(Actor *actor, Mesh *mesh, unsigned char mode,
                        unsigned int mask, int pass, int enabled, int extra);
extern void *memset(void *dst, int value, unsigned int size);
extern void dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(
    DisplayList *list, int index, Row *data, int count);

static __inline__ void EmitRow(DisplayList *list, unsigned int command, Quadword payload)
{
    Packet *packet;

    *list->tag = g_cntTag;
    packet = list->cursor;
    packet[0].value = 0;
    packet[0].words[3] = command;
    packet[1].value = payload;
    list->tag->halves[0] = 2;
    list->cursor = packet + 3;
    list->tag = (Tag *)(packet + 2);
}

void func_18C030(int draw_layer, Actor *actor)
{
    DrawState *state = actor->draw;
    Mesh *mesh = actor->model->slots[actor->slot].mesh;
    DisplayList *list;
    Packet identity;
    Packet row_1d;
    Packet row_1b;
    Matrix first __attribute__((aligned(16)));
    Matrix second __attribute__((aligned(16)));
    Vec3 first_column, second_column, third_column;

    func_0A0928(5);
    func_0A0A20(-1);
    func_0A0A68(0xff7f7f7fu);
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
    func_0A0BA8(6, 0, 255);

    list = db_dlist.list;
    D_001F63D4 = ~0u;
    D_001F63D0 = ~0u;
    memset(&identity.row, 0, sizeof identity.row);
    identity.row.value[3] = 1.0f;
    row_1d.row = D_00223660;
    row_1b.row = D_00223670;
    EmitRow(list, 0x6c01001cu, identity.value);
    EmitRow(list, 0x6c01001du, row_1d.value);
    EmitRow(list, 0x6c01001bu, row_1b.value);

    first = D_00217DC0;
    first_column = D_00223680;
    second_column = D_00223690;
    third_column = D_002236A0;
    first.row[0].value[0] = first_column.x;
    first.row[1].value[0] = first_column.y;
    first.row[2].value[0] = first_column.z;
    first.row[0].value[1] = second_column.x;
    first.row[1].value[1] = second_column.y;
    first.row[2].value[1] = second_column.z;
    first.row[0].value[2] = third_column.x;
    first.row[1].value[2] = third_column.y;
    first.row[2].value[2] = third_column.z;

    second.row[0] = (Row){{0.0f, 0.0f, 0.0f, 0.0f}};
    second.row[1] = second.row[0];
    second.row[2] = second.row[0];
    second.row[3] = (Row){{128.0f, 128.0f, 128.0f, 80.0f}};
    dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(list, 0x15, first.row, 3);
    dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(list, 0x18, second.row, 4);

    func_0A0B78(0.0f, state->texture_offset);
    func_0A0AC0();
    func_0A2F20(D_002085D4);
    func_085AF0(actor, mesh, 0, ~(unsigned int)actor->mesh_mask, 0, 1, 0);
    func_0A0B78(0.0f, actor->texture_offset);
    func_0A0AC0();
    func_085AF0(actor, mesh, 0, ~(unsigned int)actor->mesh_mask, 1, 1, 0);
    func_0A0B78(0.0f, 0.0f);
    func_0A0BC0(0);
    func_0A2468(1);
}
