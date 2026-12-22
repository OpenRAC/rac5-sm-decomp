/* RAC5 role
 * Symbol: func_188658
 * Name: SetupMootatorResources
 * Kind: descriptive
 * Subsystem: Moby / Mootator
 * Confidence: medium
 * Behavior: Packs two entries of a global table into the high halves of two
 *   words, then creates four handles from other entries combined with fixed
 *   tags and one from a fixed hash, and stores all results in globals.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the level_setup callback of Mootator. func_1BCC18
 *   submits an effect record for its packed key. The results of func_1BE500
 *   and func_1BCBB8 are stored here although their accepted sources declare
 *   void. The packed tags still need a format description.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x188658; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x188658 */
extern unsigned int D_0027F540[];
extern unsigned int D_001F259C;
extern unsigned int D_001F25A4;
extern int D_001F25A0;
extern void *D_001F2598;
extern void *D_001F25A8;
extern void *D_001F25AC;
extern void *D_001F2594;
extern int D_001F25B0;

extern void func_1BE500(int a, int b, int c, int d, int e, int f);
extern void func_1BCBB8(unsigned int value);
extern void func_1BCC18(unsigned int value);
extern int func_123000(unsigned int value);

void func_188658(void)
{
    D_001F25A4 = (D_001F25A4 & 0xF800FFFFu) | (D_0027F540[47] << 16);
    D_001F259C = (D_001F259C & 0xF800FFFFu) | (D_0027F540[37] << 16);
    D_001F25A0 = ((int (*)(int a, int b, int c, int d, int e, int f))func_1BE500)(0xB, D_0027F540[13], 0, 0, 1, 1);
    D_001F2598 = (void *)((int (*)(unsigned int value))func_1BCBB8)((D_0027F540[79] << 16) | 0x80005041u);
    D_001F25A8 = (void *)((int (*)(unsigned int value))func_1BCC18)((D_0027F540[77] << 16) | 0x80005041u);
    D_001F25AC = (void *)((int (*)(unsigned int value))func_1BCC18)((D_0027F540[78] << 16) | 0x80005041u);
    D_001F2594 = (void *)((int (*)(unsigned int value))func_1BCC18)((D_0027F540[76] << 16) | 0x80003044u);
    D_001F25B0 = func_123000(0x71EE0217u);
}
