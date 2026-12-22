/* RAC5 role
 * Symbol: func_097910
 * Name: ForwardMatrixPacket
 * Kind: descriptive
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Passes a matrix slot and the address of a 64-byte matrix to
 *   func_098488 and returns nothing.
 * Evidence: func_098488 looks up the hardware address of the slot and queues
 *   the 64-byte block in the current display list. This function adds no work
 *   of its own; why the library has both entry points is not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x097910; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x097910 */
void func_098488(int slot, void *matrix);

void func_097910(int slot, void *matrix)
{
    func_098488(slot, matrix);
}
