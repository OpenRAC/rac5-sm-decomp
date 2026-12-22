/* RAC5 role
 * Symbol: func_1B0670
 * Name: DamagePlayerCallback
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Hit callback of the player. When the hit object is the player
 *   object, applies the hit with func_039E80 and returns its result; for any
 *   other object returns 1.
 * Evidence: The object is compared with D_0025055C. func_039E80 passes the
 *   damage, element, hit class, point, direction and source to the damage
 *   routine of the player.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1B0670; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1B0670 */
extern int D_0025055C;
extern int func_039E80(float duration, int effect, int mode, const float *position,
                       const float *axis, void *object);

int func_1B0670(float duration, int key, int effect, int mode, const float *position,
                const float *axis, void *object)
{
    if (key == D_0025055C) {
        return func_039E80(duration, effect, mode, position, axis, object);
    }
    return 1;
}
