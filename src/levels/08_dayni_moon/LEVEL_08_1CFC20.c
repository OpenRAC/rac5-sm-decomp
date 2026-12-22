/* RAC5 role
 * Symbol: func_1CFC20
 * Name: DamagePlayerCallback
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Hit callback of the player. When the hit object is the player
 *   object, applies the hit with func_040D98 and returns its result; for any
 *   other object returns 1.
 * Evidence: The object is compared with D_0028496C. func_040D98 passes the
 *   damage, element, hit class, point, direction and source to the damage
 *   routine of the player.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1CFC20; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1CFC20 */
extern int D_0028496C;
extern int func_040D98(float duration, int effect, int mode, const float *position,
                       const float *axis, void *object);

int func_1CFC20(float duration, int key, int effect, int mode, const float *position,
                const float *axis, void *object)
{
    if (key == D_0028496C) {
        return func_040D98(duration, effect, mode, position, axis, object);
    }
    return 1;
}
