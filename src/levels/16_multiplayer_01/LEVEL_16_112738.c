/* RAC5 role
 * Symbol: func_112738
 * Name: NoteObjectCreated
 * Kind: inferred
 * Subsystem: Multiplayer / Objects
 * Confidence: medium
 * Behavior: Asks func_1600A0 to create an object at the position of the
 *   given record and sets the byte at 0xB39 of the record to 1 when it returns
 *   an object.
 * Evidence: func_1600A0 returns null when the position is taken or the
 *   creation fails. What the byte at 0xB39 controls is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x112738; one complete USA placement
 */

/* LEVEL_16.REL:0x112738 */
extern void *func_1600A0(char *record);

void func_112738(char *record)
{
    if (func_1600A0(record) != 0)
        record[0xb39] = 1;
}
