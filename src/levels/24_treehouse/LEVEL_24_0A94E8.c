/* RAC5 role
 * Symbol: func_0A94E8
 * Name: ResetHudSystems
 * Kind: descriptive
 * Subsystem: HUD / Setup
 * Confidence: medium
 * Behavior: Brings the HUD systems to their starting state. Applies the
 *   aspect ratio setting, scans the font palettes, places two widgets at 240,
 *   136, clears two globals, sets up the resource zone for the current
 *   resource number and the supplied position, then runs the reset step of
 *   each HUD part and clears two draw records.
 * Evidence: func_0A2EB0 is MCP_InitMaxCharDrop. func_0A0398 finds the zone
 *   that holds the position and func_0A0218 accepts resource numbers below 11.
 *   The point 240, 136 is the centre of a 480 by 272 layout. func_1273D0
 *   clears the records at D_002E9460 and D_002E9568. The level start code
 *   calls this body with a position; most of the parts reset here are not
 *   identified.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0A94E8; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0A94E8 */
/* USA LEVEL_02.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0AFC70.c
   (LEVEL_01.REL 0x0AFC70, matched in PR #475), placed at 0x0B6580. Calls and data
   use this module's local addresses. */
extern unsigned char D_001CCA74;
extern int D_001CCA70;
extern unsigned int D_002E9460[];
extern unsigned int D_002E9568[];

struct ScreenConfig {
    char pad[0x1c6c];
    int resource;
};
extern struct ScreenConfig *D_001C4C2C;

extern void func_0A94A8(void);
extern void func_0A2EB0(void);
extern void func_0D06E8(int, int);
extern void func_0D1468(int, int);
extern void func_09F7F0(void);
extern void func_0AEC90(void *);
extern void func_0ACD88(void);
extern int func_0A0398(int, float *);
extern void func_09FF18(void);
extern int func_0A0218(unsigned int);
extern long long func_0A0230(void);
extern void func_0C3908(void);
extern void func_0B0750(void);
extern void func_0ABA60(void);
extern void func_0ABEC8(void);
extern void func_0AF268(void);
extern void func_0AE658(void);
extern void func_0D0038(void);
extern void func_0D0FC8(void);
extern void func_0AC1A0(void);
extern void func_0ACA10(void);
extern void func_0AFF30(void);
extern void func_0AACE8(void);
extern void func_0AF558(void);
extern void func_0D4B00(void);
extern void func_1273D0(unsigned int *);

void func_0A94E8(char *position)
{
    func_0A94A8();
    func_0A2EB0();
    func_0D06E8(240, 136);
    func_0D1468(240, 136);
    func_09F7F0();
    D_001CCA70 = 0;
    D_001CCA74 = 0;
    func_0AEC90(0);
    func_0ACD88();
    func_0A0398(D_001C4C2C->resource, (float *)position);
    ((int (*)(void))func_09FF18)();
    if (!func_0A0218(D_001C4C2C->resource))
        ((int (*)(void))func_0A0230)();
    func_0C3908();
    func_0B0750();
    func_0ABA60();
    func_0ABEC8();
    func_0AF268();
    func_0AE658();
    func_0D0038();
    func_0D0FC8();
    func_0AC1A0();
    func_0ACA10();
    func_0AFF30();
    func_0AACE8();
    func_0AF558();
    func_0D4B00();
    func_1273D0(D_002E9460);
    func_1273D0(D_002E9568);
}
