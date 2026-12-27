/* RAC5 role
 * Symbol: func_17DE50
 * Name: AdvanceTracerTimer
 * Kind: descriptive
 * Subsystem: Weapons / Laser Tracer
 * Confidence: high
 * Behavior: Advances a running timer by 1.8 and adds 1.5 to the count only on crossing
 *   the limit. Stops the timer when it passes the limit by more than five.
 * Evidence: func_180580 calls this before damping the tracer. Testing both old and new
 *   values prevents a second increment.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x17F1C0
 */
typedef struct State {
    char pad_00[0x68];
    float count;
    char pad_6C[0xA4 - 0x6C];
    float limit;
    char pad_A8[0x114 - 0xA8];
    float timer;
} State;

void func_17DE50(State *s)
{
    float previous = s->timer;

    if (previous != 0.0f) {
        float next = previous + 1.8f;

        if (s->limit < next) {
            if (previous <= s->limit)
                s->count += 1.5f;
            if (s->limit < next - 5.0f) {
                s->timer = 0.0f;
            } else {
                s->timer = next;
            }
        } else {
            s->timer = next;
        }
    }
}
