/* RAC5 role
 * Symbol: func_036488
 * Name: DamageLocalPlayer
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Applies a hit to the local player: passes the player record
 *   D_001E4410 with the damage, element, hit class, hit point, direction and
 *   source to func_035D28 and returns its result.
 * Evidence: func_035D28 is the damage handler of a multiplayer character; it
 *   lowers the health and picks the reaction. A caller that finds dangerous
 *   ground compares the result with 3, the value for a killed player.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x036488; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x036488 */
extern char D_001E4410[];
extern int func_035D28(void *player, float damage, int element, int hit_class,
                       const float *point, const float *direction, void *source);

int func_036488(float damage, int element, int hit_class, const float *point,
                const float *direction, void *source)
{
    return func_035D28(D_001E4410, damage, element, hit_class, point, direction, source);
}
