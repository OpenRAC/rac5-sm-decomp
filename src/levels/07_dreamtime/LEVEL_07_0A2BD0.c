/* RAC5 role
 * Symbol: func_0A2BD0
 * Name: ForwardMatrixPacket
 * Kind: descriptive
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Passes a matrix slot and the address of a 64-byte matrix to
 *   func_0A3748 and returns nothing.
 * Evidence: func_0A3748 looks up the hardware address of the slot and queues
 *   the 64-byte block in the current display list. This function adds no work
 *   of its own; why the library has both entry points is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0A2BD0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0A2BD0 */
void func_0A3748(int slot, void *matrix);

void func_0A2BD0(int slot, void *matrix)
{
    func_0A3748(slot, matrix);
}
