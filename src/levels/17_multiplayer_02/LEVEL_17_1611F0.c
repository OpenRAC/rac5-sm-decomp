/* RAC5 role
 * Symbol: func_1611F0
 * Name: ExpireByTimer
 * Kind: descriptive
 * Subsystem: Multiplayer / Objects
 * Confidence: high
 * Behavior: Lowers the remaining time of an object by the frame time and
 *   shuts it down with func_06FF78 when no time remains.
 * Evidence: The time is the float at 0x70 of the object. func_06FF78 shuts
 *   an active object down: it calls the release callback of its class and
 *   marks the object as ended. The object itself is not identified.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1611F0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1611F0 */
typedef struct {
    char pad[0x70];
    float f_70;
} Obj;

extern void func_06FF78(Obj *self, int flag);

void func_1611F0(Obj *self, float delta)
{
    float v = self->f_70 - delta;

    self->f_70 = v;
    if (v <= 0.0f)
        func_06FF78(self, 1);
}
