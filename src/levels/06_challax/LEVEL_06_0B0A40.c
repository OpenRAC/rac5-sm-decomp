/* RAC5 role
 * Symbol: func_0B0A40
 * Name: DrawHudCountdown
 * Kind: descriptive
 * Subsystem: HUD / Timer
 * Confidence: high
 * Behavior: Draws the HUD countdown when the alpha value D_001EB608 is not
 *   zero. It picks the first of three bands of D_00200EC0 whose limit is not
 *   below the remaining time, prints a label in white, chooses one of the two
 *   colors of the band according to the parity of (time - 1) divided by the
 *   band period, and prints minutes, seconds and hundredths with separators,
 *   the hundredths in a font 0.65 times as large.
 * Evidence: The time D_001EB604 is divided by 60 for the minutes and the
 *   fraction multiplied by 100; func_0A4048 is the pixel length of a string.
 *   The label is either the buffer D_001EB618 or the text returned by
 *   func_128B80; when each is used is only known from the flag D_001EB698.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0B0A40; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0B0A40 */
typedef struct TimerBand {
    float limit;
    float period;
    unsigned int odd_color;
    unsigned int even_color;
} TimerBand;

extern int D_001EB608;
extern float D_001EB604;
extern int D_001EB60C;
extern int D_001EB610;
extern int D_001EB600;
extern unsigned char D_001EB698;
extern char D_001EB618[];
extern int D_001DE318;
extern TimerBand D_00200EC0[3];
extern char D_00200EA0[];
extern char D_00200EA8[];
extern char D_00200EB0[];
extern char D_00200EB8[];
extern char D_003153A8[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0A3650(int font, float *offset);
extern char *func_128B80(int id);
extern void func_0A3470(int color);
extern void func_0A4090(short x, short y, const char *text);
extern void func_0A4C30(short x, short y, const char *text, float advance, float width, float height);
extern void func_0A4328(short x, short y, const char *text, float width, float height);
extern int func_0A4048(const char *text);

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_0B0A40(void)
{
    int band;
    int phase;
    const char *label;
    float x;
    float seconds;
    int minutes;
    int whole;
    int hundredths;

    if (D_001EB608 == 0)
        return;
    func_0A3650(D_001DE318, 0);
    for (band = 0; band < 3; band++) {
        if (D_001EB604 <= D_00200EC0[band].limit)
            break;
    }
    if (band >= 3)
        return;
    phase = (int)((D_001EB604 - 1.0f) / D_00200EC0[band].period);
    if (D_001EB698)
        label = D_001EB618;
    else
        label = func_128B80(D_001EB600);
    func_0A3470(WithAlpha(0xFFFFFF, D_001EB608));
    func_0A4090(D_001EB60C, D_001EB610, label);
    if (phase & 1)
        func_0A3470(WithAlpha(D_00200EC0[band].odd_color, D_001EB608));
    else
        func_0A3470(WithAlpha(D_00200EC0[band].even_color, D_001EB608));
    x = D_001EB60C;
    minutes = (int)(D_001EB604 / 60.0f);
    seconds = D_001EB604 - minutes * 60;
    whole = (int)seconds;
    hundredths = (int)((seconds - whole) * 100.0f);
    sprintf(D_003153A8, D_00200EA0, minutes);
    func_0A4C30((int)x, D_001EB610 + 19, D_003153A8, 18.0f, 1.5f, 1.5f);
    x += strlen(D_003153A8) * 18.0f + -2.0f;
    func_0A4328((int)x, D_001EB610 + 19, D_00200EA8, 1.5f, 1.5f);
    x += func_0A4048(D_00200EA8);
    sprintf(D_003153A8, D_00200EB0, whole);
    func_0A4C30((int)x, D_001EB610 + 19, D_003153A8, 18.0f, 1.5f, 1.5f);
    x += strlen(D_003153A8) * 18.0f;
    func_0A4328((int)x, D_001EB610 + 15, D_00200EB8, 0.9749999642372131f, 0.9749999642372131f);
    x += 4.0f;
    sprintf(D_003153A8, D_00200EB0, hundredths);
    func_0A4C30((int)x, D_001EB610 + 15, D_003153A8, 11.699999809265137f, 0.9749999642372131f, 0.9749999642372131f);
}
