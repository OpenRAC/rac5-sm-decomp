/* RAC5 role
 * Symbol: func_148F08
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
 * Evidence: func_1490E8 and func_1491F8 test both players within 1.6 units
 *   for a different and for the same team. func_1493B0 moves the flag to its
 *   home transform and can announce it. func_149C68 applies gravity. The names
 *   of the states are interpretations.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x148F08; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x148F08 */
typedef struct {
    char prefix[0x34];
    float height;
    char padding38[0xd];
    unsigned char state;
    char padding46[0x2a];
    float timer;
} Flag;

extern int func_1490E8(Flag *flag);
extern int func_1491F8(Flag *flag);
extern void func_1493B0(Flag *flag, void *actor, int announce);
extern int func_149560(Flag *flag);
extern void func_149D70(Flag *flag);
extern int func_149C68(Flag *flag, float step);
extern void func_149EE8(Flag *flag);
extern void func_14A4B0(Flag *flag, float step);
extern void func_149DD0(Flag *flag, float step);
extern void func_14A2A0(Flag *flag);

void func_148F08(Flag *flag, float step)
{
    unsigned char state = flag->state;

    if (state == 0) {
        func_1490E8(flag);
    } else if (state == 2) {
        func_1493B0(flag, 0, 0);
    } else if (state == 1) {
        if (!func_149560(flag))
            func_149D70(flag);
    } else if (state == 3) {
        if (!func_1490E8(flag) && !func_1491F8(flag)) {
            if (10.0f < flag->timer || flag->height < -20.0f) {
                func_1493B0(flag, 0, 1);
            } else if (func_149C68(flag, step)) {
                func_149EE8(flag);
                flag->state = 4;
            }
        }
    } else if (state == 4) {
        func_14A4B0(flag, step);
        func_149DD0(flag, step);
        if (!func_1490E8(flag))
            func_1491F8(flag);
    } else if (state == 5) {
        func_149DD0(flag, step);
        if (!func_1490E8(flag) && !func_1491F8(flag) && 30.0f < flag->timer)
            func_1493B0(flag, 0, 1);
    }
    func_14A2A0(flag);
}
