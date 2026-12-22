/* RAC5 role
 * Symbol: func_12F910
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
 *   RaceController::activate. func_021D98 and func_021E10 read and write
 *   masked bytes of a saved table, and func_12FE00 receives the mode. The
 *   meaning of the saved byte offsets 0x8C and 0x8F is unknown.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x12F910; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x12F910 */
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

extern int D_00165D74;
extern unsigned char D_001554EC;
extern int D_00177C70;
extern Obj *D_001668A4;
extern int D_001668B0;

extern void func_130BB0(Obj *o);
extern void func_105910(int value);
extern unsigned int func_105888(void);
extern void func_12FE00(Obj *o, int kind, int mode);
extern int func_0AA7E0(int level);
extern int func_021D98(int offset, unsigned char mask);
extern void func_021E10(int index, int set, int clear);

static __inline__ int Fix(int *field)
{
    int v = *field;

    if (v == 0)
        return 0;
    *field = D_00165D74 + v;
    return 1;
}

int func_12F910(Obj *o)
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
    func_130BB0(o);
    if (D_001554EC != 0 && D_00177C70 == 0x17)
        func_105910(5);
    st->bB1 = func_105888();
    st->total = 0.0f;
    if (((Track *)model->track)->times != 0) {
        unsigned int lap;

        for (lap = 0; lap < ((Track *)model->track)->count; lap++)
            st->total += ((Track *)model->track)->times[lap];
    } else {
        st->total = 10000.0f;
    }
    D_001668A4 = o;
    st->bB4 = -1;
    st->bB2 = 0;
    st->wA4 = 0;
    st->bB5 = 0;
    if (st->bB1 == 5) {
        if (D_00177C70 == 0x16) {
            func_12FE00(o, o->kind, 5);
            func_0AA7E0(0x16);
        } else {
            func_12FE00(o, o->kind, 1);
        }
    } else {
        func_12FE00(o, o->kind, 2);
    }
    st->bB6 = 0;
    st->bB7 = 0;
    st->bB8 = 0;
    st->bB9 = 0;
    st->bBA = 0;
    best = func_021D98(0x8F, 0xFF);
    current = func_021D98(0x8C, 0xFF);
    if (best < current && best < 2)
        func_021E10(0x8F, current, 0xFF);
    if (D_001668B0 >= 0)
        func_105910(D_001668B0);
    st->wA8 = 0;
    return 1;
}
