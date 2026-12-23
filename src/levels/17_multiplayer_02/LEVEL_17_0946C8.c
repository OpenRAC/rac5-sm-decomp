/* RAC5 role
 * Symbol: func_0946C8
 * Name: IsSaveSlotEmpty
 * Kind: inferred
 * Subsystem: Multiplayer / Profiles
 * Confidence: medium
 * Behavior: Tells whether one entry of a table of 24-byte records is free:
 *   returns 1 when its word at 8 is zero, otherwise 0.
 * Evidence: func_0947B0 tests the word at 8 of a record; the table lies at
 *   0x30C8 in D_002591E0. LEVEL_16:0x1201D8, the profile menu, asks it for the
 *   selected profile before it goes on. The purpose of the table is inferred
 *   from this caller.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0946C8; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0946C8 */
extern char D_002591E0[];

int func_0947B0(void *);

int func_0946C8(int a)
{
    return func_0947B0(&D_002591E0[0x30C8 + a * 0x18]);
}
