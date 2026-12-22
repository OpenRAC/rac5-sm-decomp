/* RAC5 role
 * Symbol: func_18C140
 * Name: SetupMootatorResources
 * Kind: descriptive
 * Subsystem: Moby / Mootator
 * Confidence: medium
 * Behavior: Packs two entries of a global table into the high halves of two
 *   words, then creates four handles from other entries combined with fixed
 *   tags and one from a fixed hash, and stores all results in globals.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the level_setup callback of Mootator. func_1C1CF8
 *   submits an effect record for its packed key. The results of func_1C35E0
 *   and func_1C1C98 are stored here although their accepted sources declare
 *   void. The packed tags still need a format description.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x18C140; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x18C140 */
extern unsigned int D_00284B40[];
extern unsigned int D_001F7834;
extern unsigned int D_001F783C;
extern int D_001F7838;
extern void *D_001F7830;
extern void *D_001F7840;
extern void *D_001F7844;
extern void *D_001F782C;
extern int D_001F7848;

extern void func_1C35E0(int a, int b, int c, int d, int e, int f);
extern void func_1C1C98(unsigned int value);
extern void func_1C1CF8(unsigned int value);
extern int func_1206C0(unsigned int value);

void func_18C140(void)
{
    D_001F783C = (D_001F783C & 0xF800FFFFu) | (D_00284B40[47] << 16);
    D_001F7834 = (D_001F7834 & 0xF800FFFFu) | (D_00284B40[37] << 16);
    D_001F7838 = ((int (*)(int a, int b, int c, int d, int e, int f))func_1C35E0)(0xB, D_00284B40[13], 0, 0, 1, 1);
    D_001F7830 = (void *)((int (*)(unsigned int value))func_1C1C98)((D_00284B40[79] << 16) | 0x80005041u);
    D_001F7840 = (void *)((int (*)(unsigned int value))func_1C1CF8)((D_00284B40[77] << 16) | 0x80005041u);
    D_001F7844 = (void *)((int (*)(unsigned int value))func_1C1CF8)((D_00284B40[78] << 16) | 0x80005041u);
    D_001F782C = (void *)((int (*)(unsigned int value))func_1C1CF8)((D_00284B40[76] << 16) | 0x80003044u);
    D_001F7848 = func_1206C0(0x71EE0217u);
}
