/* RAC5 role
 * Symbol: func_0AAC10
 * Name: OpenMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the setup function of the current menu mode.
 * Evidence: It calls func_0C29C8 (ResetWeaponGridView), func_0BA418
 *   (OpenSelectionGrid), func_0AC9D8 (ResetOverlayView), func_0BB780
 *   (OpenItemSetScreen). Its case table has 56 entries. The meaning of the
 *   single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0AAC10; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0AAC10 */
typedef struct {
    unsigned int words[3];
    void (*enter)(void);
    void (*leave)(void);
} ModeCallbacks;

extern unsigned int D_00276D00;
extern const ModeCallbacks D_001BBE6C[];

typedef struct { float f[4]; } Vec4;
extern float D_001ABF1C, D_001ABF20;
extern Vec4 D_00276D50;
extern void func_0B36F0(float, float);
extern void func_0B3708(Vec4 *);

extern void func_0B2DD0(void);
extern void func_0B37F0(void);
extern void func_0C29C8(void);
extern void func_0B0640(void);
extern void func_0B7E48(void);
extern void func_0B8448(void);
extern void func_0AE630(void);
extern void func_0AEEA0(void);
extern void func_0BEDF8(void);
extern void func_0BA418(void);
extern void func_0C3120(void);
extern void func_0C3830(void);
extern void func_0C42C8(void);
extern void func_0C4650(void);
extern void func_0AC9D8(void);
extern void func_0AD3E8(void);
extern void func_0B1CA0(void);
extern void func_0B1D70(void);
extern void func_0B2738(void);
extern void func_0B45A0(void);
extern void func_0B80A0(void);
extern void func_0B2A88(void);
extern void func_0B77A0(void);
extern void func_0B81F8(void);
extern void func_0B21B0(void);
extern void func_0BA6C0(void);
extern void func_0BAC28(void);
extern void func_0BB780(void);
extern void func_0BCCE8(void);
extern void func_0BD438(void);
extern void func_0C0968(void);
extern void func_0B32B8(void);
extern void func_0C4BA0(void);
extern void func_0B0F98(void);
extern void func_0AEF58(void);
extern void func_11B2D0(void);

void func_0AAC10(void)
{
    unsigned int mode = D_00276D00;

    if (mode >= 39 && mode < 54) {
        ((const ModeCallbacks *)(mode * sizeof(ModeCallbacks) + (unsigned int)D_001BBE6C))->enter();
        return;
    }

    switch (mode) {
    case 3:
        func_0B2DD0();
        break;
    case 2:
        func_0B36F0(D_001ABF1C, D_001ABF20);
        func_0B3708(&D_00276D50);
        func_0B37F0();
        break;
    case 4:
        func_0C29C8();
        break;
    case 5:
        func_0B0640();
        break;
    case 6:
        func_0B7E48();
        break;
    case 1:
        func_0B8448();
        break;
    case 7:
        func_0AE630();
        break;
    case 8:
        func_0AEEA0();
        break;
    case 9:
    case 18:
        func_0BEDF8();
        break;
    case 10:
        func_0BA418();
        break;
    case 11:
        func_0C3120();
        break;
    case 21:
        func_0C3830();
        break;
    case 22:
        func_0C42C8();
        break;
    case 24:
        func_0C4650();
        break;
    case 12:
        func_0AC9D8();
        break;
    case 20:
        func_0AD3E8();
        break;
    case 13:
        func_0B1CA0();
        break;
    case 26:
        func_0B1D70();
        break;
    case 27:
        func_0B2738();
        break;
    case 56:
        func_0B45A0();
        break;
    case 34:
        func_0B80A0();
        break;
    case 35:
        func_0B2A88();
        break;
    case 38:
        func_0B77A0();
        break;
    case 37:
        func_0B81F8();
        break;
    case 28:
        func_0B21B0();
        break;
    case 29:
        func_0BA6C0();
        break;
    case 30:
        func_0BAC28();
        break;
    case 31:
        func_0BB780();
        break;
    case 32:
        func_0BCCE8();
        break;
    case 33:
        func_0BD438();
        break;
    case 14:
        func_0C0968();
        break;
    case 15:
        func_0B32B8();
        break;
    case 19:
        func_0C4BA0();
        break;
    case 16:
        func_0B0F98();
        break;
    case 17:
        func_0AEF58();
        break;
    case 36:
        func_11B2D0();
        break;
    }
}
