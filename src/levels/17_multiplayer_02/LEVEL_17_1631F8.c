/* RAC5 role
 * Symbol: func_1631F8
 * Name: UpdatePowerupUpgrade
 * Kind: descriptive
 * Subsystem: Moby / PowerupUpgrade
 * Confidence: high
 * Behavior: Runs the state handler of the weapon upgrade pickup; state 5
 *   waits for its timer, then removes the object.
 * Evidence: It is the registered update callback of the class PowerupMod and
 *   update callback of the class PowerupUpgrade
 *   (config/levels/class_callbacks.tsv). Its case table has 6 entries. The
 *   meaning of the single states is read from the called functions only.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1631F8; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1631F8 */
struct PowerupData {
    char pad00[0x5C];
    float timer;
};

struct Moby {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x12];
    struct PowerupData *data;
};

extern void func_163838(struct Moby *moby);
extern void func_163478(struct Moby *moby);
extern void func_163588(struct Moby *moby);
extern void func_1635D0(struct Moby *moby);
extern void func_06FF78(struct Moby *moby, int now);

void func_1631F8(struct Moby *moby)
{
    struct PowerupData *data;

    switch (moby->state) {
    case 0:
        func_163838(moby);
        break;
    case 1:
        func_163478(moby);
        break;
    case 3:
        func_163588(moby);
        break;
    case 2:
        func_1635D0(moby);
        break;
    case 5:
        data = moby->data;
        data->timer -= 1.0f;
        if (data->timer <= 0.0f) {
            func_06FF78(moby, 1);
        }
        break;
    case 4:
        break;
    }
}
