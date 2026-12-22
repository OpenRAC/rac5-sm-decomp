/* RAC5 role
 * Symbol: func_09A448
 * Name: ForwardMatrixPacket
 * Kind: descriptive
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Passes a matrix slot and the address of a 64-byte matrix to
 *   func_09AFC0 and returns nothing.
 * Evidence: func_09AFC0 looks up the hardware address of the slot and queues
 *   the 64-byte block in the current display list. This function adds no work
 *   of its own; why the library has both entry points is not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x09A448; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x09A448 */
void func_09AFC0(int slot, void *matrix);

void func_09A448(int slot, void *matrix)
{
    func_09AFC0(slot, matrix);
}
