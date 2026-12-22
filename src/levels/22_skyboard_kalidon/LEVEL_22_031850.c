/* RAC5 role
 * Symbol: func_031850
 * Name: DamagePlayer
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Applies a hit to the player: passes the player record D_00186D40
 *   with the damage, element, hit class, hit point, direction and source to
 *   func_031088 and returns its result.
 * Evidence: func_031088 takes the damage from the health of the player and
 *   picks the reaction; it returns 0 when the hit is ignored, 1 when it is
 *   absorbed, 2 when the player is hurt and 3 when the player is killed.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x031850; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x031850 */
extern char D_00186D40[];
extern int func_031088(void *player, float damage, int element, int hit_class,
                       const float *point, const float *direction, void *source);

int func_031850(float damage, int element, int hit_class, const float *point,
                const float *direction, void *source)
{
    return func_031088(D_00186D40, damage, element, hit_class, point, direction, source);
}
