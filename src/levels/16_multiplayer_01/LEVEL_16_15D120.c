/* RAC5 role
 * Symbol: func_15D120
 * Name: SetupMootatorResources
 * Kind: descriptive
 * Subsystem: Moby / Mootator
 * Confidence: medium
 * Behavior: Packs two entries of a global table into the high halves of two
 *   words, then creates four handles from other entries combined with fixed
 *   tags and one from a fixed hash, and stores all results in globals.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the level_setup callback of Mootator. func_189B88
 *   submits an effect record for its packed key. The results of func_18B470
 *   and func_189B28 are stored here although their accepted sources declare
 *   void. The packed tags still need a format description.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x15D120; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x15D120 */
extern unsigned int D_0024E240[];
extern unsigned int D_001BDD84;
extern unsigned int D_001BDD8C;
extern int D_001BDD88;
extern void *D_001BDD80;
extern void *D_001BDD90;
extern void *D_001BDD94;
extern void *D_001BDD7C;
extern int D_001BDD98;

extern void func_18B470(int a, int b, int c, int d, int e, int f);
extern void func_189B28(unsigned int value);
extern void func_189B88(unsigned int value);
extern int func_106E98(unsigned int value);

void func_15D120(void)
{
    D_001BDD8C = (D_001BDD8C & 0xF800FFFFu) | (D_0024E240[47] << 16);
    D_001BDD84 = (D_001BDD84 & 0xF800FFFFu) | (D_0024E240[37] << 16);
    D_001BDD88 = ((int (*)(int a, int b, int c, int d, int e, int f))func_18B470)(0xB, D_0024E240[13], 0, 0, 1, 1);
    D_001BDD80 = (void *)((int (*)(unsigned int value))func_189B28)((D_0024E240[79] << 16) | 0x80005041u);
    D_001BDD90 = (void *)((int (*)(unsigned int value))func_189B88)((D_0024E240[77] << 16) | 0x80005041u);
    D_001BDD94 = (void *)((int (*)(unsigned int value))func_189B88)((D_0024E240[78] << 16) | 0x80005041u);
    D_001BDD7C = (void *)((int (*)(unsigned int value))func_189B88)((D_0024E240[76] << 16) | 0x80003044u);
    D_001BDD98 = func_106E98(0x71EE0217u);
}
