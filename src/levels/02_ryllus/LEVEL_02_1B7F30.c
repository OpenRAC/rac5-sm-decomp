/* RAC5 role
 * Symbol: func_1B7F30
 * Name: DamagePlayerCallback
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Hit callback of the player. When the hit object is the player
 *   object, applies the hit with func_040AF8 and returns its result; for any
 *   other object returns 1.
 * Evidence: The object is compared with D_0024CBEC. func_040AF8 passes the
 *   damage, element, hit class, point, direction and source to the damage
 *   routine of the player.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1B7F30; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1B7F30 */
extern int D_0024CBEC;
extern int func_040AF8(float duration, int effect, int mode, const float *position,
                       const float *axis, void *object);

int func_1B7F30(float duration, int key, int effect, int mode, const float *position,
                const float *axis, void *object)
{
    if (key == D_0024CBEC) {
        return func_040AF8(duration, effect, mode, position, axis, object);
    }
    return 1;
}
