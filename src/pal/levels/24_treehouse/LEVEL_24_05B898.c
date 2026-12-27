/* RAC5 role
 * Symbol: func_05B898
 * Name: AddFlightFuel
 * Kind: descriptive
 * Subsystem: Player / Flight mode
 * Confidence: high
 * Behavior: Add fuel and clamp the result to the range 0 through 500. A negative argument
 *   adds 150 instead.
 * Evidence: UpdateFlightControls identifies the fuel field in D_00204E78. The first
 *   absolute value doubles a positive sum, so the limit of 1000 becomes 500 after
 *   scaling.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x05B9B8
 */
struct S2248 {
    char pad0[0x130];
    float f130;
};

extern struct S2248 D_00204E78;

void func_05B898(float x)
{
    float g;
    float h;
    float t;
    float w;

    if (x < 0.0f) {
        x = 150.0f;
    }
    g = D_00204E78.f130 + x;
    h = g + __builtin_fabsf(g);
    t = 1000.0f - h;
    w = (h + 1000.0f) - __builtin_fabsf(t);
    D_00204E78.f130 = w * 0.25f;
}
