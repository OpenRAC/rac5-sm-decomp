/* RAC5 role
 * Symbol: func_1BF718
 * Name: DrawFadeSparks
 * Kind: descriptive
 * Subsystem: Rendering / Object effects
 * Confidence: medium
 * Behavior: Draws the fade effect of an object made of a body and six parts.
 *   The fade value D_0038FC80 blends the tint color from 0xCC000000 to white
 *   and the tint is applied to all seven pieces. A random color, which fades
 *   to black in the second half, is then drawn as a small sprite at each of 59
 *   joints of the body, in every enabled view.
 * Evidence: func_076F18 is the tint function, func_07A738 gives the position
 *   of a joint and func_097E20 draws a textured rectangle of half size 0.3 in
 *   the context returned by func_096988. The joint numbers come from
 *   D_00216368. The object that uses the effect is not identified.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1BF718; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1BF718 */
typedef struct Object {
    char pad_000[0x59C];
    void *body_59C;
    char pad_5A0[0x5B8 - 0x5A0];
    void *parts_5B8[6];
} Object;

extern float D_0038FC80;
extern int D_00216368[59];
extern int D_001F7F94;
extern unsigned int D_001E57F4;

extern int rand(void);
extern void func_076F18(void *object, unsigned int color, int a2, int a3);
extern void func_07A738(void *object, float *position, int joint);
extern int func_096988(unsigned int slot, int alternate);
extern void func_097E20(int context, float *point, int texture, float half_width, float half_height, unsigned int color, int depth_bias);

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
        if (D_001E57F4 & (1 << i))
            func_097E20(func_096988(i, 0), position, texture, width, height, color, 0);
    }
}

void func_1BF718(Object *object)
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

    doubled = D_0038FC80 + D_0038FC80;
    limit = 1.0f;
    brightness = *Min(&doubled, &limit);
    if (D_0038FC80 > 0.5f)
        fade = (D_0038FC80 - 0.5f) * 2.0f;
    else
        fade = 0.0f;
    color = BlendColor(0xCC000000, 0xFFFFFFFF, brightness);
    func_076F18(object->body_59C, color, 0, 0);
    for (i = 0; i < 6; i++)
        func_076F18(object->parts_5B8[i], color, 0, 0);
    for (j = 0; j < 59; j++) {
        func_07A738(object->body_59C, position, D_00216368[j]);
        flicker = BlendColor(RandomInt(0xFF000000, 0xFFFFFFFF), 0, fade);
        DrawSprite(position, D_001F7F94, 0.3f, 0.3f, flicker);
    }
}
