/* USA LEVEL_01.REL 0x1E31E0, 360-byte candidate.
 * gnu-ee-trial-divpad / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 360 bytes, 62 differing words, first at +0x44.
 * The two divides have different padding widths. The following packed-
 * channel conversions also differ in load reuse and delay-slot
 * placement.
 * Reopening requires a measured mixed divide-padding route and a source
 * layout that reproduces the original word/halfword/byte channel reads.
 */

struct Record {
    float duration, damping, upper, lower;
    unsigned int color;
    char pad[4];
    float rate, span, gain;
    float channel0, channel1, channel2, channel3;
};

void func_1E31E0(char *record, unsigned int key)
{
    struct Record *r = (struct Record *)record;
    r->rate = 1.0f / r->duration;
    r->span = r->upper - r->lower;
    if (r->damping > 0.99f)
        r->gain = 100.0f;
    else
        r->gain = 1.0f / (1.0f - r->damping);
    r->channel0 = (float)(r->color & 0xffu);
    r->channel1 = (float)((r->color >> 8) & 0xffu);
    r->channel2 = (float)((r->color >> 16) & 0xffu);
    r->channel3 = (float)(r->color >> 24);
}
