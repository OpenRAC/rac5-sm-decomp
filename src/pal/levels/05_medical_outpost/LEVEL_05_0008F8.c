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
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0008F8
 */

struct Slot {
    int f0;
    int f4;
    int f8;
};
extern int func_026268(int a, int b);
extern void func_026288(int a, int b, int c);
extern struct Slot *func_0008D0(int id);
extern void func_PAL_L05_0B3580(int channel, float value);
extern void func_0B21F8(int a, int b, unsigned int c);
extern int func_0B1B20(int a);
extern int func_0B2228(int a);
extern int func_12DE28(int a);
extern void func_0B1F88(int a, int b, unsigned int c);
extern void func_0261C0(int a, int b, int c);

void func_0008F8(unsigned int id, int flag)
{
    unsigned char k = id - 1;
    int added = 0;
    struct Slot *p;

    if (!func_026268(0x82, k)) {
        func_026288(0x82, 1, k);
        added = 1;
    }
    if (flag) {
        p = func_0008D0(id);
        if (p->f8) {
            func_PAL_L05_0B3580(0, 0.9f);
            func_0B21F8(0, p->f8, 0xFFFFFFFF);
        } else if (added) {
            func_PAL_L05_0B3580(0, 0.9f);
            if (func_0B1B20(-0x87)) {
                func_0B2228(-0x88);
                func_0B1F88(-0x88, func_12DE28(p->f0), 0xFFFFFFFF);
            } else {
                func_0B1F88(-0x87, func_12DE28(p->f0), 0xFFFFFFFF);
                func_0261C0(0xB6, id & 0xFF, 0xFF);
            }
        }
    }
}
