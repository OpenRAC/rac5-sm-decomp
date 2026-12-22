/* RAC5 role
 * Symbol: func_0B34C8
 * Name: DrawHudCountdown
 * Kind: descriptive
 * Subsystem: HUD / Timer
 * Confidence: high
 * Behavior: Draws the HUD countdown when the alpha value D_001E6508 is not
 *   zero. It picks the first of three bands of D_001FBC40 whose limit is not
 *   below the remaining time, prints a label in white, chooses one of the two
 *   colors of the band according to the parity of (time - 1) divided by the
 *   band period, and prints minutes, seconds and hundredths with separators,
 *   the hundredths in a font 0.65 times as large.
 * Evidence: The time D_001E6504 is divided by 60 for the minutes and the
 *   fraction multiplied by 100; func_0A6B28 is the pixel length of a string.
 *   The label is either the buffer D_001E6518 or the text returned by
 *   func_12B448; when each is used is only known from the flag D_001E6598.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0B34C8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0B34C8 */
typedef struct TimerBand {
    float limit;
    float period;
    unsigned int odd_color;
    unsigned int even_color;
} TimerBand;

extern int D_001E6508;
extern float D_001E6504;
extern int D_001E650C;
extern int D_001E6510;
extern int D_001E6500;
extern unsigned char D_001E6598;
extern char D_001E6518[];
extern int D_001D9218;
extern TimerBand D_001FBC40[3];
extern char D_001FBC20[];
extern char D_001FBC28[];
extern char D_001FBC30[];
extern char D_001FBC38[];
extern char D_0030FDA8[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0A6130(int font, float *offset);
extern char *func_12B448(int id);
extern void func_0A5F50(int color);
extern void func_0A6B70(short x, short y, const char *text);
extern void func_0A7710(short x, short y, const char *text, float advance, float width, float height);
extern void func_0A6E08(short x, short y, const char *text, float width, float height);
extern int func_0A6B28(const char *text);

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_0B34C8(void)
{
    int band;
    int phase;
    const char *label;
    float x;
    float seconds;
    int minutes;
    int whole;
    int hundredths;

    if (D_001E6508 == 0)
        return;
    func_0A6130(D_001D9218, 0);
    for (band = 0; band < 3; band++) {
        if (D_001E6504 <= D_001FBC40[band].limit)
            break;
    }
    if (band >= 3)
        return;
    phase = (int)((D_001E6504 - 1.0f) / D_001FBC40[band].period);
    if (D_001E6598)
        label = D_001E6518;
    else
        label = func_12B448(D_001E6500);
    func_0A5F50(WithAlpha(0xFFFFFF, D_001E6508));
    func_0A6B70(D_001E650C, D_001E6510, label);
    if (phase & 1)
        func_0A5F50(WithAlpha(D_001FBC40[band].odd_color, D_001E6508));
    else
        func_0A5F50(WithAlpha(D_001FBC40[band].even_color, D_001E6508));
    x = D_001E650C;
    minutes = (int)(D_001E6504 / 60.0f);
    seconds = D_001E6504 - minutes * 60;
    whole = (int)seconds;
    hundredths = (int)((seconds - whole) * 100.0f);
    sprintf(D_0030FDA8, D_001FBC20, minutes);
    func_0A7710((int)x, D_001E6510 + 19, D_0030FDA8, 18.0f, 1.5f, 1.5f);
    x += strlen(D_0030FDA8) * 18.0f + -2.0f;
    func_0A6E08((int)x, D_001E6510 + 19, D_001FBC28, 1.5f, 1.5f);
    x += func_0A6B28(D_001FBC28);
    sprintf(D_0030FDA8, D_001FBC30, whole);
    func_0A7710((int)x, D_001E6510 + 19, D_0030FDA8, 18.0f, 1.5f, 1.5f);
    x += strlen(D_0030FDA8) * 18.0f;
    func_0A6E08((int)x, D_001E6510 + 15, D_001FBC38, 0.9749999642372131f, 0.9749999642372131f);
    x += 4.0f;
    sprintf(D_0030FDA8, D_001FBC30, hundredths);
    func_0A7710((int)x, D_001E6510 + 15, D_0030FDA8, 11.699999809265137f, 0.9749999642372131f, 0.9749999642372131f);
}
