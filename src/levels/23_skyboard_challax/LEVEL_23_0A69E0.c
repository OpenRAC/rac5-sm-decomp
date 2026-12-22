/* RAC5 role
 * Symbol: func_0A69E0
 * Name: ResetHudSystems
 * Kind: descriptive
 * Subsystem: HUD / Setup
 * Confidence: medium
 * Behavior: Brings the HUD systems to their starting state. Applies the
 *   aspect ratio setting, scans the font palettes, places two widgets at 240,
 *   136, clears two globals, sets up the resource zone for the current
 *   resource number and the supplied position, then runs the reset step of
 *   each HUD part and clears two draw records.
 * Evidence: func_0A03A8 is MCP_InitMaxCharDrop. func_09D890 finds the zone
 *   that holds the position and func_09D710 accepts resource numbers below 11.
 *   The point 240, 136 is the centre of a 480 by 272 layout. func_123048
 *   clears the records at D_002EE9E0 and D_002EEAE8. The level start code
 *   calls this body with a position; most of the parts reset here are not
 *   identified.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0A69E0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0A69E0 */
/* USA LEVEL_02.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0AFC70.c
   (LEVEL_01.REL 0x0AFC70, matched in PR #475), placed at 0x0B6580. Calls and data
   use this module's local addresses. */
extern unsigned char D_001CF1F4;
extern int D_001CF1F0;
extern unsigned int D_002EE9E0[];
extern unsigned int D_002EEAE8[];

struct ScreenConfig {
    char pad[0x1c6c];
    int resource;
};
extern struct ScreenConfig *D_001C73AC;

extern void func_0A69A0(void);
extern void func_0A03A8(void);
extern void func_0CDBC0(int, int);
extern void func_0CE930(int, int);
extern void func_09CCB8(void);
extern void func_0AC1C8(void *);
extern void func_0AA2F0(void);
extern int func_09D890(int, float *);
extern void func_09D410(void);
extern int func_09D710(unsigned int);
extern long long func_09D728(void);
extern void func_0C0E78(void);
extern void func_0ADC88(void);
extern void func_0A8FC8(void);
extern void func_0A9430(void);
extern void func_0AC7A0(void);
extern void func_0ABBC0(void);
extern void func_0CD518(void);
extern void func_0CE490(void);
extern void func_0A9708(void);
extern void func_0A9F78(void);
extern void func_0AD468(void);
extern void func_0A81E0(void);
extern void func_0ACA90(void);
extern void func_0D1FC8(void);
extern void func_123048(unsigned int *);

void func_0A69E0(char *position)
{
    func_0A69A0();
    func_0A03A8();
    func_0CDBC0(240, 136);
    func_0CE930(240, 136);
    func_09CCB8();
    D_001CF1F0 = 0;
    D_001CF1F4 = 0;
    func_0AC1C8(0);
    func_0AA2F0();
    func_09D890(D_001C73AC->resource, (float *)position);
    ((int (*)(void))func_09D410)();
    if (!func_09D710(D_001C73AC->resource))
        ((int (*)(void))func_09D728)();
    func_0C0E78();
    func_0ADC88();
    func_0A8FC8();
    func_0A9430();
    func_0AC7A0();
    func_0ABBC0();
    func_0CD518();
    func_0CE490();
    func_0A9708();
    func_0A9F78();
    func_0AD468();
    func_0A81E0();
    func_0ACA90();
    func_0D1FC8();
    func_123048(D_002EE9E0);
    func_123048(D_002EEAE8);
}
