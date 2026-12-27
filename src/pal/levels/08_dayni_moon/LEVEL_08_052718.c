/* RAC5 role
 * Symbol: func_052718
 * Name: AddPickupAward
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Credit the pickup, doubling it for option 6, and cap the total at 99,999,999.
 *   Record only the original amount and request a 75-tick display.
 * Evidence: SpawnFourPointEffect calls this when no record is available. func_019F80
 *   subtracts the amount recorded in D_0027EB04 when settling the remaining award.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x052860
 */
typedef struct { char pad[0x1C68]; unsigned int count; } Global;
extern char *D_0023CB2C;
extern unsigned int D_0027EB04;
extern int func_02A968(unsigned int);
extern void func_0C1F40(int);
void func_052718(int amount) {
 if(func_02A968(6)) *(unsigned int *)(D_0023CB2C+0x1C68)+=(unsigned int)amount*2;
 else *(unsigned int *)(D_0023CB2C+0x1C68)+=amount;
 func_0C1F40(75);
 D_0027EB04+=amount;
 if(*(unsigned int *)(D_0023CB2C+0x1C68)>99999999) *(unsigned int *)(D_0023CB2C+0x1C68)=99999999;
}
