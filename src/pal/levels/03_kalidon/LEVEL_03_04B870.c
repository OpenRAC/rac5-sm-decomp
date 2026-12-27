/* RAC5 role
 * Symbol: func_04B870
 * Name: AddPickupAward
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Credit the pickup, doubling it for option 6, and cap the total at 99,999,999.
 *   Record only the original amount and request a 75-tick display.
 * Evidence: SpawnFourPointEffect calls this when no record is available. func_0193A0
 *   subtracts the amount recorded in D_0024A704 when settling the remaining award.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x04B9B8
 */
typedef struct { char pad[0x1C68]; unsigned int count; } Global;
extern char *D_0020C62C;
extern unsigned int D_0024A704;
extern int func_02A1E8(unsigned int);
extern void func_0B6E38(int);
void func_04B870(int amount) {
 if(func_02A1E8(6)) *(unsigned int *)(D_0020C62C+0x1C68)+=(unsigned int)amount*2;
 else *(unsigned int *)(D_0020C62C+0x1C68)+=amount;
 func_0B6E38(75);
 D_0024A704+=amount;
 if(*(unsigned int *)(D_0020C62C+0x1C68)>99999999) *(unsigned int *)(D_0020C62C+0x1C68)=99999999;
}
