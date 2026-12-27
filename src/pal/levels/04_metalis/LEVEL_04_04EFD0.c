/* RAC5 role
 * Symbol: func_04EFD0
 * Name: AddPickupAward
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Credit the pickup, doubling it for option 6, and cap the total at 99,999,999.
 *   Record only the original amount and request a 75-tick display.
 * Evidence: SpawnFourPointEffect calls this when no record is available. func_0192F0
 *   subtracts the amount recorded in D_0024A084 when settling the remaining award.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x04F118
 */
typedef struct { char pad[0x1C68]; unsigned int count; } Global;
extern char *D_0020D12C;
extern unsigned int D_0024A084;
extern int func_029E98(unsigned int);
extern void func_0BC858(int);
void func_04EFD0(int amount) {
 if(func_029E98(6)) *(unsigned int *)(D_0020D12C+0x1C68)+=(unsigned int)amount*2;
 else *(unsigned int *)(D_0020D12C+0x1C68)+=amount;
 func_0BC858(75);
 D_0024A084+=amount;
 if(*(unsigned int *)(D_0020D12C+0x1C68)>99999999) *(unsigned int *)(D_0020D12C+0x1C68)=99999999;
}
