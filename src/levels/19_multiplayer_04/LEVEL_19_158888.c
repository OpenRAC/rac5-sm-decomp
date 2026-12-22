/* RAC5 role
 * Symbol: func_158888
 * Name: SetupMootatorResources
 * Kind: descriptive
 * Subsystem: Moby / Mootator
 * Confidence: medium
 * Behavior: Packs two entries of a global table into the high halves of two
 *   words, then creates four handles from other entries combined with fixed
 *   tags and one from a fixed hash, and stores all results in globals.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the level_setup callback of Mootator. func_186920
 *   submits an effect record for its packed key. The results of func_188208
 *   and func_1868C0 are stored here although their accepted sources declare
 *   void. The packed tags still need a format description.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x158888; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x158888 */
extern unsigned int D_0024E3C0[];
extern unsigned int D_001BEFA4;
extern unsigned int D_001BEFAC;
extern int D_001BEFA8;
extern void *D_001BEFA0;
extern void *D_001BEFB0;
extern void *D_001BEFB4;
extern void *D_001BEF9C;
extern int D_001BEFB8;

extern void func_188208(int a, int b, int c, int d, int e, int f);
extern void func_1868C0(unsigned int value);
extern void func_186920(unsigned int value);
extern int func_107538(unsigned int value);

void func_158888(void)
{
    D_001BEFAC = (D_001BEFAC & 0xF800FFFFu) | (D_0024E3C0[47] << 16);
    D_001BEFA4 = (D_001BEFA4 & 0xF800FFFFu) | (D_0024E3C0[37] << 16);
    D_001BEFA8 = ((int (*)(int a, int b, int c, int d, int e, int f))func_188208)(0xB, D_0024E3C0[13], 0, 0, 1, 1);
    D_001BEFA0 = (void *)((int (*)(unsigned int value))func_1868C0)((D_0024E3C0[79] << 16) | 0x80005041u);
    D_001BEFB0 = (void *)((int (*)(unsigned int value))func_186920)((D_0024E3C0[77] << 16) | 0x80005041u);
    D_001BEFB4 = (void *)((int (*)(unsigned int value))func_186920)((D_0024E3C0[78] << 16) | 0x80005041u);
    D_001BEF9C = (void *)((int (*)(unsigned int value))func_186920)((D_0024E3C0[76] << 16) | 0x80003044u);
    D_001BEFB8 = func_107538(0x71EE0217u);
}
