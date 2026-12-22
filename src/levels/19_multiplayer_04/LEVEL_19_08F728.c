/* RAC5 role
 * Symbol: func_08F728
 * Name: ForwardMatrixPacket
 * Kind: descriptive
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Passes a matrix slot and the address of a 64-byte matrix to
 *   func_090238 and returns nothing.
 * Evidence: func_090238 looks up the hardware address of the slot and queues
 *   the 64-byte block in the current display list. This function adds no work
 *   of its own; why the library has both entry points is not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x08F728; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x08F728 */
void func_090238(int slot, void *matrix);

void func_08F728(int slot, void *matrix)
{
    func_090238(slot, matrix);
}
