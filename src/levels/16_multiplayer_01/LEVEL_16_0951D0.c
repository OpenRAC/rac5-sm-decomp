/* RAC5 role
 * Symbol: func_0951D0
 * Name: IsSaveSlotEmpty
 * Kind: inferred
 * Subsystem: Multiplayer / Profiles
 * Confidence: medium
 * Behavior: Tells whether one entry of a table of 24-byte records is free:
 *   returns 1 when its word at 8 is zero, otherwise 0.
 * Evidence: func_0952B8 tests the word at 8 of a record; the table lies at
 *   0x30C8 in D_00267EE0. LEVEL_16:0x1201D8, the profile menu, asks it for the
 *   selected profile before it goes on. The purpose of the table is inferred
 *   from this caller.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0951D0; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0951D0 */
extern char D_00267EE0[];

int func_0952B8(void *);

int func_0951D0(int a)
{
    return func_0952B8(&D_00267EE0[0x30C8 + a * 0x18]);
}
