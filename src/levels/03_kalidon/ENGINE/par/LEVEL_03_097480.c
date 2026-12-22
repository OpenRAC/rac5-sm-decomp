/* RAC5 role
 * Symbol: func_097480
 * Name: PeekParticleRecordsByIndex
 * Kind: descriptive
 * Subsystem: Particles / Allocation
 * Confidence: high
 * Behavior: Tells where the next records of the particle group with the
 *   given number would be placed. Hands the address for the number of free
 *   records and the two parts of the 40-byte group entry to func_0970D8 and
 *   returns its result, the address of the records or null.
 * Evidence: D_002B314C is the group table with 40 bytes per entry; the key
 *   is at the start of an entry and the group at 0x10. func_0970D8 writes the
 *   count through the first argument.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x097480; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x097480 */
extern char D_002B314C[];
extern void *func_0970D8(int *count, void *group, void *format);

void *func_097480(int *count, int index)
{
    char *entry = D_002B314C + index * 40;
    return func_0970D8(count, entry + 16, entry);
}
