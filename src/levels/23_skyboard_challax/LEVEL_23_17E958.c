/* RAC5 role
 * Symbol: func_17E958
 * Name: DamagePlayerCallback
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Hit callback of the player. When the hit object is the player
 *   object, applies the hit with func_035130 and returns its result; for any
 *   other object returns 1.
 * Evidence: The object is compared with D_00202B5C. func_035130 passes the
 *   damage, element, hit class, point, direction and source to the damage
 *   routine of the player.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x17E958; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x17E958 */
extern int D_00202B5C;
extern int func_035130(float duration, int effect, int mode, const float *position,
                       const float *axis, void *object);

int func_17E958(float duration, int key, int effect, int mode, const float *position,
                const float *axis, void *object)
{
    if (key == D_00202B5C) {
        return func_035130(duration, effect, mode, position, axis, object);
    }
    return 1;
}
