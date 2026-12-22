/* RAC5 role
 * Symbol: func_1814A8
 * Name: ExpireAfterFiveSeconds
 * Kind: descriptive
 * Subsystem: Objects / Lifetime
 * Confidence: high
 * Behavior: Adds the frame time to the age of an object. When the age passes
 *   5 it shuts the object down with func_06FF78 and returns 1; otherwise
 *   returns 0.
 * Evidence: The age is the float at 0x70. func_06FF78 calls the release
 *   callback of the class and marks the object as ended. That the added global
 *   is the frame time in seconds follows from its use as a step here.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1814A8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1814A8 */
typedef struct {
    char pad0[0x70];
    float f70;
} Obj;

extern float D_001D192C;
extern void func_06FF78(Obj *, int);

int func_1814A8(Obj *a0)
{
    float f = a0->f70 + D_001D192C;

    a0->f70 = f;
    if (5.0f < f) {
        func_06FF78(a0, 1);
        return 1;
    }
    return 0;
}
