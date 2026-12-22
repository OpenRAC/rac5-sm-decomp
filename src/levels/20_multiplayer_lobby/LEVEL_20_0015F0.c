/* RAC5 role
 * Symbol: func_0015F0
 * Name: StepParameterByMode
 * Kind: descriptive
 * Subsystem: Camera / Parameters
 * Confidence: high
 * Behavior: Steps one camera parameter by the given scale. Mode 0 moves the
 *   value toward its target with func_0014F8, mode 1 adds the rate times the
 *   scale, and other modes leave it unchanged.
 * Evidence: The record holds the value at 0, the rate at 4, the target at 8
 *   and the mode at 0x10. The parameter update of the active camera calls this
 *   function for its angles.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0015F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0015F0 */
typedef struct {
    float v_0;
    float v_4;
    unsigned char pad0[8];
    int mode_10;
} Rec;

extern void func_0014F8(Rec *a0, float scale, float rate);

void func_0015F0(Rec *a0, float scale)
{
    switch (a0->mode_10) {
    case 0:
        func_0014F8(a0, scale, a0->v_4);
        break;
    case 1:
        a0->v_0 = a0->v_0 + scale * a0->v_4;
        break;
    }
}
