/* RAC5 role
 * Symbol: func_193D18
 * Name: MakeGroundShadowKey
 * Kind: descriptive
 * Subsystem: Particles / Ground shadows
 * Confidence: medium
 * Behavior: Fills the key of the particle group that draws the ground
 *   shadows: the texture number and fixed render bits, the draw callback, a
 *   record size of 0x18 bytes and default options.
 * Evidence: func_096578 writes the five fields of a group key. func_193948
 *   is the draw callback that writes one flat quad under each live entry.
 *   LEVEL_03:0x193E90 looks the group up with this key and adds an entry.
 *   D_002B2CC8 is used as the texture number in the upper half of the first
 *   word.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x193D18; one complete USA placement
 */

/* LEVEL_03.REL:0x193D18 */
extern unsigned int D_002B2CC8;
extern int func_193948(void *buffer, int capacity, void *list);
extern void func_096578(unsigned int *record, unsigned int first, unsigned int second, int third, int fourth, int fifth, unsigned int sixth);

void func_193D18(unsigned int *record)
{
    func_096578(record, (D_002B2CC8 << 16) | 0x800070D9U, (unsigned int)func_193948, 0x18, 0, -1, 0);
}
