/* RAC5 role
 * Symbol: func_1A76E0
 * Name: SetupMootatorResources
 * Kind: descriptive
 * Subsystem: Moby / Mootator
 * Confidence: medium
 * Behavior: Packs two entries of a global table into the high halves of two
 *   words, then creates four handles from other entries combined with fixed
 *   tags and one from a fixed hash, and stores all results in globals.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the level_setup callback of Mootator. func_1E2C68
 *   submits an effect record for its packed key. The results of func_1E4550
 *   and func_1E2C08 are stored here although their accepted sources declare
 *   void. The packed tags still need a format description.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1A76E0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1A76E0 */
extern unsigned int D_002AD6C0[];
extern unsigned int D_0021D394;
extern unsigned int D_0021D39C;
extern int D_0021D398;
extern void *D_0021D390;
extern void *D_0021D3A0;
extern void *D_0021D3A4;
extern void *D_0021D38C;
extern int D_0021D3A8;

extern void func_1E4550(int a, int b, int c, int d, int e, int f);
extern void func_1E2C08(unsigned int value);
extern void func_1E2C68(unsigned int value);
extern int func_12D068(unsigned int value);

void func_1A76E0(void)
{
    D_0021D39C = (D_0021D39C & 0xF800FFFFu) | (D_002AD6C0[47] << 16);
    D_0021D394 = (D_0021D394 & 0xF800FFFFu) | (D_002AD6C0[37] << 16);
    D_0021D398 = ((int (*)(int a, int b, int c, int d, int e, int f))func_1E4550)(0xB, D_002AD6C0[13], 0, 0, 1, 1);
    D_0021D390 = (void *)((int (*)(unsigned int value))func_1E2C08)((D_002AD6C0[79] << 16) | 0x80005041u);
    D_0021D3A0 = (void *)((int (*)(unsigned int value))func_1E2C68)((D_002AD6C0[77] << 16) | 0x80005041u);
    D_0021D3A4 = (void *)((int (*)(unsigned int value))func_1E2C68)((D_002AD6C0[78] << 16) | 0x80005041u);
    D_0021D38C = (void *)((int (*)(unsigned int value))func_1E2C68)((D_002AD6C0[76] << 16) | 0x80003044u);
    D_0021D3A8 = func_12D068(0x71EE0217u);
}
