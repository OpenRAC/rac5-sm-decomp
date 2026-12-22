/* RAC5 role
 * Symbol: func_09B3A0
 * Name: ForwardMatrixPacket
 * Kind: descriptive
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Passes a matrix slot and the address of a 64-byte matrix to
 *   func_09BF18 and returns nothing.
 * Evidence: func_09BF18 looks up the hardware address of the slot and queues
 *   the 64-byte block in the current display list. This function adds no work
 *   of its own; why the library has both entry points is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x09B3A0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x09B3A0 */
void func_09BF18(int slot, void *matrix);

void func_09B3A0(int slot, void *matrix)
{
    func_09BF18(slot, matrix);
}
