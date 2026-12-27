/* RAC5 role
 * Symbol: func_049D08
 * Name: AddPickupAward
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Credit the pickup, doubling it for option 6, and cap the total at 99,999,999.
 *   Record only the original amount and request a 75-tick display.
 * Evidence: SpawnFourPointEffect calls this when no record is available. func_017E40
 *   subtracts the amount recorded in D_0021C604 when settling the remaining award.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x049E50
 */
typedef struct { char pad[0x1C68]; unsigned int count; } Global;
extern char *D_001E2EAC;
extern unsigned int D_0021C604;
extern int func_0287D8(unsigned int);
extern void func_0B1920(int);
void func_049D08(int amount) {
 if(func_0287D8(6)) *(unsigned int *)(D_001E2EAC+0x1C68)+=(unsigned int)amount*2;
 else *(unsigned int *)(D_001E2EAC+0x1C68)+=amount;
 func_0B1920(75);
 D_0021C604+=amount;
 if(*(unsigned int *)(D_001E2EAC+0x1C68)>99999999) *(unsigned int *)(D_001E2EAC+0x1C68)=99999999;
}
