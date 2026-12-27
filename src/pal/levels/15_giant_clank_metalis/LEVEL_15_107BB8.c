/* RAC5 role
 * Symbol: func_107BB8
 * Name: InitLauncherRanges
 * Kind: descriptive
 * Subsystem: Moby / Launcher state
 * Confidence: medium
 * Behavior: Clears the launcher flag, starts a 125 frame timer and prepares two ranges
 *   from separate preset entries.
 * Evidence: BeginLaunchState and UpdatePresetLauncher call this routine. Both calls to
 *   func_0FE850 use zero offset and the same scale from the preset.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x108DF8
 */
struct Q107BB8 {
    char pad0[0x5C];
    float f5C;
};

struct P107BB8 {
    char pad0[0x0D];
    unsigned char b0D;
    char pad0E[0x0A];
    float f18;
    char pad1C[0x414];
    struct Q107BB8 *f430;
};

extern void func_0FE850(char *a, char *b, float c, float d);

static __inline__ void Link(char *dst, char *src, float f)
{
    func_0FE850(dst, src, 0.0f, f);
}

void func_107BB8(struct P107BB8 *p)
{
    struct Q107BB8 *q;

    q = p->f430;
    p->f18 = 125.0f;
    p->b0D = 0;
    Link((char *)p + 0x398, (char *)q + 0xA8, q->f5C);
    Link((char *)p + 0x3C8, (char *)p->f430 + 0xB4, q->f5C);
}
