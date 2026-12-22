/* RAC5 role
 * Symbol: func_1E31E0
 * Name: PrepareEffectParameters
 * Kind: descriptive
 * Subsystem: Effects / Parameters
 * Confidence: medium
 * Behavior: Completes a parameter record from its first five words. It
 *   stores the reciprocal of the first float, the difference of the third and
 *   the fourth, the reciprocal of 1 minus the second float (100 when that
 *   float is above 0.99), and the four bytes of the color word as floats from
 *   0 to 255. The second argument is not read.
 * Evidence: All reads are at offsets 0 to 0x10 and all writes at 0x18 to
 *   0x30 of the same record. The caller LEVEL_01_154960 passes the fixed
 *   record LEVEL_01:0x2073C8 and a packed key word, and then registers the
 *   same key with LEVEL_01:0x1E3348. The meaning of the three floats and of
 *   the effect is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1E31E0, LEVEL_02.REL + 0x1F7E78,
 *   LEVEL_03.REL + 0x1FA170 and 8 more placements of this source; 11 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x1E31E0 */
typedef struct {
    float duration;
    float hold;
    float end;
    float start;
    unsigned int color;
    int pad14;
    float inverse;
    float range;
    float falloff;
    float red;
    float green;
    float blue;
    float alpha;
} Record;

void func_1E31E0(Record *r, unsigned int key)
{
    r->inverse = 1.0f / r->duration;
    r->range = r->end - r->start;
    r->falloff = r->hold > 0.99f ? 100.0f : 1.0f / (1.0f - r->hold);
    r->red = (float)(r->color & 0xFF);
    r->green = (float)((r->color >> 8) & 0xFF);
    r->blue = (float)((r->color >> 16) & 0xFF);
    r->alpha = (float)((r->color >> 24) & 0xFF);
}
