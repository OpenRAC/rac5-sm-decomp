/* RAC5 role
 * Symbol: func_036F48
 * Name: DamageLocalPlayer
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Applies a hit to the local player: passes the player record
 *   D_001E4210 with the damage, element, hit class, hit point, direction and
 *   source to func_0367E8 and returns its result.
 * Evidence: func_0367E8 is the damage handler of a multiplayer character; it
 *   lowers the health and picks the reaction. A caller that finds dangerous
 *   ground compares the result with 3, the value for a killed player.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x036F48; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x036F48 */
extern char D_001E4210[];
extern int func_0367E8(void *player, float damage, int element, int hit_class,
                       const float *point, const float *direction, void *source);

int func_036F48(float damage, int element, int hit_class, const float *point,
                const float *direction, void *source)
{
    return func_0367E8(D_001E4210, damage, element, hit_class, point, direction, source);
}
