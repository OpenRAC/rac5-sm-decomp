/* RAC5 role
 * Symbol: func_09D158
 * Name: PositionLocalizedText
 * Kind: inferred
 * Subsystem: Text
 * Confidence: medium
 * Behavior: Places localized text relative to a rectangle when the lookup
 *   succeeds.
 * Evidence: The call to func_0E2118 uses text index 0x15FB and its result
 *   goes to func_083578 with two coordinates. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x09DDC8
 */

extern int func_0E3CB0(int a, void *r, unsigned int c);
extern void func_0874F0(int a, void *r, float f);
extern int func_081408(void *r);
extern int func_0E2118(int a);
extern void func_083578(short a, short b, int c);

void func_09D158(void)
{
    int buf[4];
    short a;
    short b;

    buf[2] = 0x1e0;
    buf[3] = 0x110;
    buf[0] = 0;
    buf[1] = 0;
    if (func_0E3CB0(0, buf, 0xffffffff) != 0) {
        func_0874F0(0x19f, buf, 0.0f);
        a = func_081408(buf);
        b = (short)(((unsigned short *)buf)[6] - 10);
        func_083578(a, b, func_0E2118(0x15fb));
    }
}
