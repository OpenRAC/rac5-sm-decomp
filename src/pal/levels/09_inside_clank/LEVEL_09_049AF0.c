/* RAC5 role
 * Symbol: func_049AF0
 * Name: AddPickupAward
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Credit the pickup, doubling it for option 6, and cap the total at 99,999,999.
 *   Record only the original amount and request a 75-tick display.
 * Evidence: SpawnFourPointEffect calls this when no record is available. func_018A00
 *   subtracts the amount recorded in D_00217004 when settling the remaining award.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x049C38
 */
typedef struct { char pad[0x1C68]; unsigned int count; } Global;
extern char *D_001DDDAC;
extern unsigned int D_00217004;
extern int func_029258(unsigned int);
extern void func_0B4300(int);
void func_049AF0(int amount) {
 if(func_029258(6)) *(unsigned int *)(D_001DDDAC+0x1C68)+=(unsigned int)amount*2;
 else *(unsigned int *)(D_001DDDAC+0x1C68)+=amount;
 func_0B4300(75);
 D_00217004+=amount;
 if(*(unsigned int *)(D_001DDDAC+0x1C68)>99999999) *(unsigned int *)(D_001DDDAC+0x1C68)=99999999;
}
