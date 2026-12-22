/* RAC5 role
 * Symbol: func_16B908
 * Name: ExpireByTimer
 * Kind: descriptive
 * Subsystem: Multiplayer / Objects
 * Confidence: high
 * Behavior: Lowers the remaining time of an object by the frame time and
 *   shuts it down with func_06F9A8 when no time remains.
 * Evidence: The time is the float at 0x70 of the object. func_06F9A8 shuts
 *   an active object down: it calls the release callback of its class and
 *   marks the object as ended. The object itself is not identified.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x16B908; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x16B908 */
typedef struct {
    char pad0[0x70];
    float f_70;
} Obj;

void func_06F9A8(Obj *a0, int a1);

void func_16B908(Obj *a0, float x)
{
    float left = a0->f_70 - x;

    a0->f_70 = left;
    if (left <= 0.0f)
        func_06F9A8(a0, 1);
}
