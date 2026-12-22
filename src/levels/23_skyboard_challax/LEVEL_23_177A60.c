/* RAC5 role
 * Symbol: func_177A60
 * Name: SetupMootatorResources
 * Kind: descriptive
 * Subsystem: Moby / Mootator
 * Confidence: medium
 * Behavior: Packs two entries of a global table into the high halves of two
 *   words, then creates four handles from other entries combined with fixed
 *   tags and one from a fixed hash, and stores all results in globals.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the level_setup callback of Mootator. func_1A5E48
 *   submits an effect record for its packed key. The results of func_1A7730
 *   and func_1A5DE8 are stored here although their accepted sources declare
 *   void. The packed tags still need a format description.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x177A60; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x177A60 */
extern unsigned int D_00269200[];
extern unsigned int D_001DBC5C;
extern unsigned int D_001DBC64;
extern int D_001DBC60;
extern void *D_001DBC58;
extern void *D_001DBC68;
extern void *D_001DBC6C;
extern void *D_001DBC54;
extern int D_001DBC70;

extern void func_1A7730(int a, int b, int c, int d, int e, int f);
extern void func_1A5DE8(unsigned int value);
extern void func_1A5E48(unsigned int value);
extern int func_11AEE0(unsigned int value);

void func_177A60(void)
{
    D_001DBC64 = (D_001DBC64 & 0xF800FFFFu) | (D_00269200[47] << 16);
    D_001DBC5C = (D_001DBC5C & 0xF800FFFFu) | (D_00269200[37] << 16);
    D_001DBC60 = ((int (*)(int a, int b, int c, int d, int e, int f))func_1A7730)(0xB, D_00269200[13], 0, 0, 1, 1);
    D_001DBC58 = (void *)((int (*)(unsigned int value))func_1A5DE8)((D_00269200[79] << 16) | 0x80005041u);
    D_001DBC68 = (void *)((int (*)(unsigned int value))func_1A5E48)((D_00269200[77] << 16) | 0x80005041u);
    D_001DBC6C = (void *)((int (*)(unsigned int value))func_1A5E48)((D_00269200[78] << 16) | 0x80005041u);
    D_001DBC54 = (void *)((int (*)(unsigned int value))func_1A5E48)((D_00269200[76] << 16) | 0x80003044u);
    D_001DBC70 = func_11AEE0(0x71EE0217u);
}
