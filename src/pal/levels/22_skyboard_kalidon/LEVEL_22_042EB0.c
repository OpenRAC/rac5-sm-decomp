/* RAC5 role
 * Symbol: func_042EB0
 * Name: AddPickupAward
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Credit the pickup, doubling it for option 6, and cap the total at 99,999,999.
 *   Record only the original amount and request a 75-tick display.
 * Evidence: SpawnFourPointEffect calls this when no record is available. func_015D00
 *   subtracts the amount recorded in D_00181484 when settling the remaining award.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x042F98
 */
typedef struct { char pad[0x1C68]; unsigned int count; } Global;
extern char *D_0015332C;
extern unsigned int D_00181484;
extern int func_024988(unsigned int);
extern void func_0A55A0(int);
void func_042EB0(int amount) {
 if(func_024988(6)) *(unsigned int *)(D_0015332C+0x1C68)+=(unsigned int)amount*2;
 else *(unsigned int *)(D_0015332C+0x1C68)+=amount;
 func_0A55A0(75);
 D_00181484+=amount;
 if(*(unsigned int *)(D_0015332C+0x1C68)>99999999) *(unsigned int *)(D_0015332C+0x1C68)=99999999;
}
