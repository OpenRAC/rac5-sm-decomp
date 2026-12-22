/* RAC5 role
 * Symbol: func_131C78
 * Name: DamagePlayerCallback
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Hit callback of the player. When the hit object is the player
 *   object, applies the hit with func_031850 and returns its result; for any
 *   other object returns 1.
 * Evidence: The object is compared with D_001872DC. func_031850 passes the
 *   damage, element, hit class, point, direction and source to the damage
 *   routine of the player.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x131C78; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x131C78 */
extern int D_001872DC;
extern int func_031850(float duration, int effect, int mode, const float *position,
                       const float *axis, void *object);

int func_131C78(float duration, int key, int effect, int mode, const float *position,
                const float *axis, void *object)
{
    if (key == D_001872DC) {
        return func_031850(duration, effect, mode, position, axis, object);
    }
    return 1;
}
