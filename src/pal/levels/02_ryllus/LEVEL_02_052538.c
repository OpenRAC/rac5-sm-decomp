/* RAC5 role
 * Symbol: func_052538
 * Name: AddPickupAward
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Credit the pickup, doubling it for option 6, and cap the total at 99,999,999.
 *   Record only the original amount and request a 75-tick display.
 * Evidence: SpawnFourPointEffect calls this when no record is available. func_01A018
 *   subtracts the amount recorded in D_00246D84 when settling the remaining award.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x052680
 */
typedef struct { char pad[0x1C68]; unsigned int count; } Global;
extern char *D_00208C2C;
extern unsigned int D_00246D84;
extern int func_02ABB8(unsigned int);
extern void func_0BD960(int);
void func_052538(int amount) {
 if(func_02ABB8(6)) *(unsigned int *)(D_00208C2C+0x1C68)+=(unsigned int)amount*2;
 else *(unsigned int *)(D_00208C2C+0x1C68)+=amount;
 func_0BD960(75);
 D_00246D84+=amount;
 if(*(unsigned int *)(D_00208C2C+0x1C68)>99999999) *(unsigned int *)(D_00208C2C+0x1C68)=99999999;
}
