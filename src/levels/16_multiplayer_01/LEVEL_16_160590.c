/* RAC5 role
 * Symbol: func_160590
 * Name: UpdateMultiplayerEnemy
 * Kind: inferred
 * Subsystem: Moby / Enemy
 * Confidence: medium
 * Behavior: Updates a multiplayer enemy: runs the handler of the current
 *   state and switches to the state chosen by the transition test.
 * Evidence: Its case table has 12 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x160590; one complete USA placement
 */

/* LEVEL_16.REL:0x160590 */
struct Data {
    char pad00[0xAC];
    float timer;
};

struct Moby {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x12];
    struct Data *data;
    char pad5C[8];
    int flags;
};

extern int func_160C70(struct Moby *moby);
extern void func_160F48(struct Moby *moby);
extern void func_161448(struct Moby *moby);
extern int func_06FDC0(struct Moby *moby);
extern int func_06FE10(struct Moby *moby);
extern void func_06FCA8(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern int func_161720(struct Moby *moby, float step);
extern int func_1617D0(struct Moby *moby, float step);
extern int func_06FB50(struct Moby *moby, int flag);
extern void func_160758(struct Moby *moby, int from, int to);
extern void func_161A90(struct Moby *moby);
extern void func_1618D0(struct Moby *moby);
extern void func_06F940(struct Moby *moby, int now);

void func_160590(struct Moby *moby, float step)
{
    struct Data *data = moby->data;
    unsigned char next;

    switch (moby->state) {
    case 2:
        next = func_160C70(moby);
        if (next != 2) {
            func_160758(moby, moby->state, next);
        } else {
            func_160F48(moby);
        }
        func_1618D0(moby);
        break;
    case 3:
        func_161448(moby);
        break;
    case 4:
        data->timer -= step;
        next = func_160C70(moby);
        if (next != 4) {
            func_160758(moby, moby->state, next);
        } else if (func_06FDC0(moby) != 1 && func_06FE10(moby) == 0) {
            func_06FCA8(moby, 1, 0.15f, 0, 1, 0.0f);
        }
        break;
    case 5:
    case 6:
        if (func_161720(moby, step) != 0 || (moby->flags & 1) != 0) {
            func_1618D0(moby);
        }
        break;
    case 7:
        func_1617D0(moby, step);
        func_1618D0(moby);
        break;
    case 8:
        if (func_06FB50(moby, 0) != 0) {
            next = func_160C70(moby);
            func_160758(moby, moby->state, next);
        }
        break;
    case 10:
        next = func_160C70(moby);
        if (next != 10) {
            func_160758(moby, moby->state, next);
        } else {
            func_161A90(moby);
        }
        func_1618D0(moby);
        break;
    case 11:
        if (func_06FB50(moby, 0) != 0) {
            func_06F940(moby, 1);
        }
        break;
    case 0:
    case 1:
    case 9:
        break;
    }
}
