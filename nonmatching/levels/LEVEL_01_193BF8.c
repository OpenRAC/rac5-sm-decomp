/* USA LEVEL_01.REL:0x193BF8, 596-byte candidate.
 * gnu-ee-trial-divpad / gnu-ee-trial, -quiet -O2 -G0. Linked 600 bytes,
 * 113 differing words, first at +0x14. No matching credit.
 * The 596-byte initializer ends before a zero alignment word.
 * Review the early constant lifetimes and the related multiplayer initializer, whose upgrade test uses a different threshold.
 */

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Matrix {
    float m[16];
} Matrix;

typedef struct Sample {
    float first;
    float second;
    int count;
} Sample;

typedef struct Player {
    char pad_00[0xF8];
    int id;
} Player;

typedef struct TailRecord {
    int value;
    float scale;
    int count;
} TailRecord;

typedef struct State {
    char pad_00[0x10];
    Vec4 first;
    Vec4 second;
    Vec4 position;
    char pad_40[0xE];
    unsigned char saved_variant;
    char pad_4F[1];
    float f50;
    float f54;
    int w58;
    int w5C;
    float f60;
    int w64;
    int w68;
    int w6C;
    int w70;
    float f74;
    float f78;
    int w7C;
    int w80;
    int w84;
    int w88;
    float f8C;
    float f90;
    int w94;
    float f98;
    float f9C;
    float fA0;
    int wA4;
    char animation[0xE0];
    int w188;
    char pad_18C[4];
    TailRecord tail;
    char pad_19C[0xC];
} State;

typedef struct Object Object;

typedef struct Link {
    char pad_00[0xDC];
    void (*update)(Object *);
} Link;

struct Object {
    Matrix transform;
    char pad_40[4];
    unsigned char variant;
    unsigned char state;
    char pad_46[2];
    Link *link;
    char pad_4C[0xC];
    State *data;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0xC];
    char weapon[1];
};

extern Player *D_001F45E4;
extern Vec4 D_00217E58;
extern union SampleVector {
    Vec4 vector;
    Sample sample;
} D_002248E8;
extern Sample D_00224940;
extern int D_00224880[2];
extern char D_0020F588[];

extern void *memset(void *destination, int value, unsigned int count);
extern void func_126100(Vec4 *out, Matrix *transform, Vec4 *position);
extern void func_0781D8(char *animation, int mode, int first, int last, char *source);
extern int func_0252D8(int slot, int player);
extern void func_195430(TailRecord *record);
extern void func_023838(char *weapon, int slot, int player, int flags);
extern void func_06ADB8(Player *, Sample *, Sample *, int, float, float, float);
extern void func_1944A0(Object *);

static __inline__ void copy_position(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int func_193BF8(Object *obj)
{
    Vec4 position;
    State *state = obj->data;
    int upgrade;

    memset(state, 0, sizeof(*state));
    copy_position(&state->first, &D_00217E58);
    copy_position(&state->second, &D_00217E58);
    func_126100(&position, &obj->transform, &D_002248E8.vector);
    copy_position(&state->position, &position);
    func_0781D8(state->animation, 0, 0x44, 0x45, D_0020F588);

    state->second.w = -1.0f;
    state->f50 = 0.2f;
    state->f54 = 0.65f;
    state->f60 = 0.10000000894069672f;
    state->w68 = 0x7800;
    state->w70 = 12;
    state->w80 = 2;
    state->f74 = 4.0f;
    state->f78 = 0.5f;
    state->saved_variant = obj->variant;
    state->w5C = 4;
    state->w188 = 0;
    state->position.w = 0.0f;
    state->w58 = 0;
    state->w7C = 0;
    state->w64 = 0;
    state->w6C = 0;

    upgrade = func_0252D8(13, D_001F45E4->id);
    state->f9C = 4.0f;
    state->f98 = 0.5f;
    state->w84 = D_00224880[upgrade >= 3];
    state->f8C = 4.0f;
    state->f90 = 0.5f;
    state->fA0 = 0.5f;
    state->w94 = 0;
    state->w88 = 0;
    state->wA4 = 0;

    obj->link->update = func_1944A0;
    obj->state = 0;
    func_195430(&state->tail);
    func_023838(obj->weapon, 13, D_001F45E4->id, -1);
    func_06ADB8(D_001F45E4, &D_00224940, &D_002248E8.sample, 1,
                0.6f, 0.4f, 10.0f);
    obj->flags |= 0x40000u;
    return 1;
}
