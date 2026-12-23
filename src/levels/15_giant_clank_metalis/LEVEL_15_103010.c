/* RAC5 role
 * Symbol: func_103010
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
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x103010, LEVEL_21.REL + 0x103010; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x103010 */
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
    char pad_00[0x34];
    float f34;
    char pad_38[4];
    float f3C;
    char pad_40[0x58 - 0x40];
    float f58;
} Data;

typedef struct Obj {
    char pad_00[8];
    float f08;
    float f0C;
    char pad_10[0xF4 - 0x10];
    struct Q q;
    char pad_204[0x23C - 0x204];
    Data *data;
    char pad_240[0x454 - 0x240];
    int w454;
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

void func_103010(Obj *o)
{
    Data *d;
    float t;

    d = o->data;
    t = d->f3C + d->f58 * (float)rand();
    o->f08 = d->f34;
    o->f0C = t;
    if (!IsNewest(&o->q, (int)func_0FD140)) {
        func_0FD100(func_0FCE88(&o->q, (int)func_0FD140, 0.095238097f), (char *)d + 0x74);
    }
    o->w454 = 0;
}
