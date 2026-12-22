/* RAC5 role
 * Symbol: func_1369B0
 * Name: UpdateAirRaceInvitation
 * Kind: descriptive
 * Subsystem: Moby / AirRaceInvitation
 * Confidence: high
 * Behavior: Updates the air race invitation: runs the handler of the current
 *   state once its two records exist.
 * Evidence: It is the registered update callback of the class
 *   AirRaceInvitation (config/levels/class_callbacks.tsv). Its case table has
 *   5 entries. The meaning of the single states is read from the called
 *   functions only.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x1369B0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x1369B0 */
struct Moby {
    char pad00[0x45];
    unsigned char state;
    char pad46[0xE];
    void *vars;
    void *data;
};

extern struct {
    unsigned char value;
} D_002FE328;
extern struct {
    int value;
} D_001ED970;
extern void func_136EE8(struct Moby *moby);
extern void func_136BC0(struct Moby *moby);
extern void func_136B90(struct Moby *moby);
extern void func_136AB8(struct Moby *moby, unsigned char from, unsigned char to);
extern void func_11FBB8(int level);
extern int func_0193B8(int a, int b);
extern void func_016B98(void);

void func_1369B0(struct Moby *moby)
{
    void *vars = moby->vars;
    void *data = moby->data;

    if (vars != 0 && data != 0) {
        func_136EE8(moby);
        switch (moby->state) {
        case 0:
            func_136AB8(moby, moby->state, 1);
            break;
        case 1:
            func_136BC0(moby);
            break;
        case 2:
            func_136B90(moby);
            break;
        case 3:
            if (D_002FE328.value == 5) {
                func_136AB8(moby, moby->state, 1);
            } else {
                func_11FBB8(D_002FE328.value);
                if (D_001ED970.value == 3) {
                    func_0193B8(22, 1);
                } else if (D_001ED970.value == 23) {
                    func_016B98();
                } else {
                    func_136AB8(moby, moby->state, 1);
                }
            }
            break;
        case 4:
            break;
        }
    }
}
