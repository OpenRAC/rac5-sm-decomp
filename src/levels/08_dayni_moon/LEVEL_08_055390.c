/* RAC5 role
 * Symbol: func_055390
 * Name: ResetTargetAndStepSpring
 * Kind: inferred
 * Subsystem: Physics / Springs
 * Confidence: medium
 * Behavior: Sets the float at 0x240 to 0.05, copies the float at 0xD0 to
 *   0x26C and runs one update of the spring of the object with func_04D7A8.
 *   Returns nothing.
 * Evidence: func_04D7A8 chooses a gain and steps a position and a velocity
 *   toward a target in the same object. Which of the two stored floats is the
 *   target of the spring is inferred from the order of the stores; the object
 *   is not identified.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x055390; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x055390 */
typedef struct {
    char padD0[0xD0];
    float fD0;
    char padD4[0x16C];
    float f240;
    char pad244[0x28];
    float f26C;
} Rec;

extern void func_04D7A8(Rec *record);

void func_055390(Rec *a0)
{
    float f1 = a0->fD0;

    a0->f240 = 0.05000000447034836f;
    a0->f26C = f1;
    func_04D7A8(a0);
}
