/* RAC5 role
 * Symbol: func_16E1E8
 * Name: StoreLookPoint
 * Kind: inferred
 * Subsystem: Gadgets / Clank bot controller
 * Confidence: medium
 * Behavior: Stores the position of the object D_0024C650 as the shared look
 *   point with func_01AB40. The argument is not read.
 * Evidence: func_01AB40 copies four floats to a shared vector and sets a
 *   value beside them to 0.6. The controller update passes its own object.
 *   That D_0024C650 is the player is an inference.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16E1E8; one complete USA placement
 */

/* LEVEL_02.REL:0x16E1E8 */
extern char D_0024C650[];
extern void func_01AB40(char *);

void func_16E1E8(void *object)
{
    char *record = D_0024C650;
    func_01AB40(record + 0x30);
}
