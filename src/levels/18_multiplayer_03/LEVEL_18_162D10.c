/* RAC5 role
 * Symbol: func_162D10
 * Name: SetupMootatorResources
 * Kind: descriptive
 * Subsystem: Moby / Mootator
 * Confidence: medium
 * Behavior: Packs two entries of a global table into the high halves of two
 *   words, then creates four handles from other entries combined with fixed
 *   tags and one from a fixed hash, and stores all results in globals.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the level_setup callback of Mootator. func_18B028
 *   submits an effect record for its packed key. The results of func_18C910
 *   and func_18AFC8 are stored here although their accepted sources declare
 *   void. The packed tags still need a format description.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x162D10; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x162D10 */
extern unsigned int D_0024E5C0[];
extern unsigned int D_001BF39C;
extern unsigned int D_001BF3A4;
extern int D_001BF3A0;
extern void *D_001BF398;
extern void *D_001BF3A8;
extern void *D_001BF3AC;
extern void *D_001BF394;
extern int D_001BF3B0;

extern void func_18C910(int a, int b, int c, int d, int e, int f);
extern void func_18AFC8(unsigned int value);
extern void func_18B028(unsigned int value);
extern int func_105B48(unsigned int value);

void func_162D10(void)
{
    D_001BF3A4 = (D_001BF3A4 & 0xF800FFFFu) | (D_0024E5C0[47] << 16);
    D_001BF39C = (D_001BF39C & 0xF800FFFFu) | (D_0024E5C0[37] << 16);
    D_001BF3A0 = ((int (*)(int a, int b, int c, int d, int e, int f))func_18C910)(0xB, D_0024E5C0[13], 0, 0, 1, 1);
    D_001BF398 = (void *)((int (*)(unsigned int value))func_18AFC8)((D_0024E5C0[79] << 16) | 0x80005041u);
    D_001BF3A8 = (void *)((int (*)(unsigned int value))func_18B028)((D_0024E5C0[77] << 16) | 0x80005041u);
    D_001BF3AC = (void *)((int (*)(unsigned int value))func_18B028)((D_0024E5C0[78] << 16) | 0x80005041u);
    D_001BF394 = (void *)((int (*)(unsigned int value))func_18B028)((D_0024E5C0[76] << 16) | 0x80003044u);
    D_001BF3B0 = func_105B48(0x71EE0217u);
}
