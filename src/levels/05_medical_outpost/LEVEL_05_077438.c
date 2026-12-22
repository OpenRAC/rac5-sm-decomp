/* RAC5 role
 * Symbol: func_077438
 * Name: UpdateScreenFades
 * Kind: descriptive
 * Subsystem: Renderer / Screen fade
 * Confidence: high
 * Behavior: Walks the table of active fades and draws each one that has an
 *   object. Phase 0 blends from black or white to the colour of the entry,
 *   phase 1 holds that colour, phase 2 blends back to black or white and phase
 *   3 keeps the plain end colour. The progress grows by the rate of the phase
 *   times the frame step and the entry moves to the next phase when it reaches
 *   one. Returns nothing.
 * Evidence: The byte at 0x04 selects 0xFF000000 or 0xFFFFFFFF as the end
 *   colour and is passed on as a flag; the three rates are read through the
 *   pointer at 0x10; func_076F18 receives the object, the blended colour and
 *   the flag. D_0021D62C is taken to be the frame time. The kind of object is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x077438; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x077438 */
typedef struct {
    float fade_in;
    float hold;
    float fade_out;
} FadeRates;

typedef struct {
    void *object;
    unsigned char dark;
    char pad05[3];
    unsigned int color;
    float progress;
    FadeRates *rates;
    int phase;
} Fade;

extern unsigned int D_001E5498;
extern float D_0021D62C;
extern Fade D_00226370[];

extern void func_076F18(void *object, unsigned int color, int dark, int flags);

static inline unsigned int BlendColor(unsigned int from, unsigned int to, float t)
{
    float s = 1.0f - t;
    int r = (from & 0xFF) * s + (to & 0xFF) * t;
    int g = ((from >> 8) & 0xFF) * s + ((to >> 8) & 0xFF) * t;
    int b = ((from >> 16) & 0xFF) * s + ((to >> 16) & 0xFF) * t;
    int a = ((from >> 24) & 0xFF) * s + ((to >> 24) & 0xFF) * t;

    return (a << 24) | (b << 16) | (g << 8) | r;
}

void func_077438(void)
{
    float step = D_0021D62C;
    unsigned int i;

    for (i = 0; i < D_001E5498; i++) {
        unsigned int color;

        if (D_00226370[i].object == 0)
            continue;
        color = 0;
        switch (D_00226370[i].phase) {
        case 0:
            if (D_00226370[i].dark)
                color = BlendColor(0xFF000000, D_00226370[i].color, D_00226370[i].progress);
            else
                color = BlendColor(0xFFFFFFFF, D_00226370[i].color, D_00226370[i].progress);
            D_00226370[i].progress += D_00226370[i].rates->fade_in * step;
            if (D_00226370[i].progress >= 1.0f) {
                D_00226370[i].progress = 0.0f;
                D_00226370[i].phase = 1;
            }
            break;
        case 1:
            color = D_00226370[i].color;
            D_00226370[i].progress += D_00226370[i].rates->hold * step;
            if (D_00226370[i].progress >= 1.0f) {
                D_00226370[i].progress = 0.0f;
                D_00226370[i].phase = 2;
            }
            break;
        case 2:
            if (D_00226370[i].dark)
                color = BlendColor(D_00226370[i].color, 0xFF000000, D_00226370[i].progress);
            else
                color = BlendColor(D_00226370[i].color, 0xFFFFFFFF, D_00226370[i].progress);
            D_00226370[i].progress += D_00226370[i].rates->fade_out * step;
            if (D_00226370[i].progress >= 1.0f) {
                D_00226370[i].progress = 0.0f;
                D_00226370[i].phase = 3;
            }
            break;
        case 3:
            color = D_00226370[i].dark ? 0xFF000000 : 0xFFFFFFFF;
            break;
        }
        func_076F18(D_00226370[i].object, color, D_00226370[i].dark != 0, 0);
    }
}
