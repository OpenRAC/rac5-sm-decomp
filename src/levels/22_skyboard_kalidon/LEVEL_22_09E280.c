/* RAC5 role
 * Symbol: func_09E280
 * Name: ResetHudSystems
 * Kind: descriptive
 * Subsystem: HUD / Setup
 * Confidence: medium
 * Behavior: Brings the HUD systems to their starting state. Applies the
 *   aspect ratio setting, scans the font palettes, places two widgets at 240,
 *   136, clears two globals, sets up the resource zone for the current
 *   resource number and the supplied position, then runs the reset step of
 *   each HUD part and clears two draw records.
 * Evidence: func_097C48 is MCP_InitMaxCharDrop. func_095130 finds the zone
 *   that holds the position and func_094FB0 accepts resource numbers below 11.
 *   The point 240, 136 is the centre of a 480 by 272 layout. func_108DA0
 *   clears the records at D_00273160 and D_00273268. The level start code
 *   calls this body with a position; most of the parts reset here are not
 *   identified.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x09E280; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x09E280 */
/* USA LEVEL_02.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0AFC70.c
   (LEVEL_01.REL 0x0AFC70, matched in PR #475), placed at 0x0B6580. Calls and data
   use this module's local addresses. */
extern unsigned char D_0015B174;
extern int D_0015B170;
extern unsigned int D_00273160[];
extern unsigned int D_00273268[];

struct ScreenConfig {
    char pad[0x1c6c];
    int resource;
};
extern struct ScreenConfig *D_0015332C;

extern void func_09E240(void);
extern void func_097C48(void);
extern void func_0C52D0(int, int);
extern void func_0C6040(int, int);
extern void func_094558(void);
extern void func_0A39E0(void *);
extern void func_0A1B90(void);
extern int func_095130(int, float *);
extern void func_094CB0(void);
extern int func_094FB0(unsigned int);
extern long long func_094FC8(void);
extern void func_0B8588(void);
extern void func_0A5410(void);
extern void func_0A0868(void);
extern void func_0A0CD0(void);
extern void func_0A3FB8(void);
extern void func_0A33D8(void);
extern void func_0C4C28(void);
extern void func_0C5BA0(void);
extern void func_0A0FA8(void);
extern void func_0A1818(void);
extern void func_0A4BF0(void);
extern void func_09FA80(void);
extern void func_0A4218(void);
extern void func_0C96D8(void);
extern void func_108DA0(unsigned int *);

void func_09E280(char *position)
{
    func_09E240();
    func_097C48();
    func_0C52D0(240, 136);
    func_0C6040(240, 136);
    func_094558();
    D_0015B170 = 0;
    D_0015B174 = 0;
    func_0A39E0(0);
    func_0A1B90();
    func_095130(D_0015332C->resource, (float *)position);
    ((int (*)(void))func_094CB0)();
    if (!func_094FB0(D_0015332C->resource))
        ((int (*)(void))func_094FC8)();
    func_0B8588();
    func_0A5410();
    func_0A0868();
    func_0A0CD0();
    func_0A3FB8();
    func_0A33D8();
    func_0C4C28();
    func_0C5BA0();
    func_0A0FA8();
    func_0A1818();
    func_0A4BF0();
    func_09FA80();
    func_0A4218();
    func_0C96D8();
    func_108DA0(D_00273160);
    func_108DA0(D_00273268);
}
