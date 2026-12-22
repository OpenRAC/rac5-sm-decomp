/* RAC5 role
 * Symbol: func_12FE00
 * Name: SetMinigameControllerState
 * Kind: inferred
 * Subsystem: Vehicle minigame
 * Confidence: medium
 * Behavior: Changes the state of the vehicle minigame controller and does
 *   the entry action of the new state.
 * Evidence: Its case table has 8 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x12FE00; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x12FE00 */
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

extern char D_00186D40[];
extern int D_00177C70;
extern struct Counter D_00182B30;
extern void func_079200(unsigned int value);
extern void func_031A60(void *object, int value);
extern void func_057E68(void);
extern void func_105940(unsigned int value);
extern void func_1373A0(char *item);
extern void func_130BB0(struct Moby *moby);
extern int func_105D18(int a, int b);
extern void func_136F40(char *item);
extern void func_0945E0(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);

static inline void Release(void *hero)
{
    func_079200(0);
    func_031A60(hero, 0);
}

void func_12FE00(struct Moby *moby, unsigned char from, unsigned char to)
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
        Release(D_00186D40);
        moby->timer = 150.0f;
        func_057E68();
        func_105940(1);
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
        func_079200(2);
        for (i = 0; i < 4; i++) {
            if (i != data->current && data->items[i] != 0) {
                func_1373A0(data->items[i]);
            }
        }
        func_130BB0(moby);
        func_105940(1);
        if (D_00177C70 == 22) {
            if (D_00182B30.second != 64) {
                D_00182B30.second = 1;
            }
        }
        if (func_105D18(-1, 255) == 674) {
            if (D_00182B30.first != 64) {
                D_00182B30.first = 1;
            }
        }
        break;
    case 5:
        func_079200(2);
        data->fieldB2 = 0;
        data->fieldB3 = 0;
        moby->timer = 30.0f;
        for (j = 0; j < 4; j++) {
            if (j != data->current && data->items[j] != 0) {
                func_136F40(data->items[j]);
            }
        }
        func_0945E0(0, 0xFF000000, 32, 32, 30, 0);
        break;
    }
    moby->state = to;
}
