/* RAC5 role
 * Symbol: func_0FD820
 * Name: BuildDampingMatrix
 * Kind: descriptive
 * Subsystem: Math / Springs
 * Confidence: high
 * Behavior: Builds a two by two damping matrix for a step of 1/25 second from the
 *   object's two coefficients.
 * Evidence: func_0E6400 evaluates two exponentials. This version takes the coefficients
 *   after two leading words and writes the matrix just after them.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0FEA50
 */
typedef struct {
    char pad[8];
    float f08;
    float f0C;
} Obj;

extern void func_0E6400(void *p, float a, float b, float c);

void func_0FD820(Obj *self)
{
    func_0E6400((char *)self + 0x10, self->f08, self->f0C, (1.0f / 25.0f));
}
