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
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0008F8
 */

struct Slot {
    int f0;
    int f4;
    int f8;
};
extern int func_027888(int a, int b);
extern void func_0278A8(int a, int b, int c);
extern struct Slot *func_0008D0(int id);
extern void func_PAL_L07_0B7030(int channel, float value);
extern void func_0B5C98(int a, int b, unsigned int c);
extern int func_0B55C0(int a);
extern int func_0B5CC8(int a);
extern int func_1354B0(int a);
extern void func_0B5A28(int a, int b, unsigned int c);
extern void func_0277E0(int a, int b, int c);

void func_0008F8(unsigned int id, int flag)
{
    unsigned char k = id - 1;
    int added = 0;
    struct Slot *p;

    if (!func_027888(0x82, k)) {
        func_0278A8(0x82, 1, k);
        added = 1;
    }
    if (flag) {
        p = func_0008D0(id);
        if (p->f8) {
            func_PAL_L07_0B7030(0, 0.9f);
            func_0B5C98(0, p->f8, 0xFFFFFFFF);
        } else if (added) {
            func_PAL_L07_0B7030(0, 0.9f);
            if (func_0B55C0(-0x87)) {
                func_0B5CC8(-0x88);
                func_0B5A28(-0x88, func_1354B0(p->f0), 0xFFFFFFFF);
            } else {
                func_0B5A28(-0x87, func_1354B0(p->f0), 0xFFFFFFFF);
                func_0277E0(0xB6, id & 0xFF, 0xFF);
            }
        }
    }
}
