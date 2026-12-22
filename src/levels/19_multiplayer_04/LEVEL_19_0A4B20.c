/* RAC5 role
 * Symbol: func_0A4B20
 * Name: DrawHudCountdown
 * Kind: descriptive
 * Subsystem: HUD / Timer
 * Confidence: high
 * Behavior: Draws the HUD countdown when the alpha value D_001AB908 is not
 *   zero. It picks the first of three bands of D_001C7F70 whose limit is not
 *   below the remaining time, prints a label in white, chooses one of the two
 *   colors of the band according to the parity of (time - 1) divided by the
 *   band period, and prints minutes, seconds and hundredths with separators,
 *   the hundredths in a font 0.65 times as large.
 * Evidence: The time D_001AB904 is divided by 60 for the minutes and the
 *   fraction multiplied by 100; func_0977F8 is the pixel length of a string.
 *   The label is either the buffer D_001AB918 or the text returned by
 *   func_10F9D0; when each is used is only known from the flag D_001AB998.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0A4B20; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0A4B20 */
typedef struct TimerBand {
    float limit;
    float period;
    unsigned int odd_color;
    unsigned int even_color;
} TimerBand;

extern int D_001AB908;
extern float D_001AB904;
extern int D_001AB90C;
extern int D_001AB910;
extern int D_001AB900;
extern unsigned char D_001AB998;
extern char D_001AB918[];
extern int D_0019C020;
extern TimerBand D_001C7F70[3];
extern char D_001C7F50[];
extern char D_001C7F58[];
extern char D_001C7F60[];
extern char D_001C7F68[];
extern char D_002766E8[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_096DD0(int font, float *offset);
extern char *func_10F9D0(int id);
extern void func_096BF0(int color);
extern void func_097840(short x, short y, const char *text);
extern void func_0983E0(short x, short y, const char *text, float advance, float width, float height);
extern void func_097AD8(short x, short y, const char *text, float width, float height);
extern int func_0977F8(const char *text);

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_0A4B20(void)
{
    int band;
    int phase;
    const char *label;
    float x;
    float seconds;
    int minutes;
    int whole;
    int hundredths;

    if (D_001AB908 == 0)
        return;
    func_096DD0(D_0019C020, 0);
    for (band = 0; band < 3; band++) {
        if (D_001AB904 <= D_001C7F70[band].limit)
            break;
    }
    if (band >= 3)
        return;
    phase = (int)((D_001AB904 - 1.0f) / D_001C7F70[band].period);
    if (D_001AB998)
        label = D_001AB918;
    else
        label = func_10F9D0(D_001AB900);
    func_096BF0(WithAlpha(0xFFFFFF, D_001AB908));
    func_097840(D_001AB90C, D_001AB910, label);
    if (phase & 1)
        func_096BF0(WithAlpha(D_001C7F70[band].odd_color, D_001AB908));
    else
        func_096BF0(WithAlpha(D_001C7F70[band].even_color, D_001AB908));
    x = D_001AB90C;
    minutes = (int)(D_001AB904 / 60.0f);
    seconds = D_001AB904 - minutes * 60;
    whole = (int)seconds;
    hundredths = (int)((seconds - whole) * 100.0f);
    sprintf(D_002766E8, D_001C7F50, minutes);
    func_0983E0((int)x, D_001AB910 + 19, D_002766E8, 18.0f, 1.5f, 1.5f);
    x += strlen(D_002766E8) * 18.0f + -2.0f;
    func_097AD8((int)x, D_001AB910 + 19, D_001C7F58, 1.5f, 1.5f);
    x += func_0977F8(D_001C7F58);
    sprintf(D_002766E8, D_001C7F60, whole);
    func_0983E0((int)x, D_001AB910 + 19, D_002766E8, 18.0f, 1.5f, 1.5f);
    x += strlen(D_002766E8) * 18.0f;
    func_097AD8((int)x, D_001AB910 + 15, D_001C7F68, 0.9749999642372131f, 0.9749999642372131f);
    x += 4.0f;
    sprintf(D_002766E8, D_001C7F60, hundredths);
    func_0983E0((int)x, D_001AB910 + 15, D_002766E8, 11.699999809265137f, 0.9749999642372131f, 0.9749999642372131f);
}
