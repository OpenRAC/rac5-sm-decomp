/* RAC5 role
 * Symbol: func_0AFAA8
 * Name: DrawHudCountdown
 * Kind: descriptive
 * Subsystem: HUD / Timer
 * Confidence: high
 * Behavior: Draws the HUD countdown when the alpha value D_001CD388 is not
 *   zero. It picks the first of three bands of D_001E2DC0 whose limit is not
 *   below the remaining time, prints a label in white, chooses one of the two
 *   colors of the band according to the parity of (time - 1) divided by the
 *   band period, and prints minutes, seconds and hundredths with separators,
 *   the hundredths in a font 0.65 times as large.
 * Evidence: The time D_001CD384 is divided by 60 for the minutes and the
 *   fraction multiplied by 100; func_0A30F0 is the pixel length of a string.
 *   The label is either the buffer D_001CD398 or the text returned by
 *   func_127FB0; when each is used is only known from the flag D_001CD418.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0AFAA8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0AFAA8 */
typedef struct TimerBand {
    float limit;
    float period;
    unsigned int odd_color;
    unsigned int even_color;
} TimerBand;

extern int D_001CD388;
extern float D_001CD384;
extern int D_001CD38C;
extern int D_001CD390;
extern int D_001CD380;
extern unsigned char D_001CD418;
extern char D_001CD398[];
extern int D_001C0098;
extern TimerBand D_001E2DC0[3];
extern char D_001E2DA0[];
extern char D_001E2DA8[];
extern char D_001E2DB0[];
extern char D_001E2DB8[];
extern char D_002F44E8[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0A26F8(int font, float *offset);
extern char *func_127FB0(int id);
extern void func_0A2518(int color);
extern void func_0A3138(short x, short y, const char *text);
extern void func_0A3CD8(short x, short y, const char *text, float advance, float width, float height);
extern void func_0A33D0(short x, short y, const char *text, float width, float height);
extern int func_0A30F0(const char *text);

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_0AFAA8(void)
{
    int band;
    int phase;
    const char *label;
    float x;
    float seconds;
    int minutes;
    int whole;
    int hundredths;

    if (D_001CD388 == 0)
        return;
    func_0A26F8(D_001C0098, 0);
    for (band = 0; band < 3; band++) {
        if (D_001CD384 <= D_001E2DC0[band].limit)
            break;
    }
    if (band >= 3)
        return;
    phase = (int)((D_001CD384 - 1.0f) / D_001E2DC0[band].period);
    if (D_001CD418)
        label = D_001CD398;
    else
        label = func_127FB0(D_001CD380);
    func_0A2518(WithAlpha(0xFFFFFF, D_001CD388));
    func_0A3138(D_001CD38C, D_001CD390, label);
    if (phase & 1)
        func_0A2518(WithAlpha(D_001E2DC0[band].odd_color, D_001CD388));
    else
        func_0A2518(WithAlpha(D_001E2DC0[band].even_color, D_001CD388));
    x = D_001CD38C;
    minutes = (int)(D_001CD384 / 60.0f);
    seconds = D_001CD384 - minutes * 60;
    whole = (int)seconds;
    hundredths = (int)((seconds - whole) * 100.0f);
    sprintf(D_002F44E8, D_001E2DA0, minutes);
    func_0A3CD8((int)x, D_001CD390 + 19, D_002F44E8, 18.0f, 1.5f, 1.5f);
    x += strlen(D_002F44E8) * 18.0f + -2.0f;
    func_0A33D0((int)x, D_001CD390 + 19, D_001E2DA8, 1.5f, 1.5f);
    x += func_0A30F0(D_001E2DA8);
    sprintf(D_002F44E8, D_001E2DB0, whole);
    func_0A3CD8((int)x, D_001CD390 + 19, D_002F44E8, 18.0f, 1.5f, 1.5f);
    x += strlen(D_002F44E8) * 18.0f;
    func_0A33D0((int)x, D_001CD390 + 15, D_001E2DB8, 0.9749999642372131f, 0.9749999642372131f);
    x += 4.0f;
    sprintf(D_002F44E8, D_001E2DB0, hundredths);
    func_0A3CD8((int)x, D_001CD390 + 15, D_002F44E8, 11.699999809265137f, 0.9749999642372131f, 0.9749999642372131f);
}
