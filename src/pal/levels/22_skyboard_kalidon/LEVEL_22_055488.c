/* RAC5 role
 * Symbol: func_func_055488
 * Name: SwitchFlightMode
 * Kind: descriptive
 * Subsystem: Player / Giant flight
 * Confidence: medium
 * Behavior: Switches the player to flight mode 5 unless already there. Requests action
 *   0x3E, sets two camera values to about 133.336 and selects camera mode 4.
 * Evidence: func_057DD8 checks the current mode before ChangeFlightMode. Both values in
 *   D_0018AB78 use the same scaled interval.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0555A8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad[0x108];
    unsigned char b108;
} Rec;

typedef struct {
    char pad[0x15C];
    float f15c;
    float f160;
    char pad2[0x52];
    unsigned char b1b6;
} Other;

extern Rec D_00186D40;
extern Other D_0018AB78;

extern int func_057DD8(void);
extern void func_0573D0(Rec *a0, unsigned char a1, int a2);
extern int func_043310(Rec *a0, int a1, int a2, int a3, float a4, float a5);

void func_func_055488(void)
{
    Rec *s0 = &D_00186D40;

    if (func_057DD8() != 0) {
        func_0573D0(s0, s0->b108, 5);
        func_043310(s0, 0x3E, 0, 1, 0.125f, 0.0f);
        D_0018AB78.f160 = (160.00319f / STEP);
        D_0018AB78.f15c = (160.00319f / STEP);
        D_0018AB78.b1b6 = 4;
    }
}
