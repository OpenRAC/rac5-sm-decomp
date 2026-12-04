/* LEVEL_01.REL:0x1D5CF8, isolated USA measurement.
 * The pinned compiler and SN link emit 176 bytes for
 * the 160-byte body, with 35 differing words.
 * First byte difference: +0x1C.
 * Revisit when the two bound constants stay live across the initial phase update.
 */
typedef struct {
    unsigned char pad_00[0x34];
    float phase;
    unsigned char pad_38[4];
    float *linked_phase;
} State;

void func_1D5CF8(void *object)
{
    State *state = (State *)((unsigned char *)object + 0x14);
    float angle;
    const float increment = 0.1000000089406967163f;
    const float negative = -6.283185482025146484375f;
    const float positive = 6.283185482025146484375f;

    angle = state->phase + increment;
    *(float *)((unsigned char *)object + 0x48) = angle;
    angle = state->phase;
    if (angle < negative)
        state->phase = positive - (negative - angle);
    else if (positive < angle)
        state->phase = (angle - positive) + negative;
    if (state->linked_phase)
        *state->linked_phase += increment;
}
