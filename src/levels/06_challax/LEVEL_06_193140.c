/* RAC5 role
 * Symbol: func_193140
 * Name: DamagePlayerCallback
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Hit callback of the player. When the hit object is the player
 *   object, applies the hit with func_0383B8 and returns its result; for any
 *   other object returns 1.
 * Evidence: The object is compared with D_0022245C. func_0383B8 passes the
 *   damage, element, hit class, point, direction and source to the damage
 *   routine of the player.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x193140; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x193140 */
extern int D_0022245C;
extern int func_0383B8(float duration, int effect, int mode, const float *position,
                       const float *axis, void *object);

int func_193140(float duration, int key, int effect, int mode, const float *position,
                const float *axis, void *object)
{
    if (key == D_0022245C) {
        return func_0383B8(duration, effect, mode, position, axis, object);
    }
    return 1;
}
