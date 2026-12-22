/* RAC5 role
 * Symbol: func_195760
 * Name: SetupMootatorResources
 * Kind: descriptive
 * Subsystem: Moby / Mootator
 * Confidence: medium
 * Behavior: Packs two entries of a global table into the high halves of two
 *   words, then creates four handles from other entries combined with fixed
 *   tags and one from a fixed hash, and stores all results in globals.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the level_setup callback of Mootator. func_1D44B0
 *   submits an effect record for its packed key. The results of func_1D5D98
 *   and func_1D4450 are stored here although their accepted sources declare
 *   void. The packed tags still need a format description.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x195760; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x195760 */
extern unsigned int D_00297DC0[];
extern unsigned int D_0020878C;
extern unsigned int D_00208794;
extern int D_00208790;
extern void *D_00208788;
extern void *D_00208798;
extern void *D_0020879C;
extern void *D_00208784;
extern int D_002087A0;

extern void func_1D5D98(int a, int b, int c, int d, int e, int f);
extern void func_1D4450(unsigned int value);
extern int func_1D44B0(unsigned int value);
extern int func_12A068(unsigned int value);

void func_195760(void)
{
    D_00208794 = (D_00208794 & 0xF800FFFFu) | (D_00297DC0[47] << 16);
    D_0020878C = (D_0020878C & 0xF800FFFFu) | (D_00297DC0[37] << 16);
    D_00208790 = ((int (*)(int a, int b, int c, int d, int e, int f))func_1D5D98)(0xB, D_00297DC0[13], 0, 0, 1, 1);
    D_00208788 = (void *)((int (*)(unsigned int value))func_1D4450)((D_00297DC0[79] << 16) | 0x80005041u);
    D_00208798 = (void *)func_1D44B0((D_00297DC0[77] << 16) | 0x80005041u);
    D_0020879C = (void *)func_1D44B0((D_00297DC0[78] << 16) | 0x80005041u);
    D_00208784 = (void *)func_1D44B0((D_00297DC0[76] << 16) | 0x80003044u);
    D_002087A0 = func_12A068(0x71EE0217u);
}
