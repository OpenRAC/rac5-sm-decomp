/* USA LEVEL_01.REL:0x04AA58, 196-byte timer guard.
 * The pinned GNU EE compiler and assembler link all 196 bytes.
 * Thirteen words differ, beginning at +0x8. The previous 188-byte form
 * differed in 15 words. Recheck the timer-base lifetime and zero-return
 * branch layout before retrying. This alternative earns no matching credit.
 */

/* LEVEL_01:0x04AA58 -- in phase 2 with both timers expired, counts down the third timer and, when it runs out and the mode-dependent flag mask allows it, arms the record and returns 1. */
extern char *D_001F3FAC;

int func_04AA58(char *record)
{
    float remaining;
    int phase = *(int *)(record + 0x168);
    char *state = record + 0xc0;
    int accepted = 0;
    if (phase != 2)
        goto finish;
    if (!(*(float *)(record + 0x128) <= 0.0f))
        goto finish;
    if (!(*(float *)(record + 0x134) <= 0.0f))
        goto finish;
    remaining = *(float *)(record + 0x140) - 1.0f;
    *(float *)(record + 0x140) = remaining;
    if (!(remaining <= 0.0f))
        goto finish;
    if (!(*(unsigned int *)(state + 0x14) & (*(int *)(D_001F3FAC + 0x24) == 2 ? 0x4100u : 0x4000u)))
        goto finish;
    if (*(int *)(record + 0x5ac) != 0) {
        *(short *)(record + 0x102) = 0xf;
        return 1;
    }
finish:
    return accepted;
}
