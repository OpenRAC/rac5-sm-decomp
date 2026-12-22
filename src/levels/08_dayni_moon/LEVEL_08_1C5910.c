/* RAC5 role
 * Symbol: func_1C5910
 * Name: SetupMootatorResources
 * Kind: descriptive
 * Subsystem: Moby / Mootator
 * Confidence: medium
 * Behavior: Packs two entries of a global table into the high halves of two
 *   words, then creates four handles from other entries combined with fixed
 *   tags and one from a fixed hash, and stores all results in globals.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the level_setup callback of Mootator. func_215808
 *   submits an effect record for its packed key. The results of func_2170F0
 *   and func_2157A8 are stored here although their accepted sources declare
 *   void. The packed tags still need a format description.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1C5910; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1C5910 */
extern unsigned int D_002E7040[];
extern unsigned int D_00251EB4;
extern unsigned int D_00251EBC;
extern int D_00251EB8;
extern void *D_00251EB0;
extern void *D_00251EC0;
extern void *D_00251EC4;
extern void *D_00251EAC;
extern int D_00251EC8;

extern void func_2170F0(int a, int b, int c, int d, int e, int f);
extern void func_2157A8(unsigned int value);
extern void func_215808(unsigned int value);
extern int func_13B5A0(unsigned int value);

void func_1C5910(void)
{
    D_00251EBC = (D_00251EBC & 0xF800FFFFu) | (D_002E7040[47] << 16);
    D_00251EB4 = (D_00251EB4 & 0xF800FFFFu) | (D_002E7040[37] << 16);
    D_00251EB8 = ((int (*)(int a, int b, int c, int d, int e, int f))func_2170F0)(0xB, D_002E7040[13], 0, 0, 1, 1);
    D_00251EB0 = (void *)((int (*)(unsigned int value))func_2157A8)((D_002E7040[79] << 16) | 0x80005041u);
    D_00251EC0 = (void *)((int (*)(unsigned int value))func_215808)((D_002E7040[77] << 16) | 0x80005041u);
    D_00251EC4 = (void *)((int (*)(unsigned int value))func_215808)((D_002E7040[78] << 16) | 0x80005041u);
    D_00251EAC = (void *)((int (*)(unsigned int value))func_215808)((D_002E7040[76] << 16) | 0x80003044u);
    D_00251EC8 = func_13B5A0(0x71EE0217u);
}
