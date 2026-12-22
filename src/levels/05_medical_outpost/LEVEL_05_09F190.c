/* RAC5 role
 * Symbol: func_09F190
 * Name: ForwardMatrixPacket
 * Kind: descriptive
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Passes a matrix slot and the address of a 64-byte matrix to
 *   func_09FD08 and returns nothing.
 * Evidence: func_09FD08 looks up the hardware address of the slot and queues
 *   the 64-byte block in the current display list. This function adds no work
 *   of its own; why the library has both entry points is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x09F190; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x09F190 */
void func_09FD08(int slot, void *matrix);

void func_09F190(int slot, void *matrix)
{
    func_09FD08(slot, matrix);
}
