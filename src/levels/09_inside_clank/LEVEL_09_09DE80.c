/* RAC5 role
 * Symbol: func_09DE80
 * Name: ForwardMatrixPacket
 * Kind: descriptive
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Passes a matrix slot and the address of a 64-byte matrix to
 *   func_09E9F8 and returns nothing.
 * Evidence: func_09E9F8 looks up the hardware address of the slot and queues
 *   the 64-byte block in the current display list. This function adds no work
 *   of its own; why the library has both entry points is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x09DE80; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x09DE80 */
void func_09E9F8(int slot, void *matrix);

void func_09DE80(int slot, void *matrix)
{
    func_09E9F8(slot, matrix);
}
