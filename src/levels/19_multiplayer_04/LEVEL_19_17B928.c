/* RAC5 role
 * Symbol: func_17B928
 * Name: ExpireAfterDelay
 * Kind: descriptive
 * Subsystem: Multiplayer / Objects
 * Confidence: high
 * Behavior: Shuts an object down with func_06F9A8 when the value at 0x70 is
 *   above 2.5.
 * Evidence: The value is an age that another function advances. func_06F9A8
 *   calls the release callback of the class and marks the object as ended.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x17B928; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x17B928 */
typedef struct {
    char pad_00[0x70];
    float f_70;
} Obj;

extern void func_06F9A8(Obj *o, int a);

void func_17B928(Obj *a0)
{
    if (a0->f_70 > 2.5f)
        func_06F9A8(a0, 1);
}
