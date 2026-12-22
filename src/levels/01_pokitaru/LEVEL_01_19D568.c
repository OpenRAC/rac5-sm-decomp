/* RAC5 role
 * Symbol: func_19D568
 * Name: DamagePlayerCallback
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Hit callback of the player. When the hit object is the player
 *   object, applies the hit with func_03BC00 and returns its result; for any
 *   other object returns 1.
 * Evidence: The object is compared with D_002356DC. func_03BC00 passes the
 *   damage, element, hit class, point, direction and source to the damage
 *   routine of the player.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x19D568; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x19D568 */
extern int D_002356DC;
extern int func_03BC00(float duration, int effect, int mode, const float *position,
                       const float *axis, void *object);

int func_19D568(float duration, int key, int effect, int mode, const float *position,
                const float *axis, void *object)
{
    if (key == D_002356DC) {
        return func_03BC00(duration, effect, mode, position, axis, object);
    }
    return 1;
}
