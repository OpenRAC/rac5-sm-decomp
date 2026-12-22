/* RAC5 role
 * Symbol: func_0B6E90
 * Name: CloseMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the close function of the current menu mode.
 * Evidence: Its case table has 56 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0B6E90; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0B6E90 */
extern int D_003157C0;
extern void func_0C5B90(void);
extern void func_0BFC00(void);
extern void func_0CEDE0(void);
extern void func_0BCBC0(void);
extern void func_0C4468(void);
extern void func_0BAAF0(void);
extern void func_0BB338(void);
extern void func_0CB6D0(void);
extern void func_0C6820(void);
extern void func_0CF998(void);
extern void func_0CFF40(void);
extern void func_0D0518(void);
extern void func_0D08A0(void);
extern void func_0B9080(void);
extern void func_0B9F28(void);
extern void func_0BE158(void);
extern void func_0BE200(void);
extern void func_0BEC78(void);
extern void func_0C13D8(void);
extern void func_0C4630(void);
extern void func_0BEF70(void);
extern void func_0C3CB0(void);
extern void func_0C4760(void);
extern void func_0BE710(void);
extern void func_0C6908(void);
extern void func_0C6EA0(void);
extern void func_0C7B80(void);
extern void func_0C9068(void);
extern void func_0C96C0(void);
extern void func_0CD100(void);
extern void func_0BF7F0(void);
extern void func_0D0DF8(void);
extern void func_0BDDC0(void);
extern void func_0BB3E8(void);

void func_0B6E90(void)
{
    switch (D_003157C0) {
    case 1:
        func_0C5B90();
        break;
    case 2:
        func_0BFC00();
        break;
    case 4:
        func_0CEDE0();
        break;
    case 5:
        func_0BCBC0();
        break;
    case 6:
        func_0C4468();
        break;
    case 7:
        func_0BAAF0();
        break;
    case 8:
        func_0BB338();
        break;
    case 9:
    case 18:
        func_0CB6D0();
        break;
    case 10:
        func_0C6820();
        break;
    case 11:
        func_0CF998();
        break;
    case 21:
        func_0CFF40();
        break;
    case 22:
        func_0D0518();
        break;
    case 24:
        func_0D08A0();
        break;
    case 12:
        func_0B9080();
        break;
    case 20:
        func_0B9F28();
        break;
    case 13:
        func_0BE158();
        break;
    case 26:
        func_0BE200();
        break;
    case 27:
        func_0BEC78();
        break;
    case 56:
        func_0C13D8();
        break;
    case 34:
        func_0C4630();
        break;
    case 35:
        func_0BEF70();
        break;
    case 38:
        func_0C3CB0();
        break;
    case 37:
        func_0C4760();
        break;
    case 28:
        func_0BE710();
        break;
    case 29:
        func_0C6908();
        break;
    case 30:
        func_0C6EA0();
        break;
    case 31:
        func_0C7B80();
        break;
    case 32:
        func_0C9068();
        break;
    case 33:
        func_0C96C0();
        break;
    case 14:
        func_0CD100();
        break;
    case 15:
        func_0BF7F0();
        break;
    case 19:
        func_0D0DF8();
        break;
    case 16:
        func_0BDDC0();
        break;
    case 17:
        func_0BB3E8();
        break;
        break;
    }
}
