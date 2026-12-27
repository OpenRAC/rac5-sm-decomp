/* RAC5 role
 * Symbol: func_0F5360
 * Name: UpdateSceneTransition
 * Kind: descriptive
 * Subsystem: Giant Clank / Scene update
 * Confidence: high
 * Behavior: Handles the Giant Clank message and white fade. State two waits for
 *   confirmation after submitting text 5707. State three advances a 75 frame fade before
 *   handing off.
 * Evidence: UpdateGiantClankScene calls this routine. The fade uses one minus the
 *   fraction remaining and calls func_0F5310 after the timer goes negative.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0F6588
 */
struct Q0F5360 {
    char pad0[0x24];
    int w24;
};

struct G0F5360 {
    char pad0[0x44040];
    int state;
    float f4044;
    char pad4048[0x28];
    float f4070;
    char pad4074[0xF8];
    struct Q0F5360 *q;
};

extern struct G0F5360 D_002A8B58;
extern char D_002A8AC0[];

extern float ceilf(float x);
extern void func_1372F0(void);
extern int func_0001A8(int a);
extern int func_000200(int a);
extern int func_0F1378(int a);
extern int func_089608(char *p, int id, int a, int b, int c);
extern void func_0B7590(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0B7098(void);
extern void func_0868C8(int a, unsigned int b, unsigned char c, int d, int e, int f);
extern void func_0F5310(void);

void func_0F5360(void)
{
    D_002A8B58.f4070 = 0.0f;
    switch (D_002A8B58.state) {
    case 2:
        func_1372F0();
        func_089608(D_002A8AC0, 0x40B, func_0F1378(func_0001A8(D_002A8B58.q->w24)), func_0F1378(func_000200(D_002A8B58.q->w24)), 0);
        func_0B7590(1, D_002A8AC0, (const char *)(func_0F1378(0x164B)), 0);
        if (func_0B7098() == 1) {
            D_002A8B58.state = 0;
        }
        break;
    case 3:
        func_1372F0();
        D_002A8B58.f4070 = 1.0f - D_002A8B58.f4044 / 75.0f;
        func_0868C8(0, 0xFFFFFFFF, (int)ceilf(255.0f / 75.0f), 0x26, 2, 0);
        D_002A8B58.f4044 = D_002A8B58.f4044 - 1.0f;
        if (D_002A8B58.f4044 < 0.0f) {
            func_0F5310();
        }
        break;
    case 1:
        break;
    }
}
