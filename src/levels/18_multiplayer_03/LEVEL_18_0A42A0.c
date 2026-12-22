/* RAC5 role
 * Symbol: func_0A42A0
 * Name: DrawHudCountdown
 * Kind: descriptive
 * Subsystem: HUD / Timer
 * Confidence: high
 * Behavior: Draws the HUD countdown when the alpha value D_001ABC08 is not
 *   zero. It picks the first of three bands of D_001C82F0 whose limit is not
 *   below the remaining time, prints a label in white, chooses one of the two
 *   colors of the band according to the parity of (time - 1) divided by the
 *   band period, and prints minutes, seconds and hundredths with separators,
 *   the hundredths in a font 0.65 times as large.
 * Evidence: The time D_001ABC04 is divided by 60 for the minutes and the
 *   fraction multiplied by 100; func_096F78 is the pixel length of a string.
 *   The label is either the buffer D_001ABC18 or the text returned by
 *   func_10DFE0; when each is used is only known from the flag D_001ABC98.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0A42A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0A42A0 */
typedef struct TimerBand {
    float limit;
    float period;
    unsigned int odd_color;
    unsigned int even_color;
} TimerBand;

extern int D_001ABC08;
extern float D_001ABC04;
extern int D_001ABC0C;
extern int D_001ABC10;
extern int D_001ABC00;
extern unsigned char D_001ABC98;
extern char D_001ABC18[];
extern int D_0019C320;
extern TimerBand D_001C82F0[3];
extern char D_001C82D0[];
extern char D_001C82D8[];
extern char D_001C82E0[];
extern char D_001C82E8[];
extern char D_002768E8[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_096550(int font, float *offset);
extern char *func_10DFE0(int id);
extern void func_096370(int color);
extern void func_096FC0(short x, short y, const char *text);
extern void func_097B60(short x, short y, const char *text, float advance, float width, float height);
extern void func_097258(short x, short y, const char *text, float width, float height);
extern int func_096F78(const char *text);

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_0A42A0(void)
{
    int band;
    int phase;
    const char *label;
    float x;
    float seconds;
    int minutes;
    int whole;
    int hundredths;

    if (D_001ABC08 == 0)
        return;
    func_096550(D_0019C320, 0);
    for (band = 0; band < 3; band++) {
        if (D_001ABC04 <= D_001C82F0[band].limit)
            break;
    }
    if (band >= 3)
        return;
    phase = (int)((D_001ABC04 - 1.0f) / D_001C82F0[band].period);
    if (D_001ABC98)
        label = D_001ABC18;
    else
        label = func_10DFE0(D_001ABC00);
    func_096370(WithAlpha(0xFFFFFF, D_001ABC08));
    func_096FC0(D_001ABC0C, D_001ABC10, label);
    if (phase & 1)
        func_096370(WithAlpha(D_001C82F0[band].odd_color, D_001ABC08));
    else
        func_096370(WithAlpha(D_001C82F0[band].even_color, D_001ABC08));
    x = D_001ABC0C;
    minutes = (int)(D_001ABC04 / 60.0f);
    seconds = D_001ABC04 - minutes * 60;
    whole = (int)seconds;
    hundredths = (int)((seconds - whole) * 100.0f);
    sprintf(D_002768E8, D_001C82D0, minutes);
    func_097B60((int)x, D_001ABC10 + 19, D_002768E8, 18.0f, 1.5f, 1.5f);
    x += strlen(D_002768E8) * 18.0f + -2.0f;
    func_097258((int)x, D_001ABC10 + 19, D_001C82D8, 1.5f, 1.5f);
    x += func_096F78(D_001C82D8);
    sprintf(D_002768E8, D_001C82E0, whole);
    func_097B60((int)x, D_001ABC10 + 19, D_002768E8, 18.0f, 1.5f, 1.5f);
    x += strlen(D_002768E8) * 18.0f;
    func_097258((int)x, D_001ABC10 + 15, D_001C82E8, 0.9749999642372131f, 0.9749999642372131f);
    x += 4.0f;
    sprintf(D_002768E8, D_001C82E0, hundredths);
    func_097B60((int)x, D_001ABC10 + 15, D_002768E8, 11.699999809265137f, 0.9749999642372131f, 0.9749999642372131f);
}
