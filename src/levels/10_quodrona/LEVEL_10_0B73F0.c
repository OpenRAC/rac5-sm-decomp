/* RAC5 role
 * Symbol: func_0B73F0
 * Name: DrawHudCountdown
 * Kind: descriptive
 * Subsystem: HUD / Timer
 * Confidence: high
 * Behavior: Draws the HUD countdown when the alpha value D_00205708 is not
 *   zero. It picks the first of three bands of D_0021AFC0 whose limit is not
 *   below the remaining time, prints a label in white, chooses one of the two
 *   colors of the band according to the parity of (time - 1) divided by the
 *   band period, and prints minutes, seconds and hundredths with separators,
 *   the hundredths in a font 0.65 times as large.
 * Evidence: The time D_00205704 is divided by 60 for the minutes and the
 *   fraction multiplied by 100; func_0AA990 is the pixel length of a string.
 *   The label is either the buffer D_00205718 or the text returned by
 *   func_130310; when each is used is only known from the flag D_00205798.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0B73F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0B73F0 */
typedef struct TimerBand {
    float limit;
    float period;
    unsigned int odd_color;
    unsigned int even_color;
} TimerBand;

extern int D_00205708;
extern float D_00205704;
extern int D_0020570C;
extern int D_00205710;
extern int D_00205700;
extern unsigned char D_00205798;
extern char D_00205718[];
extern int D_001F8418;
extern TimerBand D_0021AFC0[3];
extern char D_0021AFA0[];
extern char D_0021AFA8[];
extern char D_0021AFB0[];
extern char D_0021AFB8[];
extern char D_00331A28[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0A9F98(int font, float *offset);
extern char *func_130310(int id);
extern void func_0A9DB8(int color);
extern void func_0AA9D8(short x, short y, const char *text);
extern void func_0AB578(short x, short y, const char *text, float advance, float width, float height);
extern void func_0AAC70(short x, short y, const char *text, float width, float height);
extern int func_0AA990(const char *text);

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_0B73F0(void)
{
    int band;
    int phase;
    const char *label;
    float x;
    float seconds;
    int minutes;
    int whole;
    int hundredths;

    if (D_00205708 == 0)
        return;
    func_0A9F98(D_001F8418, 0);
    for (band = 0; band < 3; band++) {
        if (D_00205704 <= D_0021AFC0[band].limit)
            break;
    }
    if (band >= 3)
        return;
    phase = (int)((D_00205704 - 1.0f) / D_0021AFC0[band].period);
    if (D_00205798)
        label = D_00205718;
    else
        label = func_130310(D_00205700);
    func_0A9DB8(WithAlpha(0xFFFFFF, D_00205708));
    func_0AA9D8(D_0020570C, D_00205710, label);
    if (phase & 1)
        func_0A9DB8(WithAlpha(D_0021AFC0[band].odd_color, D_00205708));
    else
        func_0A9DB8(WithAlpha(D_0021AFC0[band].even_color, D_00205708));
    x = D_0020570C;
    minutes = (int)(D_00205704 / 60.0f);
    seconds = D_00205704 - minutes * 60;
    whole = (int)seconds;
    hundredths = (int)((seconds - whole) * 100.0f);
    sprintf(D_00331A28, D_0021AFA0, minutes);
    func_0AB578((int)x, D_00205710 + 19, D_00331A28, 18.0f, 1.5f, 1.5f);
    x += strlen(D_00331A28) * 18.0f + -2.0f;
    func_0AAC70((int)x, D_00205710 + 19, D_0021AFA8, 1.5f, 1.5f);
    x += func_0AA990(D_0021AFA8);
    sprintf(D_00331A28, D_0021AFB0, whole);
    func_0AB578((int)x, D_00205710 + 19, D_00331A28, 18.0f, 1.5f, 1.5f);
    x += strlen(D_00331A28) * 18.0f;
    func_0AAC70((int)x, D_00205710 + 15, D_0021AFB8, 0.9749999642372131f, 0.9749999642372131f);
    x += 4.0f;
    sprintf(D_00331A28, D_0021AFB0, hundredths);
    func_0AB578((int)x, D_00205710 + 15, D_00331A28, 11.699999809265137f, 0.9749999642372131f, 0.9749999642372131f);
}
