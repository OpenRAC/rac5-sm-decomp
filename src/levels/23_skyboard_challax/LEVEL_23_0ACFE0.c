/* RAC5 role
 * Symbol: func_0ACFE0
 * Name: DrawHudCountdown
 * Kind: descriptive
 * Subsystem: HUD / Timer
 * Confidence: high
 * Behavior: Draws the HUD countdown when the alpha value D_001CFB08 is not
 *   zero. It picks the first of three bands of D_001E51C0 whose limit is not
 *   below the remaining time, prints a label in white, chooses one of the two
 *   colors of the band according to the parity of (time - 1) divided by the
 *   band period, and prints minutes, seconds and hundredths with separators,
 *   the hundredths in a font 0.65 times as large.
 * Evidence: The time D_001CFB04 is divided by 60 for the minutes and the
 *   fraction multiplied by 100; func_0A05E8 is the pixel length of a string.
 *   The label is either the buffer D_001CFB18 or the text returned by
 *   func_123C28; when each is used is only known from the flag D_001CFB98.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0ACFE0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0ACFE0 */
typedef struct TimerBand {
    float limit;
    float period;
    unsigned int odd_color;
    unsigned int even_color;
} TimerBand;

extern int D_001CFB08;
extern float D_001CFB04;
extern int D_001CFB0C;
extern int D_001CFB10;
extern int D_001CFB00;
extern unsigned char D_001CFB98;
extern char D_001CFB18[];
extern int D_001C2818;
extern TimerBand D_001E51C0[3];
extern char D_001E51A0[];
extern char D_001E51A8[];
extern char D_001E51B0[];
extern char D_001E51B8[];
extern char D_002F9A68[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_09FBF0(int font, float *offset);
extern char *func_123C28(int id);
extern void func_09FA10(int color);
extern void func_0A0630(short x, short y, const char *text);
extern void func_0A11D0(short x, short y, const char *text, float advance, float width, float height);
extern void func_0A08C8(short x, short y, const char *text, float width, float height);
extern int func_0A05E8(const char *text);

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_0ACFE0(void)
{
    int band;
    int phase;
    const char *label;
    float x;
    float seconds;
    int minutes;
    int whole;
    int hundredths;

    if (D_001CFB08 == 0)
        return;
    func_09FBF0(D_001C2818, 0);
    for (band = 0; band < 3; band++) {
        if (D_001CFB04 <= D_001E51C0[band].limit)
            break;
    }
    if (band >= 3)
        return;
    phase = (int)((D_001CFB04 - 1.0f) / D_001E51C0[band].period);
    if (D_001CFB98)
        label = D_001CFB18;
    else
        label = func_123C28(D_001CFB00);
    func_09FA10(WithAlpha(0xFFFFFF, D_001CFB08));
    func_0A0630(D_001CFB0C, D_001CFB10, label);
    if (phase & 1)
        func_09FA10(WithAlpha(D_001E51C0[band].odd_color, D_001CFB08));
    else
        func_09FA10(WithAlpha(D_001E51C0[band].even_color, D_001CFB08));
    x = D_001CFB0C;
    minutes = (int)(D_001CFB04 / 60.0f);
    seconds = D_001CFB04 - minutes * 60;
    whole = (int)seconds;
    hundredths = (int)((seconds - whole) * 100.0f);
    sprintf(D_002F9A68, D_001E51A0, minutes);
    func_0A11D0((int)x, D_001CFB10 + 19, D_002F9A68, 18.0f, 1.5f, 1.5f);
    x += strlen(D_002F9A68) * 18.0f + -2.0f;
    func_0A08C8((int)x, D_001CFB10 + 19, D_001E51A8, 1.5f, 1.5f);
    x += func_0A05E8(D_001E51A8);
    sprintf(D_002F9A68, D_001E51B0, whole);
    func_0A11D0((int)x, D_001CFB10 + 19, D_002F9A68, 18.0f, 1.5f, 1.5f);
    x += strlen(D_002F9A68) * 18.0f;
    func_0A08C8((int)x, D_001CFB10 + 15, D_001E51B8, 0.9749999642372131f, 0.9749999642372131f);
    x += 4.0f;
    sprintf(D_002F9A68, D_001E51B0, hundredths);
    func_0A11D0((int)x, D_001CFB10 + 15, D_002F9A68, 11.699999809265137f, 0.9749999642372131f, 0.9749999642372131f);
}
