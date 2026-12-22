/* RAC5 role
 * Symbol: func_17C5F0
 * Name: ActivateRaceController
 * Kind: descriptive
 * Subsystem: Level 22 / RaceController
 * Confidence: medium
 * Behavior: Activates a race controller. It turns three stored offsets into
 *   addresses and returns 0 if one is missing, then relocates 32 table entries
 *   and clears four slots. It sums a list of times, or uses 10000 when there
 *   is none, records the object globally, and starts mode 5, 1 or 2 depending
 *   on a saved value and the current level number. It clears its state bytes,
 *   raises one saved progress byte when it is lower than another, and returns
 *   1.
 * Evidence: The class callback table names this body
 *   RaceController::activate. func_025160 and func_0251D8 read and write
 *   masked bytes of a saved table, and func_17CAE0 receives the mode. The
 *   meaning of the saved byte offsets 0x8C and 0x8F is unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x17C5F0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x17C5F0 */
typedef struct {
    char pad00[8];
    float *times;
    char pad0C[8];
    unsigned short count;
} Track;

typedef struct {
    int track;
    int w04;
    int w08;
    int w0C;
    int entries[0x20];
} Model;

typedef struct {
    char pad00[0x40];
    int slots[4];
    char pad50[0xA0 - 0x50];
    float total;
    int wA4;
    int wA8;
    char padAC;
    unsigned char bAD;
    char padAE[3];
    unsigned char bB1;
    unsigned char bB2;
    char padB3;
    signed char bB4;
    unsigned char bB5;
    unsigned char bB6;
    unsigned char bB7;
    unsigned char bB8;
    unsigned char bB9;
    unsigned char bBA;
} State;

typedef struct {
    char pad00[0x45];
    unsigned char kind;
    char pad46[0x54 - 0x46];
    Model *model;
    State *state;
} Obj;

extern int D_001DA194;
extern unsigned char D_001C956C;
extern int D_001ED970;
extern Obj *D_001DBE24;
extern int D_001DBE30;

extern void func_17D890(Obj *o);
extern void func_11FBB8(int value);
extern unsigned int func_11FB10(void);
extern void func_17CAE0(Obj *o, int kind, int mode);
extern int func_0B30D0(int level);
extern int func_025160(int offset, unsigned char mask);
extern void func_0251D8(int index, int set, int clear);

static __inline__ int Fix(int *field)
{
    int v = *field;

    if (v == 0)
        return 0;
    *field = D_001DA194 + v;
    return 1;
}

int func_17C5F0(Obj *o)
{
    Model *model = o->model;
    State *st = o->state;
    unsigned char i;
    unsigned int best;
    unsigned int current;

    if (!Fix(&model->w08))
        return 0;
    if (!Fix(&model->w04))
        return 0;
    if (!Fix(&model->track))
        return 0;
    st->bAD = 0xFF;
    for (i = 0; i < 4; i++)
        st->slots[i] = 0;
    for (i = 0; i < 0x20; i++)
        Fix(&model->entries[i]);
    func_17D890(o);
    if (D_001C956C != 0 && D_001ED970 == 0x17)
        func_11FBB8(5);
    st->bB1 = func_11FB10();
    st->total = 0.0f;
    if (((Track *)model->track)->times != 0) {
        unsigned int lap;

        for (lap = 0; lap < ((Track *)model->track)->count; lap++)
            st->total += ((Track *)model->track)->times[lap];
    } else {
        st->total = 10000.0f;
    }
    D_001DBE24 = o;
    st->bB4 = -1;
    st->bB2 = 0;
    st->wA4 = 0;
    st->bB5 = 0;
    if (st->bB1 == 5) {
        if (D_001ED970 == 0x16) {
            func_17CAE0(o, o->kind, 5);
            func_0B30D0(0x16);
        } else {
            func_17CAE0(o, o->kind, 1);
        }
    } else {
        func_17CAE0(o, o->kind, 2);
    }
    st->bB6 = 0;
    st->bB7 = 0;
    st->bB8 = 0;
    st->bB9 = 0;
    st->bBA = 0;
    best = func_025160(0x8F, 0xFF);
    current = func_025160(0x8C, 0xFF);
    if (best < current && best < 2)
        func_0251D8(0x8F, current, 0xFF);
    if (D_001DBE30 >= 0)
        func_11FBB8(D_001DBE30);
    st->wA8 = 0;
    return 1;
}
