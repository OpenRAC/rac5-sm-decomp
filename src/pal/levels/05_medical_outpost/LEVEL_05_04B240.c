/* RAC5 role
 * Symbol: func_04B240
 * Name: AddPickupAward
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Credit the pickup, doubling it for option 6, and cap the total at 99,999,999.
 *   Record only the original amount and request a 75-tick display.
 * Evidence: SpawnFourPointEffect calls this when no record is available. func_018C58
 *   subtracts the amount recorded in D_0021B584 when settling the remaining award.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x04B388
 */
typedef struct { char pad[0x1C68]; unsigned int count; } Global;
extern char *D_001E332C;
extern unsigned int D_0021B584;
extern int func_029068(unsigned int);
extern void func_0B55F8(int);
void func_04B240(int amount) {
 if(func_029068(6)) *(unsigned int *)(D_001E332C+0x1C68)+=(unsigned int)amount*2;
 else *(unsigned int *)(D_001E332C+0x1C68)+=amount;
 func_0B55F8(75);
 D_0021B584+=amount;
 if(*(unsigned int *)(D_001E332C+0x1C68)>99999999) *(unsigned int *)(D_001E332C+0x1C68)=99999999;
}
