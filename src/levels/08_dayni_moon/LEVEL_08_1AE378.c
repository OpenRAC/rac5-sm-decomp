/* RAC5 role
 * Symbol: func_1AE378
 * Name: CreatePoolAndReserve
 * Kind: inferred
 * Subsystem: Lightweight objects / Pool
 * Confidence: medium
 * Behavior: Creates an object pool from its first two arguments with
 *   func_20F4B8, then passes the third argument to func_03A720. Returns
 *   nothing.
 * Evidence: func_20F4B8 takes the number of objects and the number of
 *   64-byte lines for each one. func_03A720 raises a stored maximum while a
 *   global flag is clear. The setup function that calls this one passes 15, 3
 *   and 600. The unit of the third value is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1AE378; one complete USA placement
 */

/* LEVEL_08.REL:0x1AE378 */
extern void func_20F4B8(int count, int lines);
extern void func_03A720(int);

void func_1AE378(int count, int lines, int third)
{
    func_20F4B8(count, lines);
    func_03A720(third);
}
