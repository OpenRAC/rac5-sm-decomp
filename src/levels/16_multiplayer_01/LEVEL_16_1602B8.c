/* RAC5 role
 * Symbol: func_1602B8
 * Name: UpdateMultiplayerEnemyFirstPass
 * Kind: inferred
 * Subsystem: Moby / Enemy
 * Confidence: medium
 * Behavior: First update pass of a multiplayer enemy: runs the handler of
 *   the current state and switches to the state chosen by the transition test.
 * Evidence: Its case table has 12 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1602B8; one complete USA placement
 */

/* LEVEL_16.REL:0x1602B8 */
struct Motion {
    char pad00[0x2C];
    float speed;
    float velocity[4];
};

struct Data {
    char pad00[0x34];
    float height;
    char pad38[8];
    struct Motion motion;
    char pad80[0x24];
    int health;
    int lastHealth;
    float timer;
    char padB0[0x1E];
    unsigned char lastState;
};

struct Moby {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x12];
    struct Data *data;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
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
extern void func_160758(struct Moby *moby, unsigned char from, unsigned char to);
extern int func_015558(float limit, float *out);
extern void func_1618A0(struct Moby *moby);
extern float func_06FB28(struct Moby *moby);
extern void func_161A90(struct Moby *moby);
extern void func_1618D0(struct Moby *moby);
extern void func_06F940(struct Moby *moby, int now);

static inline void Stop(struct Motion *motion)
{
    motion->velocity[1] = 0.0f;
    motion->velocity[2] = 0.0f;
    motion->velocity[3] = 0.0f;
    motion->speed = 0.0f;
    motion->velocity[0] = 0.0f;
}

void func_1602B8(struct Moby *moby, float step)
{
    struct Data *data = moby->data;
    unsigned char next;

    switch (moby->state) {
    case 0:
        if (moby->timer > 2.0f) {
            next = func_160C70(moby);
            if (next != 0) {
                func_160758(moby, moby->state, next);
            }
        }
        break;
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
        if (next == 4) {
            if (func_06FDC0(moby) != 1 && func_06FE10(moby) == 0) {
                func_06FCA8(moby, 1, 0.15f, 0, 1, 0.0f);
            }
        } else {
            func_160758(moby, moby->state, next);
        }
        break;
    case 5:
        if (func_161720(moby, step) != 0) {
            Stop(&moby->data->motion);
            func_160758(moby, moby->state, 7);
        } else if ((moby->flags & 1) == 0) {
            return;
        }
        func_1618D0(moby);
        break;
    case 6:
        if (func_161720(moby, step) == 0 && (moby->flags & 1) == 0) {
            return;
        }
        func_1618D0(moby);
        if (func_015558(data->height, 0) != 0) {
            func_06F940(moby, 1);
        }
        break;
    case 7:
        if (func_1617D0(moby, step) != 0) {
            func_1618A0(moby);
            next = func_160C70(moby);
            func_160758(moby, moby->state, next);
        }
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
        if (func_06FB28(moby) > 3.0f) {
            func_06F940(moby, 1);
            return;
        }
        break;
    case 1:
    case 9:
        break;
    }
    data->lastState = moby->state;
    data->lastHealth = data->health;
}
