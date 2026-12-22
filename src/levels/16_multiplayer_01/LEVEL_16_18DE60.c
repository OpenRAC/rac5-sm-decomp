/* RAC5 role
 * Symbol: func_18DE60
 * Name: ExpireAfterFiveSeconds
 * Kind: descriptive
 * Subsystem: Objects / Lifetime
 * Confidence: high
 * Behavior: Adds the frame time to the age of an object. When the age passes
 *   5 it shuts the object down with func_06F940 and returns 1; otherwise
 *   returns 0.
 * Evidence: The age is the float at 0x70. func_06F940 calls the release
 *   callback of the class and marks the object as ended. That the added global
 *   is the frame time in seconds follows from its use as a step here.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x18DE60; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x18DE60 */
typedef struct {
    char pad[0x70];
    float f70;
} S;

extern float D_001E062C;

void func_06F940(S *s, int v);

int func_18DE60(S *s)
{
    float t = s->f70 + D_001E062C;

    s->f70 = t;
    if (t > 5.0f) {
        func_06F940(s, 1);
        return 1;
    }
    return 0;
}
