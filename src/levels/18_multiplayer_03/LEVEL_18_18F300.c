/* RAC5 role
 * Symbol: func_18F300
 * Name: ExpireAfterFiveSeconds
 * Kind: descriptive
 * Subsystem: Objects / Lifetime
 * Confidence: high
 * Behavior: Adds the frame time to the age of an object. When the age passes
 *   5 it shuts the object down with func_06F008 and returns 1; otherwise
 *   returns 0.
 * Evidence: The age is the float at 0x70. func_06F008 calls the release
 *   callback of the class and marks the object as ended. That the added global
 *   is the frame time in seconds follows from its use as a step here.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x18F300; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x18F300 */
extern float D_1E09AC;

typedef struct {
    char pad[0x70];
    float f_70;
} Obj;

extern void func_06F008(Obj *self, int flag);

int func_18F300(Obj *self)
{
    float v = self->f_70 + D_1E09AC;

    self->f_70 = v;
    if (v > 5.0f) {
        func_06F008(self, 1);
        return 1;
    }
    return 0;
}
