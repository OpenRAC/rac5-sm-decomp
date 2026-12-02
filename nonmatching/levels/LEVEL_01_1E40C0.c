/* USA LEVEL_01.REL 0x1E40C0, 208-byte candidate.
 * gnu-ee-trial-divpad / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 212 bytes, 33 differing words, first at +0x44.
 * The taken target at the gain branch and the gain store move with the
 * second divide. The surrounding instruction sequence, including the
 * unsigned alpha conversion, aligns.
 * Reopening requires evidence for a mixed divide-padding route and the
 * scheduling of the gain store across the RGB load.
 */

struct Record {
    float duration, damping, upper, lower;
    unsigned int color;
    float start, end;
    float rate, span, gain;
    unsigned int rgb;
    float alpha, slope;
};

void func_1E40C0(char *record, unsigned int key)
{
    struct Record *r = (struct Record *)record;
    r->rate = 1.0f / r->duration;
    r->span = r->upper - r->lower;
    if (r->damping > 0.99f)
        r->gain = 100.0f;
    else
        r->gain = 1.0f / (1.0f - r->damping);
    r->rgb = r->color & 0xffffffu;
    r->alpha = (float)((r->color >> 24) & 0xffu);
    r->slope = (r->end - r->start) * 4.656612873077393e-10f;
}
