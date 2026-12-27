/* RAC5 role
 * Symbol: func_0C3770
 * Name: PositionLocalizedText
 * Kind: inferred
 * Subsystem: Text
 * Confidence: medium
 * Behavior: Places localized text relative to a rectangle when the lookup
 *   succeeds.
 * Evidence: The call to func_1324B0 uses text index 0x15FB and its result
 *   goes to func_0AA790 with two coordinates. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C44B8
 */

extern int func_134158(int a, void *r, unsigned int c);
extern void func_0AE708(int a, void *r, float f);
extern int func_0A8680(void *r);
extern int func_1324B0(int a);
extern void func_0AA790(short a, short b, int c);

void func_0C3770(void)
{
    int buf[4];
    short a;
    short b;

    buf[2] = 0x1e0;
    buf[3] = 0x110;
    buf[0] = 0;
    buf[1] = 0;
    if (func_134158(0, buf, 0xffffffff) != 0) {
        func_0AE708(0x19f, buf, 0.0f);
        a = func_0A8680(buf);
        b = (short)(((unsigned short *)buf)[6] - 10);
        func_0AA790(a, b, func_1324B0(0x15fb));
    }
}
