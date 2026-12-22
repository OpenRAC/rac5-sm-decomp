/* RAC5 role
 * Symbol: func_0C74B8
 * Name: CloseMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the close function of the current menu mode.
 * Evidence: Its case table has 56 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0C74B8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0C74B8 */
extern int D_00377CC0;
extern void func_0D6238(void);
extern void func_0D0228(void);
extern void func_0DF488(void);
extern void func_0CD1E8(void);
extern void func_0D4A90(void);
extern void func_0CB118(void);
extern void func_0CB960(void);
extern void func_0DBD78(void);
extern void func_0D6EC8(void);
extern void func_0E0050(void);
extern void func_0E05F8(void);
extern void func_0E0BD0(void);
extern void func_0E0F58(void);
extern void func_0C96A8(void);
extern void func_0CA550(void);
extern void func_0CE780(void);
extern void func_0CE828(void);
extern void func_0CF2A0(void);
extern void func_0D1A00(void);
extern void func_0D4C58(void);
extern void func_0CF598(void);
extern void func_0D42D8(void);
extern void func_0D4D88(void);
extern void func_0CED38(void);
extern void func_0D6FB0(void);
extern void func_0D7548(void);
extern void func_0D8228(void);
extern void func_0D9710(void);
extern void func_0D9D68(void);
extern void func_0DD7A8(void);
extern void func_0CFE18(void);
extern void func_0E14B0(void);
extern void func_0CE3E8(void);
extern void func_0CBA10(void);

void func_0C74B8(void)
{
    switch (D_00377CC0) {
    case 1:
        func_0D6238();
        break;
    case 2:
        func_0D0228();
        break;
    case 4:
        func_0DF488();
        break;
    case 5:
        func_0CD1E8();
        break;
    case 6:
        func_0D4A90();
        break;
    case 7:
        func_0CB118();
        break;
    case 8:
        func_0CB960();
        break;
    case 9:
    case 18:
        func_0DBD78();
        break;
    case 10:
        func_0D6EC8();
        break;
    case 11:
        func_0E0050();
        break;
    case 21:
        func_0E05F8();
        break;
    case 22:
        func_0E0BD0();
        break;
    case 24:
        func_0E0F58();
        break;
    case 12:
        func_0C96A8();
        break;
    case 20:
        func_0CA550();
        break;
    case 13:
        func_0CE780();
        break;
    case 26:
        func_0CE828();
        break;
    case 27:
        func_0CF2A0();
        break;
    case 56:
        func_0D1A00();
        break;
    case 34:
        func_0D4C58();
        break;
    case 35:
        func_0CF598();
        break;
    case 38:
        func_0D42D8();
        break;
    case 37:
        func_0D4D88();
        break;
    case 28:
        func_0CED38();
        break;
    case 29:
        func_0D6FB0();
        break;
    case 30:
        func_0D7548();
        break;
    case 31:
        func_0D8228();
        break;
    case 32:
        func_0D9710();
        break;
    case 33:
        func_0D9D68();
        break;
    case 14:
        func_0DD7A8();
        break;
    case 15:
        func_0CFE18();
        break;
    case 19:
        func_0E14B0();
        break;
    case 16:
        func_0CE3E8();
        break;
    case 17:
        func_0CBA10();
        break;
        break;
    }
}
