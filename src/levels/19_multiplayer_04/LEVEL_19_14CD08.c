/* RAC5 role
 * Symbol: func_14CD08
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
 * Evidence: func_14CEE8 and func_14CFF8 test both players within 1.6 units
 *   for a different and for the same team. func_14D1B0 moves the flag to its
 *   home transform and can announce it. func_14DA68 applies gravity. The names
 *   of the states are interpretations.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x14CD08; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x14CD08 */
typedef struct {
    char prefix[0x34];
    float height;
    char padding38[0xd];
    unsigned char state;
    char padding46[0x2a];
    float timer;
} Flag;

extern int func_14CEE8(Flag *flag);
extern int func_14CFF8(Flag *flag);
extern void func_14D1B0(Flag *flag, void *actor, int announce);
extern int func_14D360(Flag *flag);
extern void func_14DB70(Flag *flag);
extern int func_14DA68(Flag *flag, float step);
extern void func_14DCE8(Flag *flag);
extern void func_14E2B0(Flag *flag, float step);
extern void func_14DBD0(Flag *flag, float step);
extern void func_14E0A0(Flag *flag);

void func_14CD08(Flag *flag, float step)
{
    unsigned char state = flag->state;

    if (state == 0) {
        func_14CEE8(flag);
    } else if (state == 2) {
        func_14D1B0(flag, 0, 0);
    } else if (state == 1) {
        if (!func_14D360(flag))
            func_14DB70(flag);
    } else if (state == 3) {
        if (!func_14CEE8(flag) && !func_14CFF8(flag)) {
            if (10.0f < flag->timer || flag->height < -20.0f) {
                func_14D1B0(flag, 0, 1);
            } else if (func_14DA68(flag, step)) {
                func_14DCE8(flag);
                flag->state = 4;
            }
        }
    } else if (state == 4) {
        func_14E2B0(flag, step);
        func_14DBD0(flag, step);
        if (!func_14CEE8(flag))
            func_14CFF8(flag);
    } else if (state == 5) {
        func_14DBD0(flag, step);
        if (!func_14CEE8(flag) && !func_14CFF8(flag) && 30.0f < flag->timer)
            func_14D1B0(flag, 0, 1);
    }
    func_14E0A0(flag);
}
