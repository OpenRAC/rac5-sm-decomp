/* RAC5 role
 * Symbol: func_08F390
 * Name: ForwardMatrixPacket
 * Kind: descriptive
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Passes a matrix slot and the address of a 64-byte matrix to
 *   func_08FEA0 and returns nothing.
 * Evidence: func_08FEA0 looks up the hardware address of the slot and queues
 *   the 64-byte block in the current display list. This function adds no work
 *   of its own; why the library has both entry points is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x08F390; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x08F390 */
void func_08FEA0(int slot, void *matrix);

void func_08F390(int slot, void *matrix)
{
    func_08FEA0(slot, matrix);
}
