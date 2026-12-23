/* RAC5 role
 * Symbol: func_0F5148
 * Name: DrawMenuColumn
 * Kind: descriptive
 * Subsystem: HUD and menus / Multiplayer
 * Confidence: medium
 * Behavior: Draws the five entries of one of two menu columns. While the
 *   scroll counter of the column is not zero it moves it one step to zero,
 *   shifts each entry sideways by a cosine ease, sets a grey level that falls
 *   off with the distance from the centre, draws it and restores its position.
 *   At rest it draws the entries as they are, with the selected one in the
 *   grey level taken from the alpha of func_08BB18. The second argument is not
 *   read.
 * Evidence: The counter at D_0011EFB0 is compared with the length D_0011F040
 *   inside cosf, the index is compared with D_0011EFA8, the byte color is
 *   packed into the color word of the 0x100 byte entry, and each entry goes to
 *   func_0F4798 with the column and the bounds of the layout id. What the
 *   entries show is unknown.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0F5148; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0F5148 */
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

extern int D_0011EFA8[2];
extern float D_0011EFB0[2];
extern float D_0011F040;
extern int D_0011F058[2];
extern char D_0010D190[];
extern Entry D_00205580[2][5];

extern float cosf(float x);
extern double func_0F9510(float x);
extern int func_0F9040(double a, double b);
extern double func_0F8AB0(double a, double b);
extern int func_0F8DC0(int, int);
extern int func_0F9220(int);
extern unsigned int func_0874F0(int id, Bounds *bounds, float delta);
extern unsigned int func_08BB18(void *state);
extern void func_0F4798(int column, Entry *entry, Bounds *bounds);

static inline double Abs(double x)
{
    if (func_0F9040(x, 0.0) < 0)
        x = func_0F8AB0(0.0, x);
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

void func_0F5148(int column, int unused)
{
    Bounds bounds;
    unsigned int alpha;
    unsigned int i;

    func_0874F0(D_0011F058[column], &bounds, 0.0f);
    if (D_0011EFB0[column] > 0.0f)
        D_0011EFB0[column] -= 1.0f;
    else if (D_0011EFB0[column] < 0.0f)
        D_0011EFB0[column] += 1.0f;
    alpha = func_08BB18(D_0010D190) & 0xFF000000;
    for (i = 0; i < 5; i++) {
        float offset = 0.0f; /* FAKEMATCH: the first value is never read; it only decides which values stay in registers; without it the code is 4 bytes longer */

        if (D_0011EFB0[column] != 0.0f) {
            float x = D_00205580[column][i].x;
            float level;

            if (D_0011EFB0[column] > 0.0f)
                offset = (cosf(3.1415927f - D_0011EFB0[column] * 3.1415927f / D_0011F040) + 1.0f) * 0.5f;
            else
                offset = -(cosf(3.1415927f - D_0011EFB0[column] * -3.1415927f / D_0011F040) + 1.0f) * 0.5f;
            D_00205580[column][i].x += offset * 0.8f;
            level = Clamp01(((float (*)(double x))func_0F9220)(func_0F8AB0(1.0, ((double (*)(double a, double b))func_0F8DC0)(Abs(func_0F9510(D_00205580[column][i].x - 0.0f)), 1.600000023841858))));
            D_00205580[column][i].color = Gray(level);
            func_0F4798(column, &D_00205580[column][i], &bounds);
            D_00205580[column][i].x = x;
        } else {
            if (i == D_0011EFA8[column]) {
                alpha = alpha >> 24;
                D_00205580[column][i].color = alpha | alpha << 8 | alpha << 16 | 0xFF000000;
            }
            func_0F4798(column, &D_00205580[column][i], &bounds);
        }
    }
}
