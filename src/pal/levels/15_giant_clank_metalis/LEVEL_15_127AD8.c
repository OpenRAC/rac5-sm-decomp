/* RAC5 role
 * Symbol: func_127AD8
 * Name: UpdateCounterDisplays
 * Kind: inferred
 * Subsystem: HUD / Counters
 * Confidence: medium
 * Behavior: Updates three counter displays. A pending count is passed to the
 *   counter of the same index and half of it is added to the offset and the
 *   speed of the display, which are limited to 1 and 0. Offset and speed then
 *   decay as a critically damped spring, the display is drawn and the pending
 *   count is cleared.
 * Evidence: func_0F7200 accumulates the count for one of three types and
 *   func_1275B8 reads the offset of the same record to build a draw packet.
 *   The factor 0.8464817 equals exp(-1/6), which fits the spring constant 1/6.
 *   What the three counters show is not established.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x1291C8
 */

/* LEVEL_15.REL:0x1291C8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad_00[0x30];
    int pending;
    float offset;
    float speed;
} Display;

extern Display D_002F2D20[3];
extern void func_0F7200(int type, int count);
extern void func_1275B8(int index);

void func_127AD8(void)
{
    int i;
    Display *display;
    float kick;
    float step;

    for (i = 0; i < 3; i++) {
        display = &D_002F2D20[i];
        if (display->pending) {
            func_0F7200(i, display->pending);
            kick = (float)display->pending * 0.5f;
            display->speed += kick;
            if (display->speed > 0.0f)
                display->speed = 0.0f;
            display->offset += kick;
            if (display->offset > 1.0f)
                display->offset = 1.0f;
        }
        step = (display->speed + display->offset * (0.16666667f * STEP)) * 0.8464817f;
        display->offset = step + display->offset * 0.8464817f;
        display->speed = step - display->offset * (0.16666667f * STEP);
        func_1275B8(i);
        display->pending = 0;
    }
}
