/* RAC5 role
 * Symbol: func_176F98
 * Name: SetupMootatorResources
 * Kind: descriptive
 * Subsystem: Moby / Mootator
 * Confidence: medium
 * Behavior: Packs two entries of a global table into the high halves of two
 *   words, then creates four handles from other entries combined with fixed
 *   tags and one from a fixed hash, and stores all results in globals.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the level_setup callback of Mootator. func_1A6218
 *   submits an effect record for its packed key. The results of func_1A7B00
 *   and func_1A61B8 are stored here although their accepted sources declare
 *   void. The packed tags still need a format description.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x176F98; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x176F98 */
extern unsigned int D_00263C80[];
extern unsigned int D_001D971C;
extern unsigned int D_001D9724;
extern int D_001D9720;
extern void *D_001D9718;
extern void *D_001D9728;
extern void *D_001D972C;
extern void *D_001D9714;
extern int D_001D9730;

extern void func_1A7B00(int a, int b, int c, int d, int e, int f);
extern void func_1A61B8(unsigned int value);
extern void func_1A6218(unsigned int value);
extern int func_11FB68(unsigned int value);

void func_176F98(void)
{
    D_001D9724 = (D_001D9724 & 0xF800FFFFu) | (D_00263C80[47] << 16);
    D_001D971C = (D_001D971C & 0xF800FFFFu) | (D_00263C80[37] << 16);
    D_001D9720 = ((int (*)(int a, int b, int c, int d, int e, int f))func_1A7B00)(0xB, D_00263C80[13], 0, 0, 1, 1);
    D_001D9718 = (void *)((int (*)(unsigned int value))func_1A61B8)((D_00263C80[79] << 16) | 0x80005041u);
    D_001D9728 = (void *)((int (*)(unsigned int value))func_1A6218)((D_00263C80[77] << 16) | 0x80005041u);
    D_001D972C = (void *)((int (*)(unsigned int value))func_1A6218)((D_00263C80[78] << 16) | 0x80005041u);
    D_001D9714 = (void *)((int (*)(unsigned int value))func_1A6218)((D_00263C80[76] << 16) | 0x80003044u);
    D_001D9730 = func_11FB68(0x71EE0217u);
}
