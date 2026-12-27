/* RAC5 role
 * Symbol: func_1866F8
 * Name: BeginLaserTracerClosing
 * Kind: descriptive
 * Subsystem: Weapons / Laser Tracer
 * Confidence: medium
 * Behavior: Puts the scope into its closing state 3 and sets one value of
 *   its record to about 1.67. The second argument is not read.
 * Evidence: LEVEL_01:0x182F90, the update of the scope, calls it after it
 *   has turned the zoom step around, and runs the closing in state 3. It
 *   passes the settings entry of the upgrade level. The meaning of the value
 *   is not established.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x187B40
 */

/* LEVEL_01.REL:0x187B40 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Inner {
    char pad000[0x290];
    float f;
};

struct Outer {
    char pad000[0x46];
    unsigned char flag;
    char pad047[0x58 - 0x47];
    struct Inner *inner;
};

void func_1866F8(struct Outer *a0, void *tuning)
{
    a0->flag = 3;
    a0->inner->f = (2.0f / STEP);
}
