/* RAC5 role
 * Symbol: func_192D98
 * Name: DamagePlayerCallback
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Hit callback of the player. When the hit object is the player
 *   object, applies the hit with func_038170 and returns its result; for any
 *   other object returns 1.
 * Evidence: The object is compared with D_0021CE5C. func_038170 passes the
 *   damage, element, hit class, point, direction and source to the damage
 *   routine of the player.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x192D98; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x192D98 */
extern int D_0021CE5C;
extern int func_038170(float duration, int effect, int mode, const float *position,
                       const float *axis, void *object);

int func_192D98(float duration, int key, int effect, int mode, const float *position,
                const float *axis, void *object)
{
    if (key == D_0021CE5C) {
        return func_038170(duration, effect, mode, position, axis, object);
    }
    return 1;
}
