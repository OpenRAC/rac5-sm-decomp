/* RAC5 role
 * Symbol: func_15BA28
 * Name: TryReleaseAttachment
 * Kind: inferred
 * Subsystem: Multiplayer / Attachment
 * Confidence: medium
 * Behavior: Ends the behavior of an attachment object with func_15B878 when
 *   its player has no link word at 0xF4 or when func_036BE8 accepts the
 *   player, and returns 1. Otherwise returns 0 while func_159C10 returns
 *   nonzero; when that returns 0, also ends the behavior, sets the byte at
 *   0x18C of the state and returns 1.
 * Evidence: func_15B878 clears the record, detaches the object and plays the
 *   release sound. func_159C10 tests three entries of the state record. The
 *   meaning of the word at 0xF4 and of the state range tested by func_036BE8
 *   is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x15BA28; one complete USA placement
 */

/* LEVEL_18.REL:0x15BA28 */
extern int func_036BE8(void *a0);
extern void func_15B878(void *a0, void *a1);
extern int func_159C10(void *a0);

int func_15BA28(char *a0)
{
    char *s1 = *(char **)(a0 + 0x58);
    int r;

    if (*(int *)(*(char **)s1 + 0xF4) == 0 || func_036BE8(*(char **)s1)) {
        func_15B878(a0, *(char **)s1);
        return 1;
    }
    r = func_159C10(a0);
    if (r != 0) {
        return 0;
    }
    func_15B878(a0, *(char **)s1);
    s1[0x18C] = 1;
    return 1;
}
