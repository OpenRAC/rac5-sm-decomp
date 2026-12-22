/* RAC5 role
 * Symbol: func_07B678
 * Name: PeekParticleRecordsByIndex
 * Kind: descriptive
 * Subsystem: Particles / Allocation
 * Confidence: high
 * Behavior: Tells where the next records of the particle group with the
 *   given number would be placed. Hands the address for the number of free
 *   records and the two parts of the 40-byte group entry to func_07B2D0 and
 *   returns its result, the address of the records or null.
 * Evidence: D_001B030C is the group table with 40 bytes per entry; the key
 *   is at the start of an entry and the group at 0x10. func_07B2D0 writes the
 *   count through the first argument.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x07B678, LEVEL_21.REL + 0x07B678; 9
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x07B678 */
extern char D_001B030C[];
extern void *func_07B2D0(int *count, void *group, void *format);

void *func_07B678(int *count, int index)
{
    char *entry = D_001B030C + index * 40;
    return func_07B2D0(count, entry + 16, entry);
}
