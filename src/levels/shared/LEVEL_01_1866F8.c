/* RAC5 role
 * Symbol: func_1866F8
 * Name: BeginLaserTracerClosing
 * Kind: descriptive
 * Subsystem: Weapons / Laser Tracer
 * Confidence: medium
 * Behavior: Puts the scope into its closing state 3 and sets one value of
 *   its record to 2. The second argument is not read.
 * Evidence: LEVEL_01:0x182F90, the update of the scope, calls it after it
 *   has turned the zoom step around, and runs the closing in state 3. It
 *   passes the settings entry of the upgrade level. The meaning of the value 2
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1866F8, LEVEL_02.REL + 0x19C688,
 *   LEVEL_03.REL + 0x186E08 and 9 more placements of this source; 12 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x1866F8 */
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
    a0->inner->f = 2.0f;
}
