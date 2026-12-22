/* RAC5 role
 * Symbol: func_081530
 * Name: ForwardMatrixPacket
 * Kind: descriptive
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Passes a matrix slot and the address of a 64-byte matrix to
 *   func_082040 and returns nothing.
 * Evidence: func_082040 looks up the hardware address of the slot and queues
 *   the 64-byte block in the current display list. This function adds no work
 *   of its own; why the library has both entry points is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x081530; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x081530 */
void func_082040(int slot, void *matrix);

void func_081530(int slot, void *matrix)
{
    func_082040(slot, matrix);
}
