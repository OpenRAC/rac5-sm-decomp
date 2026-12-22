/* RAC5 role
 * Symbol: func_16A568
 * Name: SetPowerCellSpawnerState
 * Kind: inferred
 * Subsystem: Moby / PowerCellSpawner
 * Confidence: medium
 * Behavior: Changes the state of the power cell spawner and does the entry
 *   action of the new state.
 * Evidence: Its case table has 5 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x16A568; one complete USA placement
 */

/* LEVEL_16.REL:0x16A568 */
struct Target {
    char pad00[0x102];
    short timer;
};

struct SpawnerData {
    struct Target *target;
    char pad04[8];
    struct Moby *cell;
    int count;
    int field14;
    int field18;
    unsigned int flags;
};

struct Moby {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x12];
    struct SpawnerData *data;
};

extern void func_06F940(struct Moby *moby, int now);
extern void func_166878(struct Moby *moby, int arg);
extern int func_0383A8(struct Target *target);

void func_16A568(struct Moby *moby, unsigned char state)
{
    struct SpawnerData *data = moby->data;

    if (moby->state != state) {
        switch (state) {
        case 0:
            data->count = 0;
            if (moby->state == 3 && data->cell != 0) {
                func_06F940(data->cell, 1);
            }
            data->cell = 0;
            break;
        case 1:
            data->count = 0;
            break;
        case 2:
            data->flags |= 1;
            func_166878(data->cell, 0);
            break;
        case 3:
            data->field18 = 0;
            data->field14 = 0;
            break;
        case 4:
            if (data->target != 0 && func_0383A8(data->target) == 0) {
                data->target->timer = 20;
            }
            break;
        }
        moby->state = state;
    }
}
