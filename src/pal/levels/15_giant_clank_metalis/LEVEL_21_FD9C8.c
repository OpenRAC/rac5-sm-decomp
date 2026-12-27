/* RAC5 role
 * Symbol: func_0FD9C8
 * Name: BuildDampingMatrix
 * Kind: descriptive
 * Subsystem: Math / Springs
 * Confidence: high
 * Behavior: Builds the damping matrix for one step of 1/25 second using the first two
 *   floats of the record.
 * Evidence: func_0E6400 computes four matrix entries from two exponentials. Unlike
 *   func_0FD820 this layout starts directly with the coefficients.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0FEBF8
 */
typedef struct {
    float a;
    float b;
    char sub[8];
} S;

extern void func_0E6400(char *sub, float x, float y, float z);

void func_0FD9C8(S *p)
{
    func_0E6400(p->sub, p->a, p->b, (1.0f / 25.0f));
}
