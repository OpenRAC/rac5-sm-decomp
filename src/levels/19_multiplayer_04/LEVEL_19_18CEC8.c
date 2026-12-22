/* RAC5 role
 * Symbol: f
 * Name: ExpireAfterFiveSeconds
 * Kind: descriptive
 * Subsystem: Objects / Lifetime
 * Confidence: high
 * Behavior: Adds the frame time to the age of an object. When the age passes
 *   5 it shuts the object down with func_06F9A8 and returns 1; otherwise
 *   returns 0.
 * Evidence: The age is the float at 0x70. func_06F9A8 calls the release
 *   callback of the class and marks the object as ended. That the added global
 *   is the frame time in seconds follows from its use as a step here.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x18CEC8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x18CEC8 */
typedef struct {
    char pad[0x70];
    float v;
} Obj;

extern float D_001E07AC;
extern void func_06F9A8(Obj *a, int unused);

int f(Obj *a0)
{
    float t = a0->v + D_001E07AC;

    a0->v = t;
    if (t > 5.0f) {
        func_06F9A8(a0, 1);
        return 1;
    }
    return 0;
}
