/* RAC5 role
 * Symbol: func_094A60
 * Name: IsSaveSlotEmpty
 * Kind: inferred
 * Subsystem: Multiplayer / Profiles
 * Confidence: medium
 * Behavior: Tells whether one entry of a table of 24-byte records is free:
 *   returns 1 when its word at 8 is zero, otherwise 0.
 * Evidence: func_094B48 tests the word at 8 of a record; the table lies at
 *   0x30C8 in D_00268060. LEVEL_16:0x1201D8, the profile menu, asks it for the
 *   selected profile before it goes on. The purpose of the table is inferred
 *   from this caller.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x094A60; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x094A60 */
extern char D_00268060[];

int func_094B48(void *);

int func_094A60(int a)
{
    return func_094B48(&D_00268060[0x30C8 + a * 0x18]);
}
