/* RAC5 role
 * Symbol: func_19BDC0
 * Name: SetupMootatorResources
 * Kind: descriptive
 * Subsystem: Moby / Mootator
 * Confidence: medium
 * Behavior: Packs two entries of a global table into the high halves of two
 *   words, then creates four handles from other entries combined with fixed
 *   tags and one from a fixed hash, and stores all results in globals.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the level_setup callback of Mootator. func_1E64B0
 *   submits an effect record for its packed key. The results of func_1E7D98
 *   and func_1E6450 are stored here although their accepted sources declare
 *   void. The packed tags still need a format description.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x19BDC0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x19BDC0 */
extern unsigned int D_002B2C40[];
extern unsigned int D_002216B4;
extern unsigned int D_002216BC;
extern int D_002216B8;
extern void *D_002216B0;
extern void *D_002216C0;
extern void *D_002216C4;
extern void *D_002216AC;
extern int D_002216C8;

extern void func_1E7D98(int a, int b, int c, int d, int e, int f);
extern void func_1E6450(unsigned int value);
extern void func_1E64B0(unsigned int value);
extern int func_1282D0(unsigned int value);

void func_19BDC0(void)
{
    D_002216BC = (D_002216BC & 0xF800FFFFu) | (D_002B2C40[47] << 16);
    D_002216B4 = (D_002216B4 & 0xF800FFFFu) | (D_002B2C40[37] << 16);
    D_002216B8 = ((int (*)(int a, int b, int c, int d, int e, int f))func_1E7D98)(0xB, D_002B2C40[13], 0, 0, 1, 1);
    D_002216B0 = (void *)((int (*)(unsigned int value))func_1E6450)((D_002B2C40[79] << 16) | 0x80005041u);
    D_002216C0 = (void *)((int (*)(unsigned int value))func_1E64B0)((D_002B2C40[77] << 16) | 0x80005041u);
    D_002216C4 = (void *)((int (*)(unsigned int value))func_1E64B0)((D_002B2C40[78] << 16) | 0x80005041u);
    D_002216AC = (void *)((int (*)(unsigned int value))func_1E64B0)((D_002B2C40[76] << 16) | 0x80003044u);
    D_002216C8 = func_1282D0(0x71EE0217u);
}
