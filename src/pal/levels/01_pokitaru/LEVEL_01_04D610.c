/* RAC5 role
 * Symbol: func_04D610
 * Name: AddPickupAward
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Credit the pickup, doubling it for option 6, and cap the total at 99,999,999.
 *   Record only the original amount and request a 75-tick display.
 * Evidence: SpawnFourPointEffect calls this when no record is available. func_019590
 *   subtracts the amount recorded in D_0022F884 when settling the remaining award.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x04D758
 */
typedef struct { char pad[0x1C68]; unsigned int count; } Global;
extern char *D_001F3FAC;
extern unsigned int D_0022F884;
extern int func_02A3F0(unsigned int);
extern void func_0B7050(int);
void func_04D610(int amount) {
 if(func_02A3F0(6)) *(unsigned int *)(D_001F3FAC+0x1C68)+=(unsigned int)amount*2;
 else *(unsigned int *)(D_001F3FAC+0x1C68)+=amount;
 func_0B7050(75);
 D_0022F884+=amount;
 if(*(unsigned int *)(D_001F3FAC+0x1C68)>99999999) *(unsigned int *)(D_001F3FAC+0x1C68)=99999999;
}
