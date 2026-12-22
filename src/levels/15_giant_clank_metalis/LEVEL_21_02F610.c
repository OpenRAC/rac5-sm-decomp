/* RAC5 role
 * Symbol: func_02F610
 * Name: DamagePlayer
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Applies a hit to the player: passes the player record D_0017D2C0
 *   with the damage, element, hit class, hit point, direction and source to
 *   func_02EE48 and returns its result.
 * Evidence: func_02EE48 takes the damage from the health of the player and
 *   picks the reaction; it returns 0 when the hit is ignored, 1 when it is
 *   absorbed, 2 when the player is hurt and 3 when the player is killed.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x02F610; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x02F610 */
extern char D_0017D2C0[];
extern int func_02EE48(void *player, float damage, int element, int hit_class,
                       const float *point, const float *direction, void *source);

int func_02F610(float damage, int element, int hit_class, const float *point,
                const float *direction, void *source)
{
    return func_02EE48(D_0017D2C0, damage, element, hit_class, point, direction, source);
}
