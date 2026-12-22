/* RAC5 role
 * Symbol: func_1A0A50
 * Name: SetupMootatorResources
 * Kind: descriptive
 * Subsystem: Moby / Mootator
 * Confidence: medium
 * Behavior: Packs two entries of a global table into the high halves of two
 *   words, then creates four handles from other entries combined with fixed
 *   tags and one from a fixed hash, and stores all results in globals.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the level_setup callback of Mootator. func_1EB498
 *   submits an effect record for its packed key. The results of func_1ECD80
 *   and func_1EB438 are stored here although their accepted sources declare
 *   void. The packed tags still need a format description.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1A0A50; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1A0A50 */
extern unsigned int D_002B25C0[];
extern unsigned int D_00221E74;
extern unsigned int D_00221E7C;
extern int D_00221E78;
extern void *D_00221E70;
extern void *D_00221E80;
extern void *D_00221E84;
extern void *D_00221E6C;
extern int D_00221E88;

extern void func_1ECD80(int a, int b, int c, int d, int e, int f);
extern void func_1EB438(unsigned int value);
extern void func_1EB498(unsigned int value);
extern int func_1364E8(unsigned int value);

void func_1A0A50(void)
{
    D_00221E7C = (D_00221E7C & 0xF800FFFFu) | (D_002B25C0[47] << 16);
    D_00221E74 = (D_00221E74 & 0xF800FFFFu) | (D_002B25C0[37] << 16);
    D_00221E78 = ((int (*)(int a, int b, int c, int d, int e, int f))func_1ECD80)(0xB, D_002B25C0[13], 0, 0, 1, 1);
    D_00221E70 = (void *)((int (*)(unsigned int value))func_1EB438)((D_002B25C0[79] << 16) | 0x80005041u);
    D_00221E80 = (void *)((int (*)(unsigned int value))func_1EB498)((D_002B25C0[77] << 16) | 0x80005041u);
    D_00221E84 = (void *)((int (*)(unsigned int value))func_1EB498)((D_002B25C0[78] << 16) | 0x80005041u);
    D_00221E6C = (void *)((int (*)(unsigned int value))func_1EB498)((D_002B25C0[76] << 16) | 0x80003044u);
    D_00221E88 = func_1364E8(0x71EE0217u);
}
