/* RAC5 role
 * Symbol: func_14E5A8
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
 * Evidence: func_14E788 and func_14E898 test both players within 1.6 units
 *   for a different and for the same team. func_14EA50 moves the flag to its
 *   home transform and can announce it. func_14F308 applies gravity. The names
 *   of the states are interpretations.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x14E5A8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x14E5A8 */
typedef struct {
    char prefix[0x34];
    float height;
    char padding38[0xd];
    unsigned char state;
    char padding46[0x2a];
    float timer;
} Flag;

extern int func_14E788(Flag *flag);
extern int func_14E898(Flag *flag);
extern void func_14EA50(Flag *flag, void *actor, int announce);
extern int func_14EC00(Flag *flag);
extern void func_14F410(Flag *flag);
extern int func_14F308(Flag *flag, float step);
extern void func_14F588(Flag *flag);
extern void func_14FB50(Flag *flag, float step);
extern void func_14F470(Flag *flag, float step);
extern void func_14F940(Flag *flag);

void func_14E5A8(Flag *flag, float step)
{
    unsigned char state = flag->state;

    if (state == 0) {
        func_14E788(flag);
    } else if (state == 2) {
        func_14EA50(flag, 0, 0);
    } else if (state == 1) {
        if (!func_14EC00(flag))
            func_14F410(flag);
    } else if (state == 3) {
        if (!func_14E788(flag) && !func_14E898(flag)) {
            if (10.0f < flag->timer || flag->height < -20.0f) {
                func_14EA50(flag, 0, 1);
            } else if (func_14F308(flag, step)) {
                func_14F588(flag);
                flag->state = 4;
            }
        }
    } else if (state == 4) {
        func_14FB50(flag, step);
        func_14F470(flag, step);
        if (!func_14E788(flag))
            func_14E898(flag);
    } else if (state == 5) {
        func_14F470(flag, step);
        if (!func_14E788(flag) && !func_14E898(flag) && 30.0f < flag->timer)
            func_14EA50(flag, 0, 1);
    }
    func_14F940(flag);
}
