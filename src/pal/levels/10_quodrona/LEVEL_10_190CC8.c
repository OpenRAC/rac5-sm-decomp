/* RAC5 role
 * Symbol: func_190CC8
 * Name: SetObjectTimer
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: high
 * Behavior: Converts the configured duration in seconds to a floating-point frame count
 *   at 25 frames per second.
 * Evidence: The object timer receives the linked duration times 25 directly, with no
 *   rounding or range check.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x192150
 */
typedef struct {
    char pad[0x10];
    float f10;
} Other;

typedef struct {
    char pad[0x54];
    Other *ptr;
    char pad2[0x70 - 0x58];
    float f70;
} Obj;

void func_190CC8(Obj *p)
{
    p->f70 = p->ptr->f10 * 25.0f;
}
