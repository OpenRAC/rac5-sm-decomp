/* RAC5 role
 * Symbol: func_154038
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
 * Evidence: The class table names it ArenaController::update. func_0E1F10
 *   shows a text with options built by func_1439E8, func_154B60 gives a reward
 *   record, func_027A30 and func_027AA8 read and write save flags, and
 *   D_00250060 holds one prize record and one flag index per arena chosen from
 *   D_00264470. The meaning of the numeric states and of the two award markers
 *   is inferred from the calls.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x154038; one complete USA placement
 */

/* LEVEL_08.REL:0x154038 */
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
extern int D_00264470;
extern Object *D_0025037C;
extern ArenaPrize D_00250060[];
extern char D_00265D00[];
extern char D_003E0B68[];
extern unsigned char D_002801BC;
extern unsigned char D_002801BE;

extern int sprintf(char *buffer, const char *format, ...);
extern void SND_FadeAllATRAC__Fff(float seconds, float level);
extern int func_0001A8(int value);
extern int func_000200(int index);
extern GadgetRecord *func_024EF0(unsigned int item, int level);
extern int func_027A30(int offset, unsigned char mask);
extern void func_027AA8(int index, unsigned char set, unsigned char clear);
extern unsigned int func_027AD8(int index, unsigned int bit);
extern void func_027AF8(int index, unsigned char value, unsigned char bit);
extern void func_041208(void *p);
extern void func_08FE38(unsigned int value);
extern void func_0B08F8(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0B0930(int a);
extern int func_0B3678(char *dst, int id, char *s1, char *s2, char *s3);
extern int func_0C0F10(int index);
extern void func_0C3E58(void *first, int second);
extern int func_0C7258(int v);
extern int func_0C7320(int a, int b);
extern void func_0C73D8(unsigned int value);
extern void func_0C73E8(void);
extern char *func_0DF4F8(void);
extern void func_0E16E8(unsigned int value);
extern unsigned int func_0E1A18(void);
extern void func_0E1F10(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0E23A8(void);
extern char *func_1439E8(int key);
extern int func_1447D8(int arena);
extern void func_178498(Object *object);
extern void func_1784D0(Object *object, unsigned char state);
extern int func_153DD0(int kind, int item);
extern void func_153E30(Object *o, Reward *dst);
extern int func_153FA0(Object *o);
extern void func_1548D8(Object *object, unsigned int index);
extern int func_154A20(int arena);
extern int func_154AD0(int arena);
extern void func_154B60(Reward *reward);
extern int func_154C90(Object *o);
extern void func_16C2F8(char *object);
extern void func_1AD410(void);
void func_154038(Object *o);
}

/* Shows the award banner once and remembers it in the save flags. */
#define AWARD(index, bit, marker)           \
    do {                                    \
        func_0C3E58(D_00265D00, 0x2B8);     \
        func_027AF8(index, 0xFF, bit);      \
        marker = 0x40;                      \
    } while (0)

static inline void ShowMessage(const char *text)
{
    func_0E1F10(1, text, func_1439E8(0x21A), 0);
}

static inline bool IsNewReward(Reward *reward)
{
    return reward->kind != 0 && func_153DD0(reward->kind, reward->item) == 0;
}

void func_154038(Object *o)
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
        D_0025037C = o;
        state = o->children->rounds[arena->round]->state;
        func_0C7258(0x11);
        if (state == 3) {
            func_0C0F10(8);
            func_1447D8(D_00264470);
            func_16C2F8(func_0DF4F8());
            o->state = 2;
        } else if (state == 4) {
            func_0C0F10(12);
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
        func_153E30(o, &reward);
        func_08FE38(0x400);
        if (reward.item != 0) {
            switch (reward.kind) {
            case 2:
            case 3:
                func_0B3678(D_003E0B68, 0x40C, func_1439E8(func_0001A8(reward.item)), func_1439E8(func_000200(reward.item)), 0);
                func_0E23A8();
                func_0E16E8(3);
                ShowMessage(D_003E0B68);
                break;
            case 4:
                sprintf(D_003E0B68, func_1439E8(0x3F3), func_1439E8(func_024EF0(reward.item, -1)->name));
                func_0E23A8();
                ShowMessage(D_003E0B68);
                break;
            }
        } else {
            func_0E23A8();
            ShowMessage(func_1439E8(0x40A));
        }
        func_0C73D8(5);
        if (func_0E1A18() == 1) {
            func_0C73E8();
            o->children->rounds[arena->round]->state = 6;
            o->state = 4;
        }
        break;
    case 6:
    case 9:
        func_08FE38(0x400);
        func_0C73D8(5);
        func_0C7258(0x11);
        func_0E23A8();
        ShowMessage(func_1439E8(0x40D));
        if (func_0E1A18() == 1) {
            func_0C73E8();
            SND_FadeAllATRAC__Fff(1.0f, 0.0f);
            o->state = o->state == 8 ? 10 : 7;
        }
        break;
    case 5:
    case 8:
        func_0C73D8(5);
        func_0C7258(0x11);
        o->timer -= 1.0f;
        if (o->timer <= 0.0f)
            o->state = o->state == 8 ? 9 : 6;
        break;
    case 7:
    case 10:
        func_0C7258(0x11);
        func_0B08F8(0, 0xFF000000, 30, 32, 3, 0);
        if (func_0B0930(0) != 0) {
            o->children->rounds[arena->round]->state = 6;
            o->state = o->state == 10 ? 11 : 12;
        }
        break;
    case 11:
        func_0C7258(0x11);
        func_1548D8(o, arena->round);
        break;
    case 3:
        func_0C7258(0x11);
        func_08FE38(0x400);
        reward = D_00250060[func_154A20(D_00264470)].reward;
        sprintf(D_003E0B68, func_1439E8(0x3F0), func_1439E8(func_024EF0(reward.item, -1)->name));
        func_0E23A8();
        ShowMessage(D_003E0B68);
        if (func_0E1A18() == 1)
            o->state = 12;
        break;
    case 4:
        func_0C7258(0x11);
        func_153E30(o, &reward);
        func_154B60(&reward);
        slot = func_154C90(o);
        best = func_027A30(slot, 0xFF);
        round = (unsigned char)(arena->round + 1);
        func_153FA0(o);
        if (best < round)
            func_027AA8(slot, round, 0xFF);
        if (func_154AD0(D_00264470) != 0 && func_027A30(D_00250060[func_154A20(D_00264470)].flag, 0xFF) == 0) {
            func_027AA8(D_00250060[func_154A20(D_00264470)].flag, 1, 0xFF);
            if (D_00264470 == 4 && func_027AD8(0x78, 6) == 0)
                AWARD(0x78, 6, D_002801BE);
            else if (D_00264470 == 8 && func_027AD8(0x7A, 4) == 0)
                AWARD(0x7A, 4, D_002801BC);
            prize = D_00250060[func_154A20(D_00264470)].reward;
            if (IsNewReward(&prize)) {
                func_154B60(&prize);
                func_0C0F10(8);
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
        func_1AD410();
        o->state = 0;
        func_08FE38(2);
        func_0C7320(11, 0);
        if (children->exit != 0) {
            func_178498(children->exit);
            func_1784D0(o, 1);
        }
        break;
    }
    func_041208(0);
}
