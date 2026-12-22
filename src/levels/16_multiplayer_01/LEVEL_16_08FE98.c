/* RAC5 role
 * Symbol: func_08FE98
 * Name: ForwardMatrixPacket
 * Kind: descriptive
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Passes a matrix slot and the address of a 64-byte matrix to
 *   func_0909A8 and returns nothing.
 * Evidence: func_0909A8 looks up the hardware address of the slot and queues
 *   the 64-byte block in the current display list. This function adds no work
 *   of its own; why the library has both entry points is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x08FE98; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x08FE98 */
void func_0909A8(int slot, void *matrix);

void func_08FE98(int slot, void *matrix)
{
    func_0909A8(slot, matrix);
}
