/* RAC5 role
 * Symbol: func_090650
 * Name: PeekParticleRecordsByIndex
 * Kind: descriptive
 * Subsystem: Particles / Allocation
 * Confidence: high
 * Behavior: Tells where the next records of the particle group with the
 *   given number would be placed. Hands the address for the number of free
 *   records and the two parts of the 40-byte group entry to func_0902A8 and
 *   returns its result, the address of the records or null.
 * Evidence: D_0026418C is the group table with 40 bytes per entry; the key
 *   is at the start of an entry and the group at 0x10. func_0902A8 writes the
 *   count through the first argument.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x090650; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x090650 */
extern char D_0026418C[];
extern void *func_0902A8(int *count, void *group, void *format);

void *func_090650(int *count, int index)
{
    char *entry = D_0026418C + index * 40;
    return func_0902A8(count, entry + 16, entry);
}
