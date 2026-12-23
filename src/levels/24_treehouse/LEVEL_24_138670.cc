/* RAC5 role
 * Symbol: func_138670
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
 * Evidence: The class table names it ArenaController::update. func_0D08A8
 *   shows a text with options built by func_127FB0, func_139198 gives a reward
 *   record, func_024D38 and func_024DB0 read and write save flags, and
 *   D_001D7E20 holds one prize record and one flag index per arena chosen from
 *   D_001EB570. The meaning of the numeric states and of the two award markers
 *   is inferred from the calls.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x138670; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x138670 */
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
extern int D_001EB570;
extern Object *D_001D813C;
extern ArenaPrize D_001D7E20[];
extern char D_001ECB20[];
extern char D_0035D7A8[];
extern unsigned char D_001FCE3C;
extern unsigned char D_001FCE3E;

extern int sprintf(char *buffer, const char *format, ...);
extern void SND_FadeAllATRAC__Fff(float seconds, float level);
extern int func_0001A8(int value);
extern int func_000200(int index);
extern GadgetRecord *func_022448(unsigned int item, int level);
extern int func_024D38(int offset, unsigned char mask);
extern void func_024DB0(int index, unsigned char set, unsigned char clear);
extern unsigned int func_024DE0(int index, unsigned int bit);
extern void func_024E00(int index, unsigned char value, unsigned char bit);
extern void func_0351A8(void *p);
extern void func_081088(unsigned int value);
extern void func_09F878(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_09F8B0(int a);
extern int func_0A25B8(char *dst, int id, char *s1, char *s2, char *s3);
extern int func_0AF8B0(int index);
extern void func_0B27F8(void *first, int second);
extern int func_0B5BF8(int v);
extern int func_0B5CC0(int a, int b);
extern void func_0B5D78(unsigned int value);
extern void func_0B5D88(void);
extern char *func_0CDE90(void);
extern void func_0D0080(unsigned int value);
extern unsigned int func_0D03B0(void);
extern void func_0D08A8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D0D40(void);
extern char *func_127FB0(int key);
extern int func_128DA0(int arena);
extern void func_12B8F0(Object *object);
extern void func_12B8F8(Object *object, unsigned char state);
extern int func_138408(int kind, int item);
extern void func_138468(Object *o, Reward *dst);
extern int func_1385D8(Object *o);
extern void func_138F10(Object *object, unsigned int index);
extern int func_139058(int arena);
extern int func_139108(int arena);
extern void func_139198(Reward *reward);
extern int func_1392C8(Object *o);
extern void func_14D2E8(char *object);
extern void func_16DB58(void);
void func_138670(Object *o);
}

/* Shows the award banner once and remembers it in the save flags. */
#define AWARD(index, bit, marker)           \
    do {                                    \
        func_0B27F8(D_001ECB20, 0x2B8);     \
        func_024E00(index, 0xFF, bit);      \
        marker = 0x40;                      \
    } while (0)

static inline void ShowMessage(const char *text)
{
    func_0D08A8(1, text, func_127FB0(0x21A), 0);
}

static inline bool IsNewReward(Reward *reward)
{
    return reward->kind != 0 && func_138408(reward->kind, reward->item) == 0;
}

void func_138670(Object *o)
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
        D_001D813C = o;
        state = o->children->rounds[arena->round]->state;
        func_0B5BF8(0x11);
        if (state == 3) {
            func_0AF8B0(8);
            func_128DA0(D_001EB570);
            func_14D2E8(func_0CDE90());
            o->state = 2;
        } else if (state == 4) {
            func_0AF8B0(12);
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
        func_138468(o, &reward);
        func_081088(0x400);
        if (reward.item != 0) {
            switch (reward.kind) {
            case 2:
            case 3:
                func_0A25B8(D_0035D7A8, 0x40C, func_127FB0(func_0001A8(reward.item)), func_127FB0(func_000200(reward.item)), 0);
                func_0D0D40();
                func_0D0080(3);
                ShowMessage(D_0035D7A8);
                break;
            case 4:
                sprintf(D_0035D7A8, func_127FB0(0x3F3), func_127FB0(func_022448(reward.item, -1)->name));
                func_0D0D40();
                ShowMessage(D_0035D7A8);
                break;
            }
        } else {
            func_0D0D40();
            ShowMessage(func_127FB0(0x40A));
        }
        func_0B5D78(5);
        if (func_0D03B0() == 1) {
            func_0B5D88();
            o->children->rounds[arena->round]->state = 6;
            o->state = 4;
        }
        break;
    case 6:
    case 9:
        func_081088(0x400);
        func_0B5D78(5);
        func_0B5BF8(0x11);
        func_0D0D40();
        ShowMessage(func_127FB0(0x40D));
        if (func_0D03B0() == 1) {
            func_0B5D88();
            SND_FadeAllATRAC__Fff(1.0f, 0.0f);
            o->state = o->state == 8 ? 10 : 7;
        }
        break;
    case 5:
    case 8:
        func_0B5D78(5);
        func_0B5BF8(0x11);
        o->timer -= 1.0f;
        if (o->timer <= 0.0f)
            o->state = o->state == 8 ? 9 : 6;
        break;
    case 7:
    case 10:
        func_0B5BF8(0x11);
        func_09F878(0, 0xFF000000, 30, 32, 3, 0);
        if (func_09F8B0(0) != 0) {
            o->children->rounds[arena->round]->state = 6;
            o->state = o->state == 10 ? 11 : 12;
        }
        break;
    case 11:
        func_0B5BF8(0x11);
        func_138F10(o, arena->round);
        break;
    case 3:
        func_0B5BF8(0x11);
        func_081088(0x400);
        reward = D_001D7E20[func_139058(D_001EB570)].reward;
        sprintf(D_0035D7A8, func_127FB0(0x3F0), func_127FB0(func_022448(reward.item, -1)->name));
        func_0D0D40();
        ShowMessage(D_0035D7A8);
        if (func_0D03B0() == 1)
            o->state = 12;
        break;
    case 4:
        func_0B5BF8(0x11);
        func_138468(o, &reward);
        func_139198(&reward);
        slot = func_1392C8(o);
        best = func_024D38(slot, 0xFF);
        round = (unsigned char)(arena->round + 1);
        func_1385D8(o);
        if (best < round)
            func_024DB0(slot, round, 0xFF);
        if (func_139108(D_001EB570) != 0 && func_024D38(D_001D7E20[func_139058(D_001EB570)].flag, 0xFF) == 0) {
            func_024DB0(D_001D7E20[func_139058(D_001EB570)].flag, 1, 0xFF);
            if (D_001EB570 == 4 && func_024DE0(0x78, 6) == 0)
                AWARD(0x78, 6, D_001FCE3E);
            else if (D_001EB570 == 8 && func_024DE0(0x7A, 4) == 0)
                AWARD(0x7A, 4, D_001FCE3C);
            prize = D_001D7E20[func_139058(D_001EB570)].reward;
            if (IsNewReward(&prize)) {
                func_139198(&prize);
                func_0AF8B0(8);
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
        func_16DB58();
        o->state = 0;
        func_081088(2);
        func_0B5CC0(11, 0);
        if (children->exit != 0) {
            func_12B8F0(children->exit);
            func_12B8F8(o, 1);
        }
        break;
    }
    func_0351A8(0);
}
