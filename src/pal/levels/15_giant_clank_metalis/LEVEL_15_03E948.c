/* RAC5 role
 * Symbol: func_03E948
 * Name: AddPickupAward
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Credit the pickup, doubling it for option 6, and cap the total at 99,999,999.
 *   Record only the original amount and request a 75-tick display.
 * Evidence: SpawnFourPointEffect calls this when no record is available. func_0158D8
 *   subtracts the amount recorded in D_00177A04 when settling the remaining award.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x03EA00
 */
typedef struct { char pad[0x1C68]; unsigned int count; } Global;
extern char *D_00148C2C;
extern unsigned int D_00177A04;
extern int func_023BC8(unsigned int);
extern void func_097560(int);
void func_03E948(int amount) {
 if(func_023BC8(6)) *(unsigned int *)(D_00148C2C+0x1C68)+=(unsigned int)amount*2;
 else *(unsigned int *)(D_00148C2C+0x1C68)+=amount;
 func_097560(75);
 D_00177A04+=amount;
 if(*(unsigned int *)(D_00148C2C+0x1C68)>99999999) *(unsigned int *)(D_00148C2C+0x1C68)=99999999;
}
