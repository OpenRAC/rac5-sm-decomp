/* RAC5 role
 * Symbol: func_166598
 * Name: DamagePlayerIfTarget
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Hit callback of the player. When the hit object is the player
 *   object, applies the hit with func_03D690 and returns 2; for any other
 *   object returns 1.
 * Evidence: The handle is compared with D_0024FEEC. func_03D690 passes the
 *   damage, element, hit class, point, direction and source to the damage
 *   routine of the player. The fixed result 2 replaces the value that this
 *   routine returns.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x166598; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x166598 */
extern int D_0024FEEC;
extern int func_03D690(float damage, int element, int hit_class, const float *point,
                       const float *direction, void *source);

int func_166598(float damage, int handle, int element, int hit_class, const float *point,
                const float *direction, void *source)
{
    if (handle == D_0024FEEC) {
        func_03D690(damage, element, hit_class, point, direction, source);
        return 2;
    }
    return 1;
}
