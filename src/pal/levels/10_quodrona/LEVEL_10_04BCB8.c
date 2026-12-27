/* RAC5 role
 * Symbol: func_04BCB8
 * Name: AddPickupAward
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Credit the pickup, doubling it for option 6, and cap the total at 99,999,999.
 *   Record only the original amount and request a 75-tick display.
 * Evidence: SpawnFourPointEffect calls this when no record is available. func_018C28
 *   subtracts the amount recorded in D_00238C84 when settling the remaining award.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x04BE00
 */
typedef struct { char pad[0x1C68]; unsigned int count; } Global;
extern char *D_001FCFAC;
extern unsigned int D_00238C84;
extern int func_02A1C8(unsigned int);
extern void func_0B82D0(int);
void func_04BCB8(int amount) {
 if(func_02A1C8(6)) *(unsigned int *)(D_001FCFAC+0x1C68)+=(unsigned int)amount*2;
 else *(unsigned int *)(D_001FCFAC+0x1C68)+=amount;
 func_0B82D0(75);
 D_00238C84+=amount;
 if(*(unsigned int *)(D_001FCFAC+0x1C68)>99999999) *(unsigned int *)(D_001FCFAC+0x1C68)=99999999;
}
