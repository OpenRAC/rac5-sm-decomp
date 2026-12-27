/* RAC5 role
 * Symbol: func_1B37D8
 * Name: SetBossCamera
 * Kind: inferred
 * Subsystem: Camera
 * Confidence: medium
 * Behavior: Resets the view, binds it to the supplied object and applies a quarter turn
 *   and settings of 13 and seven.
 * Evidence: The calls after func_003190 share priority 100. Two use a step of 0.2. The
 *   exact camera axes are uncertain.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1B4C78
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern void func_040EE0(int a);
extern void func_003400(float a, float b);
extern void func_003C58(void);
extern void func_003C08(int a);
extern void func_003190(int o, float f, int a);
extern void func_003778(int id, int a, float x, float y);
extern void func_003718(int id, int a, float x, float y);
extern void func_003748(int id, int a, float x, float y);
extern void func_003868(float x, int id, float y, int a);
extern void func_0038B8(int id, int a, float x, float y);

void func_1B37D8(int o)
{
    func_040EE0(1);
    func_003400(0.0f, 0.0f);
    func_003C58();
    func_003C08(0);
    func_003190(o, 0.0f, 0);
    func_003778(100, 0, 1.5707963705062866f, 1.0f);
    func_003718(100, 0, 13.0f, 1.0f);
    func_003748(100, 0, 7.0f, (0.1666666716337204f * STEP));
    func_003868(0.0f, 100, 1.0f, 0);
    func_0038B8(100, 0, 0.0f, (0.1666666716337204f * STEP));
}
