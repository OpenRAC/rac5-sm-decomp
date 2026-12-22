/* RAC5 role
 * Symbol: func_031F98
 * Name: DamageLocalPlayer
 * Kind: descriptive
 * Subsystem: Combat / Damage
 * Confidence: high
 * Behavior: Applies a hit to the local player: passes the player record
 *   D_0013BA10 with the damage, element, hit class, hit point, direction and
 *   source to func_031838 and returns its result.
 * Evidence: func_031838 is the damage handler of a multiplayer character; it
 *   lowers the health and picks the reaction. A caller that finds dangerous
 *   ground compares the result with 3, the value for a killed player.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x031F98; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x031F98 */
extern char D_0013BA10[];
extern int func_031838(void *player, float damage, int element, int hit_class,
                       const float *point, const float *direction, void *source);

int func_031F98(float damage, int element, int hit_class, const float *point,
                const float *direction, void *source)
{
    return func_031838(D_0013BA10, damage, element, hit_class, point, direction, source);
}
