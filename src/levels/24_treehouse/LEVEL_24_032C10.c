/* RAC5 role
 * Symbol: func_032C10
 * Name: UpdateAttachedPartPose
 * Kind: descriptive
 * Subsystem: Animation / Attached parts
 * Confidence: medium
 * Behavior: Builds the joint matrices of the animation data of an attached
 *   object. Takes the entry of the model table chosen by the byte at 0x44 and
 *   the pose value at 0xE4 of the record at 0x48, and passes both to
 *   func_084A58. The second argument, the player in the known callers, is not
 *   read. Returns nothing.
 * Evidence: func_084A58 reserves one matrix per joint and fills them from
 *   the pose. The callers go through the armor parts of the player and draw
 *   each of them right after this call.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x032C10; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x032C10 */
extern void func_084A58(int, int);

void func_032C10(char *record, void *unused)
{
    char *first = *(char **)(record + 0x40);
    unsigned int off = (unsigned char)record[0x44] * 0x34;
    char *second = *(char **)(record + 0x48);
    char *array = *(char **)(first + 4);
    char *item = *(char **)(array + off + 4);
    func_084A58(*(int *)(item + 0x20), *(int *)(second + 0xe4));
}
