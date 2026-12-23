/* RAC5 role
 * Symbol: func_113678
 * Name: BeginBodySwayState
 * Kind: inferred
 * Subsystem: Giant Clank / States
 * Confidence: low
 * Behavior: Enters a state of a giant robot. The two timing values of the
 *   state are taken from its settings, the second with a random part. Unless
 *   the sway motion is already the newest entry of the motion queue, the
 *   motion is added with a blend rate of 0.0952381 and its preset. The pending
 *   word is cleared.
 * Evidence: func_0FD140 is the motion that writes a small rotation and an
 *   offset, func_0FCE88 adds an entry to a queue of three, and func_0FD100
 *   gives the entry its preset. The class of the robot and the use of the two
 *   timing values are not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x113678, LEVEL_21.REL + 0x113678; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x113678 */
struct Slot {
    int f00;
    float f04;
    float f08;
    char f0C[0x58 - 0x0C];
};

struct Q {
    struct Slot slot[3];
    unsigned int f108;
    unsigned int f10C;
};

typedef struct Data {
    char pad_00[0x74];
    float f74;
    char pad_78[4];
    float f7C;
    char pad_80[0xA4 - 0x80];
    float fA4;
} Data;

typedef struct Obj {
    char pad_00[8];
    float f08;
    float f0C;
    char pad_10[0x110 - 0x10];
    struct Q q;
    char pad_220[0x254 - 0x220];
    Data *data;
    char pad_258[0x2CC - 0x258];
    int w2CC;
} Obj;

extern int rand(void);
extern void func_0FD140(void *out, void *entry, float weight);
extern char *func_0FCE88(struct Q *a0, int a1, float a2);
extern void func_0FD100(char *a, char *b);

static __inline__ unsigned char IsNewest(struct Q *q, int key)
{
    if (q->f10C == 0) {
        return 0;
    }
    return q->slot[(q->f108 + q->f10C - 1) % 3].f00 == key;
}

void func_113678(Obj *o)
{
    Data *d;
    float t;

    d = o->data;
    t = d->f7C + d->fA4 * (float)rand();
    o->f08 = d->f74;
    o->f0C = t;
    if (!IsNewest(&o->q, (int)func_0FD140)) {
        func_0FD100(func_0FCE88(&o->q, (int)func_0FD140, 0.095238097f), (char *)d + 0xC4);
    }
    o->w2CC = 0;
}
