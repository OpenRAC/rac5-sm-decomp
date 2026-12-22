/* RAC5 role
 * Symbol: func_17BC08
 * Name: DamagePlayerCallback
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Hit callback of the player. When the hit object is the player
 *   object, applies the hit with func_034D38 and returns its result; for any
 *   other object returns 1.
 * Evidence: The object is compared with D_002015DC. func_034D38 passes the
 *   damage, element, hit class, point, direction and source to the damage
 *   routine of the player.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x17BC08; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x17BC08 */
extern int D_002015DC;
extern int func_034D38(float duration, int effect, int mode, const float *position,
                       const float *axis, void *object);

int func_17BC08(float duration, int key, int effect, int mode, const float *position,
                const float *axis, void *object)
{
    if (key == D_002015DC) {
        return func_034D38(duration, effect, mode, position, axis, object);
    }
    return 1;
}
