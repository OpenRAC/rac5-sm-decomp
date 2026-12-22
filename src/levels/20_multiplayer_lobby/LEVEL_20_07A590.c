/* RAC5 role
 * Symbol: func_07A590
 * Name: ForwardMatrixPacket
 * Kind: descriptive
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Passes a matrix slot and the address of a 64-byte matrix to
 *   func_07B0A0 and returns nothing.
 * Evidence: func_07B0A0 looks up the hardware address of the slot and queues
 *   the 64-byte block in the current display list. This function adds no work
 *   of its own; why the library has both entry points is not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x07A590; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x07A590 */
void func_07B0A0(int slot, void *matrix);

void func_07A590(int slot, void *matrix)
{
    func_07B0A0(slot, matrix);
}
