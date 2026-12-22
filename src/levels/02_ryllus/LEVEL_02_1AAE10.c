/* RAC5 role
 * Symbol: func_1AAE10
 * Name: SetupMootatorResources
 * Kind: descriptive
 * Subsystem: Moby / Mootator
 * Confidence: medium
 * Behavior: Packs two entries of a global table into the high halves of two
 *   words, then creates four handles from other entries combined with fixed
 *   tags and one from a fixed hash, and stores all results in globals.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the level_setup callback of Mootator. func_1E9148
 *   submits an effect record for its packed key. The results of func_1EAA30
 *   and func_1E90E8 are stored here although their accepted sources declare
 *   void. The packed tags still need a format description.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1AAE10; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1AAE10 */
extern unsigned int D_002AF2C0[];
extern unsigned int D_0021D7AC;
extern unsigned int D_0021D7B4;
extern int D_0021D7B0;
extern void *D_0021D7A8;
extern void *D_0021D7B8;
extern void *D_0021D7BC;
extern void *D_0021D7A4;
extern int D_0021D7C0;

extern void func_1EAA30(int a, int b, int c, int d, int e, int f);
extern void func_1E90E8(unsigned int value);
extern void func_1E9148(unsigned int value);
extern int func_130418(unsigned int value);

void func_1AAE10(void)
{
    D_0021D7B4 = (D_0021D7B4 & 0xF800FFFFu) | (D_002AF2C0[47] << 16);
    D_0021D7AC = (D_0021D7AC & 0xF800FFFFu) | (D_002AF2C0[37] << 16);
    D_0021D7B0 = ((int (*)(int a, int b, int c, int d, int e, int f))func_1EAA30)(0xB, D_002AF2C0[13], 0, 0, 1, 1);
    D_0021D7A8 = (void *)((int (*)(unsigned int value))func_1E90E8)((D_002AF2C0[79] << 16) | 0x80005041u);
    D_0021D7B8 = (void *)((int (*)(unsigned int value))func_1E9148)((D_002AF2C0[77] << 16) | 0x80005041u);
    D_0021D7BC = (void *)((int (*)(unsigned int value))func_1E9148)((D_002AF2C0[78] << 16) | 0x80005041u);
    D_0021D7A4 = (void *)((int (*)(unsigned int value))func_1E9148)((D_002AF2C0[76] << 16) | 0x80003044u);
    D_0021D7C0 = func_130418(0x71EE0217u);
}
