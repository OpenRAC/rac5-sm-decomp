/* RAC5 role
 * Symbol: func_1A9118
 * Name: DamagePlayerCallback
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Hit callback of the player. When the hit object is the player
 *   object, applies the hit with func_03D690 and returns its result; for any
 *   other object returns 1.
 * Evidence: The object is compared with D_0024FEEC. func_03D690 passes the
 *   damage, element, hit class, point, direction and source to the damage
 *   routine of the player.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1A9118; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1A9118 */
extern int D_0024FEEC;
extern int func_03D690(float duration, int effect, int mode, const float *position,
                       const float *axis, void *object);

int func_1A9118(float duration, int key, int effect, int mode, const float *position,
                const float *axis, void *object)
{
    if (key == D_0024FEEC) {
        return func_03D690(duration, effect, mode, position, axis, object);
    }
    return 1;
}
