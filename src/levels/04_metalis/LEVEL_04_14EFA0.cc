/* RAC5 role
 * Symbol: func_14EFA0
 * Name: UpdateArenaController
 * Kind: descriptive
 * Subsystem: Arena / Challenge flow
 * Confidence: medium
 * Behavior: Runs the arena controller's step each frame. Depending on its
 *   state it waits for the current round object to finish, shows the reward or
 *   the loss message, waits for the player to close it, counts down before the
 *   retry question, stores the finished round in the save flags, hands out the
 *   arena's prize and, when all rounds are done, resets the controller. Every
 *   step sets the next state byte.
 * Evidence: The class table names it ArenaController::update. func_0DC800
 *   shows a text with options built by func_13E930, func_14FAC8 gives a reward
 *   record, func_027098 and func_027110 read and write save flags, and
 *   D_002205C0 holds one prize record and one flag index per arena chosen from
 *   D_00234170. The meaning of the numeric states and of the two award markers
 *   is inferred from the calls.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x14EFA0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x14EFA0 */
typedef struct {
    int kind;
    int value;
    int item;
    int pad;
} Reward;

typedef struct {
    Reward reward;
    int flag;
} ArenaPrize;

typedef struct {
    Reward reward;
    unsigned char no_retry;
    unsigned char round;
} ArenaState;

typedef struct Object Object;

typedef struct {
    Object *rounds[8];
    Object *exit;
} Children;

struct Object {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0xE];
    Children *children;
    ArenaState *arena;
    char pad_5C[0x14];
    float timer;
};

typedef struct {
    char pad_00[0x10];
    int name;
} GadgetRecord;

extern "C" {
extern int D_00234170;
extern Object *D_002208DC;
extern ArenaPrize D_002205C0[];
extern char D_00235890[];
extern char D_003AC0E8[];
extern unsigned char D_0024B73C;
extern unsigned char D_0024B73E;

extern int sprintf(char *buffer, const char *format, ...);
extern void SND_FadeAllATRAC__Fff(float seconds, float level);
extern int func_0001A8(int value);
extern int func_000200(int index);
extern GadgetRecord *func_0242F0(unsigned int item, int level);
extern int func_027098(int offset, unsigned char mask);
extern void func_027110(int index, unsigned char set, unsigned char clear);
extern unsigned int func_027140(int index, unsigned int bit);
extern void func_027160(int index, unsigned char value, unsigned char bit);
extern void func_03DB20(void *p);
extern void func_08B080(unsigned int value);
extern void func_0AB210(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0AB248(int a);
extern int func_0ADF90(char *dst, int id, char *s1, char *s2, char *s3);
extern int func_0BB828(int index);
extern void func_0BE770(void *first, int second);
extern int func_0C1B48(int v);
extern int func_0C1C10(int a, int b);
extern void func_0C1CC8(unsigned int value);
extern void func_0C1CD8(void);
extern char *func_0D9DE8(void);
extern void func_0DBFD8(unsigned int value);
extern unsigned int func_0DC308(void);
extern void func_0DC800(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DCC98(void);
extern char *func_13E930(int key);
extern int func_13F720(int arena);
extern void func_142278(Object *object);
extern void func_142280(Object *object, unsigned char state);
extern int func_14ED38(int kind, int item);
extern void func_14ED98(Object *o, Reward *dst);
extern int func_14EF08(Object *o);
extern void func_14F840(Object *object, unsigned int index);
extern int func_14F988(int arena);
extern int func_14FA38(int arena);
extern void func_14FAC8(Reward *reward);
extern int func_14FBF8(Object *o);
extern void func_165568(char *object);
extern void func_1968A8(void);
void func_14EFA0(Object *o);
}

/* Shows the award banner once and remembers it in the save flags. */
#define AWARD(index, bit, marker)           \
    do {                                    \
        func_0BE770(D_00235890, 0x2B8);     \
        func_027160(index, 0xFF, bit);      \
        marker = 0x40;                      \
    } while (0)

static inline void ShowMessage(const char *text)
{
    func_0DC800(1, text, func_13E930(0x21A), 0);
}

static inline bool IsNewReward(Reward *reward)
{
    return reward->kind != 0 && func_14ED38(reward->kind, reward->item) == 0;
}

void func_14EFA0(Object *o)
{
    Reward reward;
    Reward prize;
    ArenaState *arena;
    Children *children;
    int state;
    int slot;
    unsigned int best;
    unsigned int round;

    arena = o->arena;
    switch (o->state) {
    case 0:
        return;
    case 1:
        D_002208DC = o;
        state = o->children->rounds[arena->round]->state;
        func_0C1B48(0x11);
        if (state == 3) {
            func_0BB828(8);
            func_13F720(D_00234170);
            func_165568(func_0D9DE8());
            o->state = 2;
        } else if (state == 4) {
            func_0BB828(12);
            if (arena->no_retry == 0) {
                o->state = 5;
                o->timer = 60.0f;
            } else {
                o->state = 6;
            }
        } else if (state == 5) {
            if (arena->no_retry == 0) {
                o->state = 8;
                o->timer = 60.0f;
            } else {
                o->state = 6;
            }
        }
        break;
    case 2:
        func_14ED98(o, &reward);
        func_08B080(0x400);
        if (reward.item != 0) {
            switch (reward.kind) {
            case 2:
            case 3:
                func_0ADF90(D_003AC0E8, 0x40C, func_13E930(func_0001A8(reward.item)), func_13E930(func_000200(reward.item)), 0);
                func_0DCC98();
                func_0DBFD8(3);
                ShowMessage(D_003AC0E8);
                break;
            case 4:
                sprintf(D_003AC0E8, func_13E930(0x3F3), func_13E930(func_0242F0(reward.item, -1)->name));
                func_0DCC98();
                ShowMessage(D_003AC0E8);
                break;
            }
        } else {
            func_0DCC98();
            ShowMessage(func_13E930(0x40A));
        }
        func_0C1CC8(5);
        if (func_0DC308() == 1) {
            func_0C1CD8();
            o->children->rounds[arena->round]->state = 6;
            o->state = 4;
        }
        break;
    case 6:
    case 9:
        func_08B080(0x400);
        func_0C1CC8(5);
        func_0C1B48(0x11);
        func_0DCC98();
        ShowMessage(func_13E930(0x40D));
        if (func_0DC308() == 1) {
            func_0C1CD8();
            SND_FadeAllATRAC__Fff(1.0f, 0.0f);
            o->state = o->state == 8 ? 10 : 7;
        }
        break;
    case 5:
    case 8:
        func_0C1CC8(5);
        func_0C1B48(0x11);
        o->timer -= 1.0f;
        if (o->timer <= 0.0f)
            o->state = o->state == 8 ? 9 : 6;
        break;
    case 7:
    case 10:
        func_0C1B48(0x11);
        func_0AB210(0, 0xFF000000, 30, 32, 3, 0);
        if (func_0AB248(0) != 0) {
            o->children->rounds[arena->round]->state = 6;
            o->state = o->state == 10 ? 11 : 12;
        }
        break;
    case 11:
        func_0C1B48(0x11);
        func_14F840(o, arena->round);
        break;
    case 3:
        func_0C1B48(0x11);
        func_08B080(0x400);
        reward = D_002205C0[func_14F988(D_00234170)].reward;
        sprintf(D_003AC0E8, func_13E930(0x3F0), func_13E930(func_0242F0(reward.item, -1)->name));
        func_0DCC98();
        ShowMessage(D_003AC0E8);
        if (func_0DC308() == 1)
            o->state = 12;
        break;
    case 4:
        func_0C1B48(0x11);
        func_14ED98(o, &reward);
        func_14FAC8(&reward);
        slot = func_14FBF8(o);
        best = func_027098(slot, 0xFF);
        round = (unsigned char)(arena->round + 1);
        func_14EF08(o);
        if (best < round)
            func_027110(slot, round, 0xFF);
        if (func_14FA38(D_00234170) != 0 && func_027098(D_002205C0[func_14F988(D_00234170)].flag, 0xFF) == 0) {
            func_027110(D_002205C0[func_14F988(D_00234170)].flag, 1, 0xFF);
            if (D_00234170 == 4 && func_027140(0x78, 6) == 0)
                AWARD(0x78, 6, D_0024B73E);
            else if (D_00234170 == 8 && func_027140(0x7A, 4) == 0)
                AWARD(0x7A, 4, D_0024B73C);
            prize = D_002205C0[func_14F988(D_00234170)].reward;
            if (IsNewReward(&prize)) {
                func_14FAC8(&prize);
                func_0BB828(8);
                o->state = 3;
            } else {
                o->state = 12;
            }
        } else {
            o->state = 12;
        }
        break;
    case 12:
        children = o->children;
        func_1968A8();
        o->state = 0;
        func_08B080(2);
        func_0C1C10(11, 0);
        if (children->exit != 0) {
            func_142278(children->exit);
            func_142280(o, 1);
        }
        break;
    }
    func_03DB20(0);
}
