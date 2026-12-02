/* USA LEVEL_01.REL:0x079D40, 1728-byte candidate.
 * Pinned GNU EE tools at -O2 -G0 link 1168 bytes at 20 reviewed placements.
 * First differing word +0x00. The color packing and two fade branches
 * need their original lowering. Retry with evidence for the intermediate
 * channel types and the fixed-width color conversions.
 */
typedef struct {
    float enter;
    float hold;
    float leave;
} FadeRates;

typedef struct {
    void *object;
    unsigned char dark;
    unsigned char padding[3];
    unsigned int color;
    float progress;
    const FadeRates *rates;
    int phase;
} FadeEntry;

extern unsigned int D_001F6118;
extern float D_0023192C;
extern FadeEntry D_0023A4B0[];
extern int func_079820(void *object, unsigned int color, int dark, int flags);

static __inline__ unsigned int blend(unsigned int color, float amount,
                                     float background, float remaining)
{
    unsigned int r = (unsigned int)(int)((float)(color & 0xFF) * amount + background);
    unsigned int g = (unsigned int)(int)((float)(color >> 8 & 0xFF) * amount + background);
    unsigned int b = (unsigned int)(int)((float)(color >> 16 & 0xFF) * amount + background);
    unsigned int a = (unsigned int)(int)((float)(color >> 24) * amount + remaining * 255.0f);

    return a << 24 | b << 16 | g << 8 | r;
}

void func_079D40(void)
{
    float step = D_0023192C;
    unsigned int i;

    for (i = 0; i < D_001F6118; i++) {
        FadeEntry *entry = &D_0023A4B0[i];

        if (entry->object) {
            unsigned int color = 0;

            switch (entry->phase) {
            case 0:
                {
                    float progress = entry->progress;
                    float remaining = 1.0f - progress;
                    float background = entry->dark ? 0.0f : 255.0f;

                    color = blend(entry->color, progress, remaining * background, remaining);
                    entry->progress += entry->rates->enter * step;
                    if (1.0f <= entry->progress) {
                        entry->progress = 0.0f;
                        entry->phase = 1;
                    }
                }
                break;
            case 1:
                color = entry->color;
                entry->progress += entry->rates->hold * step;
                if (1.0f <= entry->progress) {
                    entry->progress = 0.0f;
                    entry->phase = 2;
                }
                break;
            case 2:
                {
                    float progress = entry->progress;
                    float remaining = 1.0f - progress;
                    float background = entry->dark ? 0.0f : 255.0f;

                    color = blend(entry->color, remaining, progress * background, progress);
                    entry->progress += entry->rates->leave * step;
                    if (1.0f <= entry->progress) {
                        entry->progress = 0.0f;
                        entry->phase = 3;
                    }
                }
                break;
            case 3:
                color = entry->dark ? 0xFF000000U : 0xFFFFFFFFU;
                break;
            }
            func_079820(entry->object, color, entry->dark != 0, 0);
        }
    }
}
