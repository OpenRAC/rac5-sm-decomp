/* RAC5 role
 * Symbol: func_0008F8
 * Name: RegisterAndPlayCue
 * Kind: descriptive
 * Subsystem: Audio
 * Confidence: medium
 * Behavior: Registers a slot if needed and optionally updates or plays its
 *   cue.
 * Evidence: The two playback paths call the same helper with 0.9 before
 *   dispatch. The parameter meaning is uncertain.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0008F8
 */

struct Slot {
    int f0;
    int f4;
    int f8;
};
extern int func_025280(int a, int b);
extern void func_0252A0(int a, int b, int c);
extern struct Slot *func_0008D0(int id);
extern void func_PAL_L23_0ABD40(int channel, float value);
extern void func_0AAA18(int a, int b, unsigned int c);
extern int func_0AA340(int a);
extern int func_0AAA48(int a);
extern int func_123C28(int a);
extern void func_0AA7A8(int a, int b, unsigned int c);
extern void func_0251D8(int a, int b, int c);

void func_0008F8(unsigned int id, int flag)
{
    unsigned char k = id - 1;
    int added = 0;
    struct Slot *p;

    if (!func_025280(0x82, k)) {
        func_0252A0(0x82, 1, k);
        added = 1;
    }
    if (flag) {
        p = func_0008D0(id);
        if (p->f8) {
            func_PAL_L23_0ABD40(0, 0.9f);
            func_0AAA18(0, p->f8, 0xFFFFFFFF);
        } else if (added) {
            func_PAL_L23_0ABD40(0, 0.9f);
            if (func_0AA340(-0x87)) {
                func_0AAA48(-0x88);
                func_0AA7A8(-0x88, func_123C28(p->f0), 0xFFFFFFFF);
            } else {
                func_0AA7A8(-0x87, func_123C28(p->f0), 0xFFFFFFFF);
                func_0251D8(0xB6, id & 0xFF, 0xFF);
            }
        }
    }
}
