/* RAC5 role
 * Symbol: func_1A0F88
 * Name: DrawFadeSparks
 * Kind: descriptive
 * Subsystem: Rendering / Object effects
 * Confidence: medium
 * Behavior: Draws the fade effect of an object made of a body and six parts.
 *   The fade value D_00362650 blends the tint color from 0xCC000000 to white
 *   and the tint is applied to all seven pieces. A random color, which fades
 *   to black in the second half, is then drawn as a small sprite at each of 59
 *   joints of the body, in every enabled view.
 * Evidence: func_073F88 is the tint function, func_077778 gives the position
 *   of a joint and func_093718 draws a textured rectangle of half size 0.3 in
 *   the context returned by func_092280. The joint numbers come from
 *   D_001F6618. The object that uses the effect is not identified.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x1A0F88; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x1A0F88 */
typedef struct Object {
    char pad_000[0x59C];
    void *body_59C;
    char pad_5A0[0x5B8 - 0x5A0];
    void *parts_5B8[6];
} Object;

extern float D_00362650;
extern int D_001F6618[59];
extern int D_001D9E8C;
extern unsigned int D_001C70F4;

extern int rand(void);
extern void func_073F88(void *object, unsigned int color, int a2, int a3);
extern void func_077778(void *object, float *position, int joint);
extern int func_092280(unsigned int slot, int alternate);
extern void func_093718(int context, float *point, int texture, float half_width, float half_height, unsigned int color, int depth_bias);

static inline const float *Min(const float *a, const float *b)
{
    if (*a < *b)
        return a;
    return b;
}

static inline int RandomInt(int low, int high)
{
    return rand() % (high - low + 1) + low;
}

static inline unsigned int BlendColor(unsigned int a, unsigned int b, float t)
{
    float s = 1.0f - t;
    int c0 = (int)((float)(a & 0xFF) * s + (float)(b & 0xFF) * t);
    int c1 = (int)((float)((a >> 8) & 0xFF) * s + (float)((b >> 8) & 0xFF) * t);
    int c2 = (int)((float)((a >> 16) & 0xFF) * s + (float)((b >> 16) & 0xFF) * t);
    int c3 = (int)((float)((a >> 24) & 0xFF) * s + (float)((b >> 24) & 0xFF) * t);

    return (c3 << 24) | (c2 << 16) | (c1 << 8) | c0;
}

static inline void DrawSprite(float *position, int texture, float width, float height, unsigned int color)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        if (D_001C70F4 & (1 << i))
            func_093718(func_092280(i, 0), position, texture, width, height, color, 0);
    }
}

void func_1A0F88(Object *object)
{
    float position[4];
    float doubled;
    float limit;
    float brightness;
    float fade;
    unsigned int color;
    unsigned int flicker;
    unsigned int i;
    unsigned int j;

    doubled = D_00362650 + D_00362650;
    limit = 1.0f;
    brightness = *Min(&doubled, &limit);
    if (D_00362650 > 0.5f)
        fade = (D_00362650 - 0.5f) * 2.0f;
    else
        fade = 0.0f;
    color = BlendColor(0xCC000000, 0xFFFFFFFF, brightness);
    func_073F88(object->body_59C, color, 0, 0);
    for (i = 0; i < 6; i++)
        func_073F88(object->parts_5B8[i], color, 0, 0);
    for (j = 0; j < 59; j++) {
        func_077778(object->body_59C, position, D_001F6618[j]);
        flicker = BlendColor(RandomInt(0xFF000000, 0xFFFFFFFF), 0, fade);
        DrawSprite(position, D_001D9E8C, 0.3f, 0.3f, flicker);
    }
}
