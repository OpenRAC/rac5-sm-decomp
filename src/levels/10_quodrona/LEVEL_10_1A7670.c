/* RAC5 role
 * Symbol: func_1A7670
 * Name: DamagePlayerCallback
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Hit callback of the player. When the hit object is the player
 *   object, applies the hit with func_03A378 and returns its result; for any
 *   other object returns 1.
 * Evidence: The object is compared with D_0023EADC. func_03A378 passes the
 *   damage, element, hit class, point, direction and source to the damage
 *   routine of the player.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1A7670; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1A7670 */
extern int D_0023EADC;
extern int func_03A378(float duration, int effect, int mode, const float *position,
                       const float *axis, void *object);

int func_1A7670(float duration, int key, int effect, int mode, const float *position,
                const float *axis, void *object)
{
    if (key == D_0023EADC) {
        return func_03A378(duration, effect, mode, position, axis, object);
    }
    return 1;
}
