/* RAC5 role
 * Symbol: func_0C1108
 * Name: DrawHudCountdown
 * Kind: descriptive
 * Subsystem: HUD / Timer
 * Confidence: high
 * Behavior: Draws the HUD countdown when the alpha value D_002455C8 is not
 *   zero. It picks the first of three bands of D_0025BCC0 whose limit is not
 *   below the remaining time, prints a label in white, chooses one of the two
 *   colors of the band according to the parity of (time - 1) divided by the
 *   band period, and prints minutes, seconds and hundredths with separators,
 *   the hundredths in a font 0.65 times as large.
 * Evidence: The time D_002455C4 is divided by 60 for the minutes and the
 *   fraction multiplied by 100; func_0B41B0 is the pixel length of a string.
 *   The label is either the buffer D_002455D8 or the text returned by
 *   func_1439E8; when each is used is only known from the flag D_00245658.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0C1108; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0C1108 */
typedef struct TimerBand {
    float limit;
    float period;
    unsigned int odd_color;
    unsigned int even_color;
} TimerBand;

extern int D_002455C8;
extern float D_002455C4;
extern int D_002455CC;
extern int D_002455D0;
extern int D_002455C0;
extern unsigned char D_00245658;
extern char D_002455D8[];
extern int D_00237F98;
extern TimerBand D_0025BCC0[3];
extern char D_0025BCA0[];
extern char D_0025BCA8[];
extern char D_0025BCB0[];
extern char D_0025BCB8[];
extern char D_003778A8[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0B37B8(int font, float *offset);
extern char *func_1439E8(int id);
extern void func_0B35D8(int color);
extern void func_0B41F8(short x, short y, const char *text);
extern void func_0B4D98(short x, short y, const char *text, float advance, float width, float height);
extern void func_0B4490(short x, short y, const char *text, float width, float height);
extern int func_0B41B0(const char *text);

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_0C1108(void)
{
    int band;
    int phase;
    const char *label;
    float x;
    float seconds;
    int minutes;
    int whole;
    int hundredths;

    if (D_002455C8 == 0)
        return;
    func_0B37B8(D_00237F98, 0);
    for (band = 0; band < 3; band++) {
        if (D_002455C4 <= D_0025BCC0[band].limit)
            break;
    }
    if (band >= 3)
        return;
    phase = (int)((D_002455C4 - 1.0f) / D_0025BCC0[band].period);
    if (D_00245658)
        label = D_002455D8;
    else
        label = func_1439E8(D_002455C0);
    func_0B35D8(WithAlpha(0xFFFFFF, D_002455C8));
    func_0B41F8(D_002455CC, D_002455D0, label);
    if (phase & 1)
        func_0B35D8(WithAlpha(D_0025BCC0[band].odd_color, D_002455C8));
    else
        func_0B35D8(WithAlpha(D_0025BCC0[band].even_color, D_002455C8));
    x = D_002455CC;
    minutes = (int)(D_002455C4 / 60.0f);
    seconds = D_002455C4 - minutes * 60;
    whole = (int)seconds;
    hundredths = (int)((seconds - whole) * 100.0f);
    sprintf(D_003778A8, D_0025BCA0, minutes);
    func_0B4D98((int)x, D_002455D0 + 19, D_003778A8, 18.0f, 1.5f, 1.5f);
    x += strlen(D_003778A8) * 18.0f + -2.0f;
    func_0B4490((int)x, D_002455D0 + 19, D_0025BCA8, 1.5f, 1.5f);
    x += func_0B41B0(D_0025BCA8);
    sprintf(D_003778A8, D_0025BCB0, whole);
    func_0B4D98((int)x, D_002455D0 + 19, D_003778A8, 18.0f, 1.5f, 1.5f);
    x += strlen(D_003778A8) * 18.0f;
    func_0B4490((int)x, D_002455D0 + 15, D_0025BCB8, 0.9749999642372131f, 0.9749999642372131f);
    x += 4.0f;
    sprintf(D_003778A8, D_0025BCB0, hundredths);
    func_0B4D98((int)x, D_002455D0 + 15, D_003778A8, 11.699999809265137f, 0.9749999642372131f, 0.9749999642372131f);
}
