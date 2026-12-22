/* RAC5 role
 * Symbol: func_08EEA8
 * Name: ForwardMatrixPacket
 * Kind: descriptive
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Passes a matrix slot and the address of a 64-byte matrix to
 *   func_08F9B8 and returns nothing.
 * Evidence: func_08F9B8 looks up the hardware address of the slot and queues
 *   the 64-byte block in the current display list. This function adds no work
 *   of its own; why the library has both entry points is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x08EEA8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x08EEA8 */
void func_08F9B8(int slot, void *matrix);

void func_08EEA8(int slot, void *matrix)
{
    func_08F9B8(slot, matrix);
}
