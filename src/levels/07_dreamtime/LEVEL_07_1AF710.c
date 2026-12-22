/* RAC5 role
 * Symbol: func_1AF710
 * Name: DamagePlayerCallback
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Hit callback of the player. When the hit object is the player
 *   object, applies the hit with func_03C170 and returns its result; for any
 *   other object returns 1.
 * Evidence: The object is compared with D_0024AFDC. func_03C170 passes the
 *   damage, element, hit class, point, direction and source to the damage
 *   routine of the player.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1AF710; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1AF710 */
extern int D_0024AFDC;
extern int func_03C170(float duration, int effect, int mode, const float *position,
                       const float *axis, void *object);

int func_1AF710(float duration, int key, int effect, int mode, const float *position,
                const float *axis, void *object)
{
    if (key == D_0024AFDC) {
        return func_03C170(duration, effect, mode, position, axis, object);
    }
    return 1;
}
