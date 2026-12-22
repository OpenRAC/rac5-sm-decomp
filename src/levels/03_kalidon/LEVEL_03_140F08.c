/* RAC5 role
 * Symbol: func_140F08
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
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x140F08; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x140F08 */
struct Moby {
    char pad00[0x45];
    unsigned char state;
    char pad46[0xE];
    void *vars;
    void *data;
};

extern struct {
    unsigned char value;
} D_00347D68;
extern struct {
    int value;
} D_002336F0;
extern void func_141440(struct Moby *moby);
extern void func_141118(struct Moby *moby);
extern void func_1410E8(struct Moby *moby);
extern void func_141010(struct Moby *moby, unsigned char from, unsigned char to);
extern void func_12CF88(int level);
extern int func_01A610(int a, int b);
extern void func_017B10(void);

void func_140F08(struct Moby *moby)
{
    void *vars = moby->vars;
    void *data = moby->data;

    if (vars != 0 && data != 0) {
        func_141440(moby);
        switch (moby->state) {
        case 0:
            func_141010(moby, moby->state, 1);
            break;
        case 1:
            func_141118(moby);
            break;
        case 2:
            func_1410E8(moby);
            break;
        case 3:
            if (D_00347D68.value == 5) {
                func_141010(moby, moby->state, 1);
            } else {
                func_12CF88(D_00347D68.value);
                if (D_002336F0.value == 3) {
                    func_01A610(22, 1);
                } else if (D_002336F0.value == 23) {
                    func_017B10();
                } else {
                    func_141010(moby, moby->state, 1);
                }
            }
            break;
        case 4:
            break;
        }
    }
}
