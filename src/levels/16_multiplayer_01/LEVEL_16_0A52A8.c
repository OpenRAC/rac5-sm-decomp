/* RAC5 role
 * Symbol: func_0A52A8
 * Name: DrawHudCountdown
 * Kind: descriptive
 * Subsystem: HUD / Timer
 * Confidence: high
 * Behavior: Draws the HUD countdown when the alpha value D_001AA788 is not
 *   zero. It picks the first of three bands of D_001C6D70 whose limit is not
 *   below the remaining time, prints a label in white, chooses one of the two
 *   colors of the band according to the parity of (time - 1) divided by the
 *   band period, and prints minutes, seconds and hundredths with separators,
 *   the hundredths in a font 0.65 times as large.
 * Evidence: The time D_001AA784 is divided by 60 for the minutes and the
 *   fraction multiplied by 100; func_097F68 is the pixel length of a string.
 *   The label is either the buffer D_001AA798 or the text returned by
 *   func_10F330; when each is used is only known from the flag D_001AA818.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0A52A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0A52A8 */
typedef struct TimerBand {
    float limit;
    float period;
    unsigned int odd_color;
    unsigned int even_color;
} TimerBand;

extern int D_001AA788;
extern float D_001AA784;
extern int D_001AA78C;
extern int D_001AA790;
extern int D_001AA780;
extern unsigned char D_001AA818;
extern char D_001AA798[];
extern int D_0019AEA0;
extern TimerBand D_001C6D70[3];
extern char D_001C6D50[];
extern char D_001C6D58[];
extern char D_001C6D60[];
extern char D_001C6D68[];
extern char D_00276568[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_097540(int font, float *offset);
extern char *func_10F330(int id);
extern void func_097360(int color);
extern void func_097FB0(short x, short y, const char *text);
extern void func_098B50(short x, short y, const char *text, float advance, float width, float height);
extern void func_098248(short x, short y, const char *text, float width, float height);
extern int func_097F68(const char *text);

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_0A52A8(void)
{
    int band;
    int phase;
    const char *label;
    float x;
    float seconds;
    int minutes;
    int whole;
    int hundredths;

    if (D_001AA788 == 0)
        return;
    func_097540(D_0019AEA0, 0);
    for (band = 0; band < 3; band++) {
        if (D_001AA784 <= D_001C6D70[band].limit)
            break;
    }
    if (band >= 3)
        return;
    phase = (int)((D_001AA784 - 1.0f) / D_001C6D70[band].period);
    if (D_001AA818)
        label = D_001AA798;
    else
        label = func_10F330(D_001AA780);
    func_097360(WithAlpha(0xFFFFFF, D_001AA788));
    func_097FB0(D_001AA78C, D_001AA790, label);
    if (phase & 1)
        func_097360(WithAlpha(D_001C6D70[band].odd_color, D_001AA788));
    else
        func_097360(WithAlpha(D_001C6D70[band].even_color, D_001AA788));
    x = D_001AA78C;
    minutes = (int)(D_001AA784 / 60.0f);
    seconds = D_001AA784 - minutes * 60;
    whole = (int)seconds;
    hundredths = (int)((seconds - whole) * 100.0f);
    sprintf(D_00276568, D_001C6D50, minutes);
    func_098B50((int)x, D_001AA790 + 19, D_00276568, 18.0f, 1.5f, 1.5f);
    x += strlen(D_00276568) * 18.0f + -2.0f;
    func_098248((int)x, D_001AA790 + 19, D_001C6D58, 1.5f, 1.5f);
    x += func_097F68(D_001C6D58);
    sprintf(D_00276568, D_001C6D60, whole);
    func_098B50((int)x, D_001AA790 + 19, D_00276568, 18.0f, 1.5f, 1.5f);
    x += strlen(D_00276568) * 18.0f;
    func_098248((int)x, D_001AA790 + 15, D_001C6D68, 0.9749999642372131f, 0.9749999642372131f);
    x += 4.0f;
    sprintf(D_00276568, D_001C6D60, hundredths);
    func_098B50((int)x, D_001AA790 + 15, D_00276568, 11.699999809265137f, 0.9749999642372131f, 0.9749999642372131f);
}
