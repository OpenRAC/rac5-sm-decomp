/* RAC5 role
 * Symbol: func_046990
 * Name: AddPickupAward
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Credit the pickup, doubling it for option 6, and cap the total at 99,999,999.
 *   Record only the original amount and request a 75-tick display.
 * Evidence: SpawnFourPointEffect calls this when no record is available. func_0181F8
 *   subtracts the amount recorded in D_001FCD04 when settling the remaining award.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x046A78
 */
typedef struct { char pad[0x1C68]; unsigned int count; } Global;
extern char *D_001C73AC;
extern unsigned int D_001FCD04;
extern int func_027F60(unsigned int);
extern void func_0ADE18(int);
void func_046990(int amount) {
 if(func_027F60(6)) *(unsigned int *)(D_001C73AC+0x1C68)+=(unsigned int)amount*2;
 else *(unsigned int *)(D_001C73AC+0x1C68)+=amount;
 func_0ADE18(75);
 D_001FCD04+=amount;
 if(*(unsigned int *)(D_001C73AC+0x1C68)>99999999) *(unsigned int *)(D_001C73AC+0x1C68)=99999999;
}
