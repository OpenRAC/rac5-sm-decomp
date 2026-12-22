/* RAC5 role
 * Symbol: func_09F780
 * Name: PeekParticleRecordsByIndex
 * Kind: descriptive
 * Subsystem: Particles / Allocation
 * Confidence: high
 * Behavior: Tells where the next records of the particle group with the
 *   given number would be placed. Hands the address for the number of free
 *   records and the two parts of the 40-byte group entry to func_09F3C8 and
 *   returns its result, the address of the records or null.
 * Evidence: D_002E754C is the group table with 40 bytes per entry; the key
 *   is at the start of an entry and the group at 0x10. func_09F3C8 writes the
 *   count through the first argument.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x09F780; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x09F780 */
extern char D_002E754C[];
extern void *func_09F3C8(int *count, void *group, void *format);

void *func_09F780(int *count, int index)
{
    char *entry = D_002E754C + index * 40;
    return func_09F3C8(count, entry + 16, entry);
}
