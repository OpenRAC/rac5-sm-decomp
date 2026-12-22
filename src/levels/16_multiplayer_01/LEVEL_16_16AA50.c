/* RAC5 role
 * Symbol: func_16AA50
 * Name: ExpireByTimer
 * Kind: descriptive
 * Subsystem: Multiplayer / Objects
 * Confidence: high
 * Behavior: Lowers the remaining time of an object by the frame time and
 *   shuts it down with func_06F940 when no time remains.
 * Evidence: The time is the float at 0x70 of the object. func_06F940 shuts
 *   an active object down: it calls the release callback of its class and
 *   marks the object as ended. The object itself is not identified.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x16AA50; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x16AA50 */
typedef struct {
    char pad_00[0x70];
    float f_70;
} Node;

extern void func_06F940(Node *, int);

void func_16AA50(Node *a0, float a1)
{
    float t = a0->f_70 - a1;

    a0->f_70 = t;
    if (t <= 0.0f)
        func_06F940(a0, 1);
}
