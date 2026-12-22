/* RAC5 role
 * Symbol: func_17BAB0
 * Name: UpdateDerbyPowerupHealth
 * Kind: descriptive
 * Subsystem: Moby / DerbyPowerupHealth
 * Confidence: high
 * Behavior: Runs the state handler of the derby health pickup; state 4 waits
 *   for its timer, then removes the object.
 * Evidence: It is the registered update callback of the class
 *   DerbyPowerupHealth (config/levels/class_callbacks.tsv). Its case table has
 *   5 entries. The meaning of the single states is read from the called
 *   functions only.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x17BAB0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x17BAB0 */
struct PowerupData {
    char pad00[0x58];
    float timer;
};

struct Moby {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x12];
    struct PowerupData *data;
};

extern void func_17BBF0(struct Moby *moby);
extern void func_17BD68(struct Moby *moby);
extern void func_17BE58(struct Moby *moby);
extern void func_17BF38(struct Moby *moby);
extern void func_0845F8(struct Moby *moby, int now);

void func_17BAB0(struct Moby *moby)
{
    struct PowerupData *data;

    switch (moby->state) {
    case 0:
        func_17BBF0(moby);
        break;
    case 1:
        func_17BD68(moby);
        break;
    case 2:
        func_17BE58(moby);
        break;
    case 3:
        func_17BF38(moby);
        break;
    case 4:
        data = moby->data;
        data->timer -= 1.0f;
        if (data->timer <= 0.0f) {
            func_0845F8(moby, 1);
        }
        break;
    }
}
