/* RAC5 role
 * Symbol: func_17CAE0
 * Name: SetMinigameControllerState
 * Kind: inferred
 * Subsystem: Vehicle minigame
 * Confidence: medium
 * Behavior: Changes the state of the vehicle minigame controller and does
 *   the entry action of the new state.
 * Evidence: Its case table has 8 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x17CAE0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x17CAE0 */
struct Data {
    char pad00[0x40];
    char *items[4];
    char pad50[0x5D];
    unsigned char current;
    char padAE[4];
    unsigned char fieldB2;
    unsigned char fieldB3;
};

struct Moby {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x12];
    struct Data *data;
    char pad5C[0x14];
    float timer;
};

struct Counter {
    char pad00[0xC];
    unsigned char first;
    char pad0D[1];
    unsigned char second;
};

extern char D_002025C0[];
extern int D_001ED970;
extern struct Counter D_001FE3B0;
extern void func_07DCA8(unsigned int value);
extern void func_035340(void *object, int value);
extern void func_05BA18(void);
extern void func_11FBE8(unsigned int value);
extern void func_193FC8(char *item);
extern void func_17D890(struct Moby *moby);
extern int func_11FFC0(int a, int b);
extern void func_193B68(char *item);
extern void func_09CD40(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);

static inline void Release(void *hero)
{
    func_07DCA8(0);
    func_035340(hero, 0);
}

void func_17CAE0(struct Moby *moby, unsigned char from, unsigned char to)
{
    struct Data *data;
    unsigned int i;
    int j;

    if (from == to) {
        return;
    }
    data = moby->data;
    switch (to) {
    case 1:
        break;
    case 3:
        Release(D_002025C0);
        moby->timer = 150.0f;
        func_05BA18();
        func_11FBE8(1);
        break;
    case 7:
        moby->timer = 12.0f;
        break;
    case 2:
    case 6:
    case 8:
        moby->timer = 30.0f;
        break;
    case 4:
        func_07DCA8(2);
        for (i = 0; i < 4; i++) {
            if (i != data->current && data->items[i] != 0) {
                func_193FC8(data->items[i]);
            }
        }
        func_17D890(moby);
        func_11FBE8(1);
        if (D_001ED970 == 22) {
            if (D_001FE3B0.second != 64) {
                D_001FE3B0.second = 1;
            }
        }
        if (func_11FFC0(-1, 255) == 674) {
            if (D_001FE3B0.first != 64) {
                D_001FE3B0.first = 1;
            }
        }
        break;
    case 5:
        func_07DCA8(2);
        data->fieldB2 = 0;
        data->fieldB3 = 0;
        moby->timer = 30.0f;
        for (j = 0; j < 4; j++) {
            if (j != data->current && data->items[j] != 0) {
                func_193B68(data->items[j]);
            }
        }
        func_09CD40(0, 0xFF000000, 32, 32, 30, 0);
        break;
    }
    moby->state = to;
}
