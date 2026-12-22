/* RAC5 role
 * Symbol: func_08F248
 * Name: ForwardMatrixPacket
 * Kind: descriptive
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Passes a matrix slot and the address of a 64-byte matrix to
 *   func_08FD58 and returns nothing.
 * Evidence: func_08FD58 looks up the hardware address of the slot and queues
 *   the 64-byte block in the current display list. This function adds no work
 *   of its own; why the library has both entry points is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x08F248; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x08F248 */
void func_08FD58(int slot, void *matrix);

void func_08F248(int slot, void *matrix)
{
    func_08FD58(slot, matrix);
}
