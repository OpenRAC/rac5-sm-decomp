/* LEVEL_01:0x1B0F70. Creates the Spitfire setup record and selects its effect slot.
 * The local GNU replay produced 64 of 72 expected bytes, with 7 of 18 word
 * positions equal. The first different word is at +0x14. The same difference
 * remains with -fno-gcse and -fno-sched-interblock.
 * The retail code keeps the destination address base in a saved register
 * across the first call. Reopen when that allocation can be reproduced.
 */
extern unsigned int D_00297DC0[];
extern int D_00208D5C;
extern int func_1B1DC8(unsigned int);
extern void func_0EF748(int);
