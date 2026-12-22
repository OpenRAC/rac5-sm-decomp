/* RAC5 role
 * Symbol: func_035130
 * Name: DamagePlayer
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Applies a hit to the player: passes the player record D_002025C0
 *   with the damage, element, hit class, hit point, direction and source to
 *   func_034968 and returns its result.
 * Evidence: func_034968 takes the damage from the health of the player and
 *   picks the reaction; it returns 0 when the hit is ignored, 1 when it is
 *   absorbed, 2 when the player is hurt and 3 when the player is killed.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x035130; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x035130 */
extern char D_002025C0[];
extern int func_034968(void *player, float damage, int element, int hit_class,
                       const float *point, const float *direction, void *source);

int func_035130(float damage, int element, int hit_class, const float *point,
                const float *direction, void *source)
{
    return func_034968(D_002025C0, damage, element, hit_class, point, direction, source);
}
