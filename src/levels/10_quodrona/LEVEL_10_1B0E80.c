/* RAC5 role
 * Symbol: func_1B0E80
 * Name: WakeSentryTurret
 * Kind: descriptive
 * Subsystem: Enemies / Sentry turret
 * Confidence: medium
 * Behavior: When the turret is in state 1 it is switched to state 2 with
 *   func_1B03E0. In any other state nothing happens.
 * Evidence: The activation function of SentryTurret01 (LEVEL_10:0x1AF7C0)
 *   gives this function to the parent object as the callback for the turret
 *   and also calls it at once when there is no parent. func_1B03E0 selects
 *   among six cases with the same value. What state 2 looks like in the game
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1B0E80; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1B0E80 */
typedef struct {
    char pad00[0x45];
    unsigned char state;
} Obj;

extern void func_1B03E0(Obj *o, unsigned char state);

void func_1B0E80(Obj *o)
{
    if (o->state == 1) {
        func_1B03E0(o, 2);
    }
}
