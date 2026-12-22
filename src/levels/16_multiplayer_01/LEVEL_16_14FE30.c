/* RAC5 role
 * Symbol: func_14FE30
 * Name: UpdateFlagState
 * Kind: inferred
 * Subsystem: Multiplayer / Capture the flag
 * Confidence: medium
 * Behavior: Runs one step of a flag according to its state byte. State 0
 *   looks for a player who takes it, state 1 follows the carrier or handles
 *   its loss, state 2 returns the flag at once, state 3 lets it fall until it
 *   lands, state 4 settles it and state 5 waits. A flag in state 3, 4 or 5 can
 *   be taken or returned by a nearby player, and a timer over 10 or 30 or a
 *   low height sends it home.
 * Evidence: func_150010 and func_150120 test both players within 1.6 units
 *   for a different and for the same team. func_1502D8 moves the flag to its
 *   home transform and can announce it. func_150B90 applies gravity. The names
 *   of the states are interpretations.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x14FE30; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x14FE30 */
typedef struct {
    char prefix[0x34];
    float height;
    char padding38[0xd];
    unsigned char state;
    char padding46[0x2a];
    float timer;
} Flag;

extern int func_150010(Flag *flag);
extern int func_150120(Flag *flag);
extern void func_1502D8(Flag *flag, void *actor, int announce);
extern int func_150488(Flag *flag);
extern void func_150C98(Flag *flag);
extern int func_150B90(Flag *flag, float step);
extern void func_150E10(Flag *flag);
extern void func_1513D8(Flag *flag, float step);
extern void func_150CF8(Flag *flag, float step);
extern void func_1511C8(Flag *flag);

void func_14FE30(Flag *flag, float step)
{
    unsigned char state = flag->state;

    if (state == 0) {
        func_150010(flag);
    } else if (state == 2) {
        func_1502D8(flag, 0, 0);
    } else if (state == 1) {
        if (!func_150488(flag))
            func_150C98(flag);
    } else if (state == 3) {
        if (!func_150010(flag) && !func_150120(flag)) {
            if (10.0f < flag->timer || flag->height < -20.0f) {
                func_1502D8(flag, 0, 1);
            } else if (func_150B90(flag, step)) {
                func_150E10(flag);
                flag->state = 4;
            }
        }
    } else if (state == 4) {
        func_1513D8(flag, step);
        func_150CF8(flag, step);
        if (!func_150010(flag))
            func_150120(flag);
    } else if (state == 5) {
        func_150CF8(flag, step);
        if (!func_150010(flag) && !func_150120(flag) && 30.0f < flag->timer)
            func_1502D8(flag, 0, 1);
    }
    func_1511C8(flag);
}
