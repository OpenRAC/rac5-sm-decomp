/* RAC5 role
 * Symbol: func_04DBE0
 * Name: AddPickupAward
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Credit the pickup, doubling it for option 6, and cap the total at 99,999,999.
 *   Record only the original amount and request a 75-tick display.
 * Evidence: SpawnFourPointEffect calls this when no record is available. func_019D00
 *   subtracts the amount recorded in D_00245184 when settling the remaining award.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x04DD28
 */
typedef struct { char pad[0x1C68]; unsigned int count; } Global;
extern char *D_002082AC;
extern unsigned int D_00245184;
extern int func_02A730(unsigned int);
extern void func_0B90B0(int);
void func_04DBE0(int amount) {
 if(func_02A730(6)) *(unsigned int *)(D_002082AC+0x1C68)+=(unsigned int)amount*2;
 else *(unsigned int *)(D_002082AC+0x1C68)+=amount;
 func_0B90B0(75);
 D_00245184+=amount;
 if(*(unsigned int *)(D_002082AC+0x1C68)>99999999) *(unsigned int *)(D_002082AC+0x1C68)=99999999;
}
