/* RAC5 role
 * Symbol: func_005EF8
 * Name: ForwardMatrixPacket
 * Kind: descriptive
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Passes a matrix slot and the address of a 64-byte matrix to
 *   func_006E68 and returns nothing.
 * Evidence: func_006E68 looks up the hardware address of the slot and queues
 *   the 64-byte block in the current display list. This function adds no work
 *   of its own; why the library has both entry points is not known.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x005EF8; 21 complete USA placements
 *   share this behavior
 */

/* FRONTEND.REL:0x005EF8 */
void func_006E68(int slot, void *matrix);

void func_005EF8(int slot, void *matrix)
{
    func_006E68(slot, matrix);
}
