/* RAC5 role
 * Symbol: func_199B50
 * Name: CheckStateEnd
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Checks whether the current state of a level object is over
 *   (timer, distance or animation) and requests the next state.
 * Evidence: It calls func_19AA38 (StartRandomWeightedEntry). Its case table
 *   has 22 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x199B50; one complete USA placement
 */

/* LEVEL_10.REL:0x199B50 */
struct Data {
    char pad000[0x20];
    float distance;
    char pad024[0x14];
    float height;
    unsigned short column;
    unsigned short row;
    char pad040[0x11C];
    float delay;
};

struct Moby {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x12];
    struct Data *data;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

extern signed char *D_002117E0[];
extern void func_199540(struct Moby *moby, unsigned char state);
extern void func_19AA38(struct Moby *moby);
extern int func_07D0E8(struct Moby *moby, int flag);

void func_199B50(struct Moby *moby)
{
    struct Data *data = moby->data;

    switch (moby->state) {
    case 1:
        if ((moby->flags & 0x200000) != 0) {
            func_199540(moby, 3);
        }
        break;
    case 8:
        if (data->distance >= 150.0f) {
            func_199540(moby, 3);
        }
        break;
    case 4:
        if (data->height <= 0.0f) {
            func_19AA38(moby);
        }
        break;
    case 5:
        if (func_07D0E8(moby, 0) != 0) {
            func_199540(moby, 6);
        }
        break;
    case 6:
        if (data->delay <= 0.0f) {
            func_199540(moby, 7);
        }
        break;
    case 7:
    case 13:
        if (func_07D0E8(moby, 0) != 0) {
            func_199540(moby, 8);
        }
        break;
    case 9:
        if (moby->timer <= 0.0f) {
            func_199540(moby, 10);
        }
        break;
    case 11:
        if (moby->timer <= 0.0f) {
            func_199540(moby, 12);
        }
        break;
    case 15:
        if (moby->timer <= 0.0f) {
            func_199540(moby, 16);
        }
        break;
    case 16:
        if (D_002117E0[data->row][data->column] < 0) {
            if (func_07D0E8(moby, 0) != 0) {
                func_199540(moby, 4);
            }
        } else if (moby->timer <= 0.0f || func_07D0E8(moby, 0) != 0) {
            func_199540(moby, 15);
        }
        break;
    case 17:
        if (moby->timer <= 0.0f) {
            func_199540(moby, 18);
        }
        break;
    case 3:
    case 10:
    case 12:
    case 14:
    case 18:
    case 20:
    case 21:
        if (func_07D0E8(moby, 0) != 0) {
            func_199540(moby, 4);
        }
        break;
    case 19:
        if (moby->timer <= 0.0f) {
            func_199540(moby, 20);
        }
        break;
    case 22:
        if (func_07D0E8(moby, 0) != 0) {
            func_199540(moby, 23);
        }
        break;
    case 2:
        break;
    }
}
