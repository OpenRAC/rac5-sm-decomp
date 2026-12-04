/* USA LEVEL_01.REL:1D0A88. Retained C reconstruction.
 * gnu-ee-trial-divpad, gnu-ee-trial, -quiet -O2 -G0.
 * 876 of 912 bytes, 216 differing words. First byte at +0xE.
 * Reopen when the original grouped child draw state and loop induction values
 * are recovered alongside the adjacent divpad control.
 */

typedef struct { float x, y, z; } Vec3;
typedef struct Model Model;
typedef struct {
    char pad_00[0x59c];
    Model *primary;
    char pad_5a0[0x18];
    Model *parts[6];
} Scene;

extern float D_00398900;
extern int D_0022A6F0[];
extern int D_00209024;
extern unsigned int D_001F6474;
extern void func_079820(Model *model, unsigned int color, int part, int flags);
extern void func_07D098(Model *model, Vec3 *pos, int joint);
extern int func_099328(unsigned int index, int flags);
extern void func_09A7C0(int context, Vec3 *pos, int effect,
                       float x_scale, float y_scale, unsigned int color, int flags);
extern int rand(void);

static __inline__ unsigned int tint_channel(unsigned int channel, float scale, float fade)
{
    return (unsigned int)(int)((float)channel * scale + fade * 0.0f);
}

void func_1D0A88(Scene *scene)
{
    float phase = D_00398900;
    float full = 1.0f;
    float doubled = phase + phase;
    float tint_mix = *(doubled < full ? &doubled : &full);
    float effect_fade = 0.0f;
    float rest = 1.0f - tint_mix;
    float added = 255.0f * tint_mix;
    unsigned int gray = (unsigned int)(int)(rest * 0.0f + added);
    unsigned int alpha = (unsigned int)(int)(rest * 204.0f + added);
    unsigned int color = (alpha << 24) | (gray << 16) | (gray << 8) | gray;
    unsigned int i;

    if (0.5f < phase) {
        float excess = phase - 0.5f;
        effect_fade = excess + excess;
    }

    func_079820(scene->primary, color, 0, 0);
    for (i = 0; i < 6; ++i)
        func_079820(scene->parts[i], color, 0, 0);

    for (i = 0; i < 59; ++i) {
        Vec3 position;
        unsigned int random_color, effect_color;
        float scale = 1.0f - effect_fade;
        int effect;

        func_07D098(scene->primary, &position, D_0022A6F0[i]);
        random_color = (unsigned int)(rand() % 0x1000000 - 0x1000000);
        effect = D_00209024;
        effect_color = tint_channel(random_color & 255u, scale, effect_fade);
        effect_color |= tint_channel((random_color >> 8) & 255u, scale, effect_fade) << 8;
        effect_color |= tint_channel((random_color >> 16) & 255u, scale, effect_fade) << 16;
        effect_color |= tint_channel(random_color >> 24, scale, effect_fade) << 24;

        if (D_001F6474 & 1u)
            func_09A7C0(func_099328(0, 0), &position, effect, 0.3f, 0.3f, effect_color, 0);
    }
}
