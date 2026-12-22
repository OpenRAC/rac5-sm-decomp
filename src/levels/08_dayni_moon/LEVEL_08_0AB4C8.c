/* RAC5 role
 * Symbol: func_0AB4C8
 * Name: ForwardMatrixPacket
 * Kind: descriptive
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Passes a matrix slot and the address of a 64-byte matrix to
 *   func_0AC040 and returns nothing.
 * Evidence: func_0AC040 looks up the hardware address of the slot and queues
 *   the 64-byte block in the current display list. This function adds no work
 *   of its own; why the library has both entry points is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0AB4C8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0AB4C8 */
void func_0AC040(int slot, void *matrix);

void func_0AB4C8(int slot, void *matrix)
{
    func_0AC040(slot, matrix);
}
