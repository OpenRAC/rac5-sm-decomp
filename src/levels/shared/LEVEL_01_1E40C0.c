/* RAC5 role
 * Symbol: func_1E40C0
 * Name: PrepareEffectRates
 * Kind: descriptive
 * Subsystem: Effects / Setup
 * Confidence: medium
 * Behavior: Fills the cached half of a record from its source half: the
 *   inverse of the duration, the difference of two sizes, a gain of 1 / (1 -
 *   damping) limited to 100 when the damping is above 0.99, the low 24 bits
 *   and the top byte (as a float) of a packed colour word, and the difference
 *   of two values scaled by 2^-31. Returns nothing.
 * Evidence: All reads and writes stay in one 0x34 byte record. The caller
 *   passes one fixed record and a resource key in the second argument, which
 *   this body does not read. The field names are inferred from the arithmetic;
 *   the original names are unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1E40C0, LEVEL_02.REL + 0x1F8D58,
 *   LEVEL_03.REL + 0x1FB050 and 11 more placements of this source; 14 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x1E40C0 */
typedef struct {
    float duration;
    float damping;
    float upper;
    float lower;
    unsigned int color;
    float start;
    float end;
    float rate;
    float difference;
    float gain;
    unsigned int rgb;
    float alpha;
    float slope;
} Record;

void func_1E40C0(Record *record, unsigned int key)
{
    float gain;
    unsigned int color;
    unsigned int alpha;

    record->rate = 1.0f / record->duration;
    record->difference = record->upper - record->lower;
    if (record->damping > 0.9900000095367432f) {
        gain = 100.0f;
    } else {
        gain = 1.0f / (1.0f - record->damping);
    }
    record->gain = gain;
    color = record->color;
    record->rgb = color & 0xFFFFFF;
    alpha = (color >> 24) & 0xFF;
    record->alpha = (float)alpha;
    record->slope = (record->end - record->start) * 4.656612873077393e-10f;
}
