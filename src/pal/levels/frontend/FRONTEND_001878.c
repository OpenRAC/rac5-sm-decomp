/* RAC5 role
 * Symbol: func_001878
 * Name: RunFrontEndFrame
 * Kind: descriptive
 * Subsystem: Front end
 * Confidence: high
 * Behavior: Test the memory card, update alerts and run the handlers for the current
 *   screen. Return the transition result for mode 7 and zero otherwise.
 * Evidence: MEMCARD_Test and func_020A38 precede the mode switch. Only func_002020
 *   supplies a return value.
 * Scope: SCES_550.19, FRONTEND.REL + 0x0018C0
 */
extern unsigned char D_00027E44;
extern unsigned int D_00027E34;
extern int D_0010B9D0;
extern int D_00027E2C;
extern unsigned char g_par_hackUpdateOnlyRun;
extern void MEMCARD_Test__Fi(int value);
extern int ANIM_GetBufferUsedSize__Fv(void);
extern int func_005650(int index);
extern void func_00AB70(int index, unsigned int value, unsigned char first,
                        unsigned char second, unsigned char third, int extra);
extern int func_002020(void);
extern void func_0066E0(int value);
extern void func_006850(int value, unsigned int mask);
extern void func_002DD8(int blocking);
extern void func_020A38(void);
extern void func_001DE8(void);
extern void func_001E08(void);
extern void func_001EE8(void);
extern void func_002010(void);
extern void func_002158(void);
extern void func_0021B0(void);
extern void func_0021D0(void);
extern void func_002200(void);
extern void func_002220(void);
extern void func_019788(void);
extern void func_019860(void);
extern void func_01B368(void);
extern void func_01B660(void);
extern void func_01B850(void);
extern void func_01B4C8(void);
extern void func_01B5C0(void);
extern void func_01BA88(void);
extern void func_01C318(void);
extern void func_0161A8(void);
extern void func_01B330(void);
extern void func_016200(void);
extern void func_0197F8(void);
extern void func_001E10(void);
extern void func_001EB0(void);
extern void func_01E600(void);
extern void func_0225B8(void);
extern void func_021CB0(void);
extern void func_00AB28(void);
extern void func_001BC8(void);
extern void func_0034D8(void);
extern void func_001550(void);

static inline int mode_is(int mode)
{
    return D_0010B9D0 == mode;
}

int func_001878(void)
{
    int result = 0;

    D_00027E44 = 0;
    MEMCARD_Test__Fi(func_005650(1));
    func_020A38();

    if (D_00027E34)
        --D_00027E34;
    else
        func_00AB70(5, 0xB0000000u, 38, 38, 2, 0);

    switch (D_0010B9D0) {
    case 1:
        func_001DE8();
        func_001E08();
        break;
    case 4:
        func_001EE8();
        func_002010();
        g_par_hackUpdateOnlyRun = 0;
        D_00027E2C = ANIM_GetBufferUsedSize__Fv();
        break;
    case 7:
        result = func_002020();
        func_002158();
        break;
    case 8:
        func_0021B0();
        func_0021D0();
        break;
    case 9:
        func_002200();
        func_002220();
        break;
    case 11:
        func_019788();
        func_019860();
        func_01B368();
        break;
    case 12:
        func_019788();
        func_01B660();
        func_01B850();
        break;
    case 13:
        func_019788();
        func_01B4C8();
        func_01B5C0();
        break;
    case 14:
        func_019788();
        func_01BA88();
        func_01C318();
        break;
    case 15:
        func_019788();
        func_0161A8();
        func_0066E0(1);
        func_01B330();
        func_016200();
        func_0197F8();
        func_006850(0, 0xFFFFFFFFu);
        break;
    case 10:
        func_001E10();
        func_001EB0();
        break;
    }

    func_01E600();
    func_0225B8();
    func_021CB0();
    func_00AB28();
    func_002DD8(0);
    func_001BC8();
    func_0034D8();
    if (!mode_is(1))
        func_001550();
    return result;
}

/* Pinned GNU EE reproduces the 612-byte body and 60-byte table in FRONTEND.
   The startup caller discards the return value and declares the function void.
   Confirm its declaration against the integer result before integration. */
