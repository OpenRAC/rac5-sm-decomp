/* RAC5 role
 * Symbol: func_090408
 * Name: PeekParticleRecordsByIndex
 * Kind: descriptive
 * Subsystem: Particles / Allocation
 * Confidence: high
 * Behavior: Tells where the next records of the particle group with the
 *   given number would be placed. Hands the address for the number of free
 *   records and the two parts of the 40-byte group entry to func_090060 and
 *   returns its result, the address of the records or null.
 * Evidence: D_0028504C is the group table with 40 bytes per entry; the key
 *   is at the start of an entry and the group at 0x10. func_090060 writes the
 *   count through the first argument.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x090408; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x090408 */
extern char D_0028504C[];
extern void *func_090060(int *count, void *group, void *format);

void *func_090408(int *count, int index)
{
    char *entry = D_0028504C + index * 40;
    return func_090060(count, entry + 16, entry);
}
