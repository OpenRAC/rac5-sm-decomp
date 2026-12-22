/* RAC5 role
 * Symbol: func_195C30
 * Name: SetupMootatorResources
 * Kind: descriptive
 * Subsystem: Moby / Mootator
 * Confidence: medium
 * Behavior: Packs two entries of a global table into the high halves of two
 *   words, then creates four handles from other entries combined with fixed
 *   tags and one from a fixed hash, and stores all results in globals.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the level_setup callback of Mootator. func_1DA0C0
 *   submits an effect record for its packed key. The results of func_1DB9A8
 *   and func_1DA060 are stored here although their accepted sources declare
 *   void. The packed tags still need a format description.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x195C30; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x195C30 */
extern unsigned int D_002A11C0[];
extern unsigned int D_00211654;
extern unsigned int D_0021165C;
extern int D_00211658;
extern void *D_00211650;
extern void *D_00211660;
extern void *D_00211664;
extern void *D_0021164C;
extern int D_00211668;

extern void func_1DB9A8(int a, int b, int c, int d, int e, int f);
extern void func_1DA060(unsigned int value);
extern void func_1DA0C0(unsigned int value);
extern int func_127EC8(unsigned int value);

void func_195C30(void)
{
    D_0021165C = (D_0021165C & 0xF800FFFFu) | (D_002A11C0[47] << 16);
    D_00211654 = (D_00211654 & 0xF800FFFFu) | (D_002A11C0[37] << 16);
    D_00211658 = ((int (*)(int a, int b, int c, int d, int e, int f))func_1DB9A8)(0xB, D_002A11C0[13], 0, 0, 1, 1);
    D_00211650 = (void *)((int (*)(unsigned int value))func_1DA060)((D_002A11C0[79] << 16) | 0x80005041u);
    D_00211660 = (void *)((int (*)(unsigned int value))func_1DA0C0)((D_002A11C0[77] << 16) | 0x80005041u);
    D_00211664 = (void *)((int (*)(unsigned int value))func_1DA0C0)((D_002A11C0[78] << 16) | 0x80005041u);
    D_0021164C = (void *)((int (*)(unsigned int value))func_1DA0C0)((D_002A11C0[76] << 16) | 0x80003044u);
    D_00211668 = func_127EC8(0x71EE0217u);
}
