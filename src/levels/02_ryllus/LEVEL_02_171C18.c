/* RAC5 role
 * Symbol: func_171C18
 * Name: DamagePlayerIfTarget
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Hit callback of the player. When the hit object is the player
 *   object, applies the hit with func_040AF8 and returns 2; for any other
 *   object returns 1.
 * Evidence: The handle is compared with D_0024CBEC. func_040AF8 passes the
 *   damage, element, hit class, point, direction and source to the damage
 *   routine of the player. The fixed result 2 replaces the value that this
 *   routine returns.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x171C18; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x171C18 */
extern int D_0024CBEC;
extern int func_040AF8(float damage, int element, int hit_class, const float *point,
                       const float *direction, void *source);

int func_171C18(float damage, int handle, int element, int hit_class, const float *point,
                const float *direction, void *source)
{
    if (handle == D_0024CBEC) {
        func_040AF8(damage, element, hit_class, point, direction, source);
        return 2;
    }
    return 1;
}
