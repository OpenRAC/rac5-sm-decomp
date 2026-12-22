/* RAC5 role
 * Symbol: func_037508
 * Name: DamageLocalPlayer
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Applies a hit to the local player: passes the player record
 *   D_001D5390 with the damage, element, hit class, hit point, direction and
 *   source to func_036DA8 and returns its result.
 * Evidence: func_036DA8 is the damage handler of a multiplayer character; it
 *   lowers the health and picks the reaction. A caller that finds dangerous
 *   ground compares the result with 3, the value for a killed player.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x037508; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x037508 */
extern char D_001D5390[];
extern int func_036DA8(void *player, float damage, int element, int hit_class,
                       const float *point, const float *direction, void *source);

int func_037508(float damage, int element, int hit_class, const float *point,
                const float *direction, void *source)
{
    return func_036DA8(D_001D5390, damage, element, hit_class, point, direction, source);
}
