/* RAC5 role
 * Symbol: func_0AAED8
 * Name: CloseMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the teardown function of the current menu mode.
 * Evidence: Its case table has 56 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0AAED8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0AAED8 */
typedef struct {
    unsigned int words[3];
    void (*enter)(void);
    void (*leave)(void);
} ModeCallbacks;

extern unsigned int D_00267C80;
extern const ModeCallbacks D_001ADFE4[];

extern void func_0B9ED0(void);
extern void func_0B3D50(void);
extern void func_0C3118(void);
extern void func_0B0CB8(void);
extern void func_0B8470(void);
extern void func_0AEBC8(void);
extern void func_0AF438(void);
extern void func_0BFA08(void);
extern void func_0BAB60(void);
extern void func_0C3CD0(void);
extern void func_0C4278(void);
extern void func_0C4850(void);
extern void func_0C4BD8(void);
extern void func_0AD150(void);
extern void func_0ADFF8(void);
extern void func_0B2250(void);
extern void func_0B22F8(void);
extern void func_0B2D70(void);
extern void func_0B4C88(void);
extern void func_0B8638(void);
extern void func_0B3068(void);
extern void func_0B7D38(void);
extern void func_0B8768(void);
extern void func_0B2808(void);
extern void func_0BAC48(void);
extern void func_0BB1E0(void);
extern void func_0BBEC0(void);
extern void func_0BD3A8(void);
extern void func_0BDA00(void);
extern void func_0C1438(void);
extern void func_0B3940(void);
extern void func_0C5130(void);
extern void func_0B1EB8(void);
extern void func_0AF4E0(void);
extern void func_11BCD0(void);

void func_0AAED8(void)
{
    unsigned int mode = D_00267C80;

    if (mode >= 39 && mode < 54) {
        ((const ModeCallbacks *)(mode * sizeof(ModeCallbacks) + (unsigned int)D_001ADFE4))->leave();
        return;
    }

    switch (mode) {
    case 1:
        func_0B9ED0();
        break;
    case 2:
        func_0B3D50();
        break;
    case 4:
        func_0C3118();
        break;
    case 5:
        func_0B0CB8();
        break;
    case 6:
        func_0B8470();
        break;
    case 7:
        func_0AEBC8();
        break;
    case 8:
        func_0AF438();
        break;
    case 9:
    case 18:
        func_0BFA08();
        break;
    case 10:
        func_0BAB60();
        break;
    case 11:
        func_0C3CD0();
        break;
    case 21:
        func_0C4278();
        break;
    case 22:
        func_0C4850();
        break;
    case 24:
        func_0C4BD8();
        break;
    case 12:
        func_0AD150();
        break;
    case 20:
        func_0ADFF8();
        break;
    case 13:
        func_0B2250();
        break;
    case 26:
        func_0B22F8();
        break;
    case 27:
        func_0B2D70();
        break;
    case 56:
        func_0B4C88();
        break;
    case 34:
        func_0B8638();
        break;
    case 35:
        func_0B3068();
        break;
    case 38:
        func_0B7D38();
        break;
    case 37:
        func_0B8768();
        break;
    case 28:
        func_0B2808();
        break;
    case 29:
        func_0BAC48();
        break;
    case 30:
        func_0BB1E0();
        break;
    case 31:
        func_0BBEC0();
        break;
    case 32:
        func_0BD3A8();
        break;
    case 33:
        func_0BDA00();
        break;
    case 14:
        func_0C1438();
        break;
    case 15:
        func_0B3940();
        break;
    case 19:
        func_0C5130();
        break;
    case 16:
        func_0B1EB8();
        break;
    case 17:
        func_0AF4E0();
        break;
    case 36:
        func_11BCD0();
        break;
    }
}
