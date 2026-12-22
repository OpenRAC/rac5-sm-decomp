/* RAC5 role
 * Symbol: func_177320
 * Name: SiloDoors_Activate
 * Kind: descriptive
 * Subsystem: Multiplayer / Silo doors
 * Confidence: high
 * Behavior: Activates a pair of silo doors. Turns the eight stored offsets
 *   of its record into addresses and returns 0 when one of them is not valid.
 *   In game mode other than 0 it shuts down the fourth linked object, or
 *   clears its flag when it is not active, runs func_1784C0 and returns -1.
 *   Otherwise it registers the use trigger, starts the door animation handle,
 *   enters state 1 and returns 1.
 * Evidence: The class table names this callback SiloDoors::activate.
 *   func_112E00 returns the game mode word, func_159930 adds a trigger record
 *   with the player test func_177888, and func_11DA48 claims a slot. The
 *   meaning of the game mode value is not known here.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x177320; one complete USA placement
 */

/* LEVEL_16.REL:0x177320 */
typedef struct Res {
    char pad_00[0x40];
    int field_40;
    char pad_44[0x20];
    unsigned int flags;
} Res;

typedef struct Rec {
    int first;
    int second;
    int third;
    int fourth;
    int w10;
    int w14;
    int w18;
    int w1C;
    int w20;
    unsigned char b24;
    char pad25[3];
    int w28;
    char pad2C[0x1C];
    int w48;
    int w4C;
} Rec;

typedef struct Obj {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0xE];
    Rec *rec;
} Obj;

extern int D_001B48A4;

extern unsigned int func_112E00(void);
extern int func_112E48(void);
extern void func_0176D8(char *a0);
extern void func_06F940(int a, int b);
extern void func_1784C0();
typedef int (*EffectPredicate)(void *object, int player);

struct EffectRecordQueue;
extern void func_159930(float scale, struct EffectRecordQueue *queue, unsigned int group_index,
                         void *object, const float *position, unsigned int control,
                         EffectPredicate callback, unsigned int slot_index);
extern int func_11DA48(unsigned int a, unsigned int b);
extern void func_11D978(float a, float b, int h);
extern int func_177888(void *object, int player);

static __inline__ int Reloc(int *slot)
{
    int off = *slot;
    int ok;

    if (off == 0) {
        ok = 0;
    } else {
        *slot = D_001B48A4 + off;
        ok = 1;
    }
    return ok;
}

static __inline__ int Fixup(int *slot)
{
    Res *res;

    if (*slot == 0)
        return 0;
    res = (Res *)(D_001B48A4 + *slot);
    if (res->field_40 == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (int)res;
    return 1;
}

int func_177320(Obj *self)
{
    Rec *rec = self->rec;
    int v;

    if (!Fixup(&rec->first))
        return 0;
    if (!Fixup(&rec->second))
        return 0;
    if (!Fixup(&rec->third))
        return 0;
    if (!Fixup(&rec->fourth))
        return 0;
    if (!Reloc(&rec->w10))
        return 0;
    if (!Reloc(&rec->w14))
        return 0;
    if (!Reloc(&rec->w18))
        return 0;
    if (!Fixup(&rec->w4C))
        return 0;
    if (func_112E00() != 0) {
        if ((((Res *)rec->fourth)->flags & 1) != 0)
            func_06F940(rec->fourth, 1);
        else
            func_0176D8((char *)rec->fourth);
        func_1784C0(self);
        return -1;
    }
    if (rec->b24 != 0) {
        if (func_112E48() == 0) {
            if (rec->w1C != 0)
                goto done;
        }
        func_159930(1.2f, (struct EffectRecordQueue *)rec->w4C, rec->w1C, self, (const float *)(rec->first + 0x30), 0x50, func_177888, rec->w20);
        rec->w48 = func_11DA48(rec->w1C, 3);
        func_11D978(0.0f, 1.0f, rec->w48);
    }
done:
    self->state = 1;
    return 1;
}
