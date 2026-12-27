/* RAC5 role
 * Symbol: func_1A63E8
 * Name: ReleasePsychicGirder
 * Kind: descriptive
 * Subsystem: Moby classes / PsychicGirder
 * Confidence: high
 * Behavior: Releases the girder for flight in state one and sets its timer to 25 frames.
 * Evidence: UpdatePsychicGirder calls this setter. It changes only the state byte and the
 *   floating-point timer.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x1A78A0
 */
typedef struct {
    char pad_00[0x45];
    unsigned char b_45;
    char pad_46[0x2A];
    float f_70;
} Node;

void func_1A63E8(Node *a0)
{
    a0->f_70 = 25.0f;
    a0->b_45 = 1;
}
