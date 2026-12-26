/* RAC5 role
 * Symbol: func_001138
 * Name: PopCameraUpdate
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: high
 * Behavior: Takes the top entry off the stack of update callbacks of one
 *   camera system. The function does not check the count: on a stack that holds
 *   only its first entry it becomes -1, and CAMERA_Update then reads its
 *   callback from the words in front of the stack.
 * Evidence: The counterpart of func_0010F0. CAMERA_SetSystemUpdate sets the
 *   count to 0, so the count is wrong when that call comes between a push and
 *   its pop.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x001138; 12 other modules have the same
 *   shape
 */

/* LEVEL_01:0x001138 -- placement copy of LEVEL_03_001138.c. */
extern char *D_001EF248;

void func_001138(int index)
{
    char *base = D_001EF248 + 0xb0;
    int *field = (int *)(base + index * 0x30);
    --*field;
}
