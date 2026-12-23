/* RAC5 role
 * Symbol: func_146010
 * Name: RollEffectLook
 * Kind: descriptive
 * Subsystem: Effects
 * Confidence: medium
 * Behavior: Rolls the look of a new effect from its settings. For six
 *   points along the effect it computes a width that rises to a peak and
 *   falls off again, and two colors blended from two rows of four color
 *   pairs, with a random share between the two ends of each pair. Then it
 *   picks a random radius, also stored squared, two random values, a scale
 *   of at least one and an end scale.
 * Evidence: rand is scaled to a range between two settings each time, and
 *   the two bytes at 0x9C and 0x9D of the settings keep the same random
 *   share for the next color. The second row picks its next color from the
 *   blended first color, not from the index. The game also makes a choice
 *   in the rising part of the width whose results are not read; what it
 *   chose is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x146010; 2 USA placements
 */

/* USA LEVEL_22.REL:0x146010, 4488 bytes, 2 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 4488 bytes; 14 differing words by position, 9 after alignment; first difference
 * +0xB8. No matching credit.
 * Remaining difference: the first branch on the width: retail copies the peak to a second
 * register before the branch, as the global load pass does when one of the two arms can be
 * entered twice. LEVEL_23:0x1BA098 has the same bytes.
 * Reopen with a second test in that condition that leaves no instruction and is justified
 * by the callers.
 */
/* LEVEL_22:0x146010 -- rolls the look of a new effect from its settings: six widths and two rows of six colours along its length, then its radius, speeds and life time. */
typedef struct {
    unsigned int inner_from[4];
    unsigned int inner_to[4];
    unsigned int outer_from[4];
    unsigned int outer_to[4];
    float width_minimum;
    float width_maximum;
    float width_scale;
    float width_peak;
    float radius_minimum;
    float radius_maximum;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    char pad68[0x10];
    float scale_minimum;
    float scale_maximum;
    char pad80[8];
    float spread;
    char pad8C[0x10];
    unsigned char keep_inner;
    unsigned char keep_outer;
} Settings;

typedef struct {
    char pad00[0x60];
    float widths[6];
    unsigned int inner[6];
    unsigned int outer[6];
    char padA8[0x24];
    float radius_squared;
    float radius;
    char padD4[4];
    float field_D8;
    float field_DC;
    char padE0[8];
    float end_scale;
    float scale;
} Effect;

extern int rand(void);
extern float floorf(float x);

static __inline__ float RandomRange(float minimum, float maximum)
{
    float range = maximum - minimum;

    return minimum + range * (rand() * 4.656612873077393e-10f);
}

static __inline__ float RandomShare(void)
{
    return rand() * 4.6566123e-10f;
}

static __inline__ unsigned int BlendColor(unsigned int from, unsigned int to, float t)
{
    float rest = 1.0f - t;
    int red = (int)((from & 0xFF) * rest + (to & 0xFF) * t);
    int green = (int)(((from >> 8) & 0xFF) * rest + ((to >> 8) & 0xFF) * t);
    int blue = (int)(((from >> 16) & 0xFF) * rest + ((to >> 16) & 0xFF) * t);
    int alpha = (int)(((from >> 24) & 0xFF) * rest + ((to >> 24) & 0xFF) * t);

    return (alpha << 24) | (blue << 16) | (green << 8) | red;
}

static __inline__ float Ratio(float x, float low, float high)
{
    return (x - low) / (high - low);
}

static __inline__ float Falloff(float x, float high)
{
    return (high - x) / high;
}

void func_146010(Effect *effect, const Settings *settings)
{
    float width = RandomRange(settings->width_minimum, settings->width_maximum);
    float share = RandomShare();
    unsigned char i;

    for (i = 0; i < 6; i++) {
        float place;
        float position;
        unsigned char index;
        unsigned char next;
        unsigned int first;
        unsigned int second;

        place = i / 5.0f;
        if (place < settings->width_peak)
            effect->widths[i] = width * ((settings->width_scale - 1.0f) * Falloff(place, settings->width_peak) + 1.0f);
        else
            effect->widths[i] = width * ((settings->width_scale - 1.0f) * Ratio(place, settings->width_peak, 1.0f) + 1.0f);
        position = i * 3.0f / 5.0f;
        index = (int)floorf(position);
        next = (index + 1) % 4;
        first = BlendColor(settings->inner_from[index], settings->inner_to[index], share);
        second = BlendColor(settings->inner_from[next], settings->inner_to[next], share);
        effect->inner[i] = BlendColor(first, second, position - floorf(position));
        if (!settings->keep_inner)
            share = RandomShare();
        index = (int)floorf(position);
        next = (first + 1) % 4;
        first = BlendColor(settings->outer_from[index], settings->outer_to[index], share);
        second = BlendColor(settings->outer_from[next], settings->outer_to[next], share);
        effect->outer[i] = BlendColor(first, second, position - floorf(position));
        if (!settings->keep_outer)
            share = RandomShare();
    }
    effect->radius = RandomRange(settings->radius_minimum, settings->radius_maximum);
    effect->radius_squared = effect->radius * effect->radius;
    effect->field_D8 = RandomRange(settings->field_58, settings->field_5C);
    effect->field_DC = RandomRange(settings->field_60, settings->field_64);
    effect->scale = RandomRange(settings->scale_minimum, settings->scale_maximum);
    if (effect->scale < 1.0f)
        effect->scale = 1.0f;
    effect->end_scale = effect->scale + RandomRange(settings->spread / 1.5f, settings->spread);
}
