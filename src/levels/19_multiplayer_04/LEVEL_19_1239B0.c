/* RAC5 role
 * Symbol: func_1239B0
 * Name: DrawMenuColumn
 * Kind: descriptive
 * Subsystem: HUD and menus / Multiplayer
 * Confidence: medium
 * Behavior: Draws the five entries of one of two menu columns. While the
 *   scroll counter of the column is not zero it moves it one step to zero,
 *   shifts each entry sideways by a cosine ease, sets a grey level that falls
 *   off with the distance from the centre, draws it and restores its position.
 *   At rest it draws the entries as they are, with the selected one in the
 *   grey level taken from the alpha of func_0A0CB0. The second argument is not
 *   read.
 * Evidence: The counter at D_001BDA88 is compared with the length D_001BDB18
 *   inside cosf, the index is compared with D_001BDA80, the byte color is
 *   packed into the color word of the 0x100 byte entry, and each entry goes to
 *   func_123000 with the column and the bounds of the layout id. What the
 *   entries show is unknown.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x1239B0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x1239B0 */
typedef struct {
    long field_00;
    char pad_08[0x84];
    float x;
    char pad_90[0x10];
    unsigned int color;
    char pad_A4[0x5C];
} Entry;

typedef struct {
    int values[4];
} Bounds;

extern int D_001BDA80[2];
extern float D_001BDA88[2];
extern float D_001BDB18;
extern int D_001BDB30[2];
extern char D_001ABC30[];
extern Entry D_002E21C0[2][5];

extern float cosf(float x);
extern double func_197FA8(float x);
extern int func_197AD8(double a, double b);
extern double func_197548(double a, double b);
extern int func_197858(int, int);
extern int func_197CB8(int);
extern unsigned int func_09C688(int id, Bounds *bounds, float delta);
extern unsigned int func_0A0CB0(void *state);
extern void func_123000(int column, Entry *entry, Bounds *bounds);

static inline double Abs(double x)
{
    if (func_197AD8(x, 0.0) < 0)
        x = func_197548(0.0, x);
    return x;
}

static inline float Clamp01(float value)
{
    if (value < 0.0f)
        value = 0.0f;
    if (value > 1.0f)
        value = 1.0f;
    return value;
}

static inline unsigned int Gray(float level)
{
    int value = (int)(level * 255.0f);
    int pair = value | value << 8;

    return pair << 16 | pair | 0xFF000000;
}

void func_1239B0(int column, int unused)
{
    Bounds bounds;
    unsigned int alpha;
    unsigned int i;

    func_09C688(D_001BDB30[column], &bounds, 0.0f);
    if (D_001BDA88[column] > 0.0f)
        D_001BDA88[column] -= 1.0f;
    else if (D_001BDA88[column] < 0.0f)
        D_001BDA88[column] += 1.0f;
    alpha = func_0A0CB0(D_001ABC30) & 0xFF000000;
    for (i = 0; i < 5; i++) {
        float offset = 0.0f; /* FAKEMATCH: the first value is never read; it only decides which values stay in registers; without it the code is 4 bytes longer */

        if (D_001BDA88[column] != 0.0f) {
            float x = D_002E21C0[column][i].x;
            float level;

            if (D_001BDA88[column] > 0.0f)
                offset = (cosf(3.1415927f - D_001BDA88[column] * 3.1415927f / D_001BDB18) + 1.0f) * 0.5f;
            else
                offset = -(cosf(3.1415927f - D_001BDA88[column] * -3.1415927f / D_001BDB18) + 1.0f) * 0.5f;
            D_002E21C0[column][i].x += offset * 0.8f;
            level = Clamp01(((float (*)(double x))func_197CB8)(func_197548(1.0, ((double (*)(double a, double b))func_197858)(Abs(func_197FA8(D_002E21C0[column][i].x - 0.0f)), 1.600000023841858))));
            D_002E21C0[column][i].color = Gray(level);
            func_123000(column, &D_002E21C0[column][i], &bounds);
            D_002E21C0[column][i].x = x;
        } else {
            if (i == D_001BDA80[column]) {
                alpha = alpha >> 24;
                D_002E21C0[column][i].color = alpha | alpha << 8 | alpha << 16 | 0xFF000000;
            }
            func_123000(column, &D_002E21C0[column][i], &bounds);
        }
    }
}
