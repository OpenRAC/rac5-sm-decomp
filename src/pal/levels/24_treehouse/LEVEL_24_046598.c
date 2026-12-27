/* RAC5 role
 * Symbol: func_046598
 * Name: AddPickupAward
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Credit the pickup, doubling it for option 6, and cap the total at 99,999,999.
 *   Record only the original amount and request a 75-tick display.
 * Evidence: SpawnFourPointEffect calls this when no record is available. func_017CD8
 *   subtracts the amount recorded in D_001FB784 when settling the remaining award.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x046680
 */
typedef struct { char pad[0x1C68]; unsigned int count; } Global;
extern char *D_001C4C2C;
extern unsigned int D_001FB784;
extern int func_027930(unsigned int);
extern void func_0B08E0(int);
void func_046598(int amount) {
 if(func_027930(6)) *(unsigned int *)(D_001C4C2C+0x1C68)+=(unsigned int)amount*2;
 else *(unsigned int *)(D_001C4C2C+0x1C68)+=amount;
 func_0B08E0(75);
 D_001FB784+=amount;
 if(*(unsigned int *)(D_001C4C2C+0x1C68)>99999999) *(unsigned int *)(D_001C4C2C+0x1C68)=99999999;
}
