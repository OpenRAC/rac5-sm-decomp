/* RAC5 role
 * Symbol: func_19F808
 * Name: StepColorFade
 * Kind: descriptive
 * Subsystem: Effects / Colour
 * Confidence: high
 * Behavior: Moves the fade amount of the object up by about 0.05 to at most
 *   1, or down by the same step to at least 0, depending on the second
 *   argument, and returns early when it is already at that end. It then
 *   replaces the three colour bytes of the packed word: the middle channel is
 *   blended towards 255 and the other two towards 0 by the fade amount; the
 *   top byte is kept.
 * Evidence: The three base channels are bytes 0x18 to 0x1A of the fade block
 *   at offset 0x54 of the object, and the result goes to the colour word at
 *   0x68. The owner class is not identified.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x19F808; one complete USA placement
 */

/* LEVEL_02.REL:0x19F808 */
typedef struct Fade {
    char pad_00[8];
    float amount;
    char pad_0C[0xC];
    unsigned char b;
    unsigned char g;
    unsigned char r;
} Fade;

typedef struct Obj {
    char pad_00[0x54];
    Fade *fade;
    char pad_58[0x10];
    unsigned int color;
} Obj;

static __inline__ float *MinRef(float *a, float *b)
{
    return *b < *a ? b : a;
}

static __inline__ float *MaxRef(float *a, float *b)
{
    return *a < *b ? b : a;
}

static __inline__ void AddTo(float *v, float step)
{
    *v = *v + step;
}

static __inline__ void SubFrom(float *v, float step)
{
    *v = *v - step;
}

static __inline__ int Lerp(int from, int to, float t)
{
    return (int)((float)(to - from) * t) + from;
}

void func_19F808(Obj *o, int up)
{
    Fade *fade;
    float hi;
    float lo;

    fade = o->fade;
    if (up != 0) {
        if (1.0f <= fade->amount)
            return;
        AddTo(&fade->amount, 0.049999747425317764f);
        hi = 1.0f;
        fade->amount = *MinRef(&fade->amount, &hi);
    } else {
        if (fade->amount <= 0.0f)
            return;
        SubFrom(&fade->amount, 0.049999747425317764f);
        lo = 0.0f;
        fade->amount = *MaxRef(&fade->amount, &lo);
    }
    o->color = (o->color & 0xFF00FFFF) | (Lerp(fade->r, 0, fade->amount) << 16);
    o->color = (o->color & 0xFFFF00FF) | (Lerp(fade->g, 255, fade->amount) << 8);
    o->color = (o->color & 0xFFFFFF00) | Lerp(fade->b, 0, fade->amount);
}
