/* RAC5 role
 * Symbol: func_040AF8
 * Name: DamagePlayer
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Applies a hit to the player: passes the player record D_0024C650
 *   with the damage, element, hit class, hit point, direction and source to
 *   func_040330 and returns its result.
 * Evidence: func_040330 takes the damage from the health of the player and
 *   picks the reaction; it returns 0 when the hit is ignored, 1 when it is
 *   absorbed, 2 when the player is hurt and 3 when the player is killed.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x040AF8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x040AF8 */
extern char D_0024C650[];
extern int func_040330(void *player, float damage, int element, int hit_class,
                       const float *point, const float *direction, void *source);

int func_040AF8(float damage, int element, int hit_class, const float *point,
                const float *direction, void *source)
{
    return func_040330(D_0024C650, damage, element, hit_class, point, direction, source);
}
