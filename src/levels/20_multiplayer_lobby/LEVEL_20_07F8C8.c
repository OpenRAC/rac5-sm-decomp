/* RAC5 role
 * Symbol: func_07F8C8
 * Name: IsSaveSlotEmpty
 * Kind: inferred
 * Subsystem: Multiplayer / Profiles
 * Confidence: medium
 * Behavior: Tells whether one entry of a table of 24-byte records is free:
 *   returns 1 when its word at 8 is zero, otherwise 0.
 * Evidence: func_07F9B0 tests the word at 8 of a record; the table lies at
 *   0x30C8 in D_0018B720. LEVEL_16:0x1201D8, the profile menu, asks it for the
 *   selected profile before it goes on. The purpose of the table is inferred
 *   from this caller.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x07F8C8; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x07F8C8 */
extern char D_0018B720[];

int func_07F9B0(void *);

int func_07F8C8(int a)
{
    return func_07F9B0(&D_0018B720[0x30C8 + a * 0x18]);
}
