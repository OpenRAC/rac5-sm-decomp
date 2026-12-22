/* RAC5 role
 * Symbol: func_0BC378
 * Name: CloseMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the close function of the current menu mode.
 * Evidence: Its case table has 56 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0BC378; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0BC378 */
extern int D_003438C0;
extern void func_0CB078(void);
extern void func_0C50E8(void);
extern void func_0D42C8(void);
extern void func_0C20A8(void);
extern void func_0C9950(void);
extern void func_0BFFD8(void);
extern void func_0C0820(void);
extern void func_0D0BB8(void);
extern void func_0CBD08(void);
extern void func_0D4E80(void);
extern void func_0D5428(void);
extern void func_0D5A00(void);
extern void func_0D5D88(void);
extern void func_0BE568(void);
extern void func_0BF410(void);
extern void func_0C3640(void);
extern void func_0C36E8(void);
extern void func_0C4160(void);
extern void func_0C68C0(void);
extern void func_0C9B18(void);
extern void func_0C4458(void);
extern void func_0C9198(void);
extern void func_0C9C48(void);
extern void func_0C3BF8(void);
extern void func_0CBDF0(void);
extern void func_0CC388(void);
extern void func_0CD068(void);
extern void func_0CE550(void);
extern void func_0CEBA8(void);
extern void func_0D25E8(void);
extern void func_0C4CD8(void);
extern void func_0D62E0(void);
extern void func_0C32A8(void);
extern void func_0C08D0(void);

void func_0BC378(void)
{
    switch (D_003438C0) {
    case 1:
        func_0CB078();
        break;
    case 2:
        func_0C50E8();
        break;
    case 4:
        func_0D42C8();
        break;
    case 5:
        func_0C20A8();
        break;
    case 6:
        func_0C9950();
        break;
    case 7:
        func_0BFFD8();
        break;
    case 8:
        func_0C0820();
        break;
    case 9:
    case 18:
        func_0D0BB8();
        break;
    case 10:
        func_0CBD08();
        break;
    case 11:
        func_0D4E80();
        break;
    case 21:
        func_0D5428();
        break;
    case 22:
        func_0D5A00();
        break;
    case 24:
        func_0D5D88();
        break;
    case 12:
        func_0BE568();
        break;
    case 20:
        func_0BF410();
        break;
    case 13:
        func_0C3640();
        break;
    case 26:
        func_0C36E8();
        break;
    case 27:
        func_0C4160();
        break;
    case 56:
        func_0C68C0();
        break;
    case 34:
        func_0C9B18();
        break;
    case 35:
        func_0C4458();
        break;
    case 38:
        func_0C9198();
        break;
    case 37:
        func_0C9C48();
        break;
    case 28:
        func_0C3BF8();
        break;
    case 29:
        func_0CBDF0();
        break;
    case 30:
        func_0CC388();
        break;
    case 31:
        func_0CD068();
        break;
    case 32:
        func_0CE550();
        break;
    case 33:
        func_0CEBA8();
        break;
    case 14:
        func_0D25E8();
        break;
    case 15:
        func_0C4CD8();
        break;
    case 19:
        func_0D62E0();
        break;
    case 16:
        func_0C32A8();
        break;
    case 17:
        func_0C08D0();
        break;
        break;
    }
}
