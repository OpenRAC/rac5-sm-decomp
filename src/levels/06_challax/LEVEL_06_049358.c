/* RAC5 role
 * Symbol: func_049358
 * Name: FindBestTarget
 * Kind: inferred
 * Subsystem: Combat / Target selection
 * Confidence: medium
 * Behavior: Asks func_0489D8 for one target and returns it, or null when
 *   none is found. Passes on the range, the owner, the start position, the
 *   view record, the direction, a value and a table.
 * Evidence: The result is written to a list with room for one object, which
 *   is cleared before the call. A weapon update passes a range and stores the
 *   result as its target. That the target is the best one is inferred from the
 *   limit of one.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x049358; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x049358 */
extern void func_0489D8(float scale, int owner, int count, void **out, float *pos, void *ent, float *dir, int flags, char *table);

void *func_049358(float scale, int owner, float *pos, void *ent, float *dir, int flags, char *table)
{
    void *output[4];
    output[0] = 0;
    func_0489D8(scale, owner, 1, output, pos, ent, dir, flags, table);
    return output[0];
}
