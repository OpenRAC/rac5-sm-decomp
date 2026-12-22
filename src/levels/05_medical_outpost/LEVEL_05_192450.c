/* RAC5 role
 * Symbol: func_192450
 * Name: SetupMootatorResources
 * Kind: descriptive
 * Subsystem: Moby / Mootator
 * Confidence: medium
 * Behavior: Packs two entries of a global table into the high halves of two
 *   words, then creates four handles from other entries combined with fixed
 *   tags and one from a fixed hash, and stores all results in globals.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the level_setup callback of Mootator. func_1C38A8
 *   submits an effect record for its packed key. The results of func_1C5190
 *   and func_1C3848 are stored here although their accepted sources declare
 *   void. The packed tags still need a format description.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x192450; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x192450 */
extern unsigned int D_00283C80[];
extern unsigned int D_001F7934;
extern unsigned int D_001F793C;
extern int D_001F7938;
extern void *D_001F7930;
extern void *D_001F7940;
extern void *D_001F7944;
extern void *D_001F792C;
extern int D_001F7948;

extern void func_1C5190(int a, int b, int c, int d, int e, int f);
extern void func_1C3848(unsigned int value);
extern void func_1C38A8(unsigned int value);
extern int func_1259E0(unsigned int value);

void func_192450(void)
{
    D_001F793C = (D_001F793C & 0xF800FFFFu) | (D_00283C80[47] << 16);
    D_001F7934 = (D_001F7934 & 0xF800FFFFu) | (D_00283C80[37] << 16);
    D_001F7938 = ((int (*)(int a, int b, int c, int d, int e, int f))func_1C5190)(0xB, D_00283C80[13], 0, 0, 1, 1);
    D_001F7930 = (void *)((int (*)(unsigned int value))func_1C3848)((D_00283C80[79] << 16) | 0x80005041u);
    D_001F7940 = (void *)((int (*)(unsigned int value))func_1C38A8)((D_00283C80[77] << 16) | 0x80005041u);
    D_001F7944 = (void *)((int (*)(unsigned int value))func_1C38A8)((D_00283C80[78] << 16) | 0x80005041u);
    D_001F792C = (void *)((int (*)(unsigned int value))func_1C38A8)((D_00283C80[76] << 16) | 0x80003044u);
    D_001F7948 = func_1259E0(0x71EE0217u);
}
