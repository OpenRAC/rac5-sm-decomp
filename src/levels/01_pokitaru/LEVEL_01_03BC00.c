/* RAC5 role
 * Symbol: func_03BC00
 * Name: DamagePlayer
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Applies a hit to the player: passes the player record D_00235140
 *   with the damage, element, hit class, hit point, direction and source to
 *   func_03B438 and returns its result.
 * Evidence: func_03B438 takes the damage from the health of the player and
 *   picks the reaction; it returns 0 when the hit is ignored, 1 when it is
 *   absorbed, 2 when the player is hurt and 3 when the player is killed.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x03BC00; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x03BC00 */
extern char D_00235140[];
extern int func_03B438(void *player, float damage, int element, int hit_class,
                       const float *point, const float *direction, void *source);

int func_03BC00(float damage, int element, int hit_class, const float *point,
                const float *direction, void *source)
{
    return func_03B438(D_00235140, damage, element, hit_class, point, direction, source);
}
