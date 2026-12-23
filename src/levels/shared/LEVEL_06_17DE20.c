/* RAC5 role
 * Symbol: func_17DE20
 * Name: StartDoorStateSix
 * Kind: descriptive
 * Subsystem: World objects / Door
 * Confidence: medium
 * Behavior: Puts a door into state 6 and sets its timer back to zero.
 *   Returns nothing.
 * Evidence: LEVEL_07:0x1962F8, the activate function of Lvl06Door, passes
 *   the address of this function with the door to its controller, and
 *   LEVEL_06:0x17CB80 and LEVEL_09:0x17CB98 use it in the same way;
 *   LEVEL_06:0x17FDB0 also calls it directly. The byte at 0x45 is the state
 *   and the float at 0x70 the timer of an object. What state 6 stands for is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x17DE20, LEVEL_07.REL + 0x197598,
 *   LEVEL_09.REL + 0x17DE38; 3 complete USA placements share this behavior
 */

/* LEVEL_06.REL:0x17DE20 */
void func_17DE20(char *object)
{
    *(int *)(object + 0x70) = 0;
    *(unsigned char *)(object + 0x45) = 6;
}
