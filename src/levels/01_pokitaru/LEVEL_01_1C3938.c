/* RAC5 role
 * Symbol: func_1C3938
 * Name: InitEffectDescriptions
 * Kind: descriptive
 * Subsystem: Effects / Static tables
 * Confidence: high
 * Behavior: Runs once at load time, when called for initialization with the
 *   default priority. Sets the vector D_003985F0 to (0, 0, 0, 1) and fills
 *   three 76-byte effect descriptions at D_00398600 with colors, frame counts,
 *   rates and two damping factors computed with powf.
 * Evidence: The guard on (1, 0xFFFF) is the form of a static initializer and
 *   its only caller passes these values. The meaning of the single float
 *   fields is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1C3938; one complete USA placement
 */

/* LEVEL_01.REL:0x1C3938 */
typedef struct {
    unsigned int col[4];
    int n10, n14;
    float f18, f1C, f20, f24, f28, f2C, f30, f34, f38, f3C;
    float f40, f44;
    unsigned char b48, kind_49, b4A, b4B;
} Def;

typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 D_003985F0;
extern Def D_00398600[3];

extern float powf(float x, float y);

/* Writes one description and steps to the next one, also after the last. */
#define ADD_DEF(next, shape...) (*(next) = (Def)shape, (next)++)

void func_1C3938(int initialize, int priority)
{
    Def *p;
    int kind;

    if (priority != 0xFFFF || initialize == 0)
        return;

    D_003985F0.x = 0;
    D_003985F0.y = 0;
    D_003985F0.z = 0;
    D_003985F0.w = 1.0f;
    p = D_00398600;
    kind = 2;

    ADD_DEF(p, { .col = { 0xAA666666, 0xBB888888, 0x00DDDDDD, 0x00FFFFFF }, .n10 = 15, .n14 = 30,
        .f18 = 0.016666668f, .f1C = 0.050000004f, .f20 = 60.0f, .f24 = 0.02f, .f28 = 0.08f, .f2C = 0.15f,
        .f30 = 0.3f, .f34 = 0.052359883f, .f38 = 0.104719765f, .f3C = 0.7853982f,
        .f40 = powf(0.99f, 1.0f), .f44 = powf(0.995f, 1.0f), .kind_49 = kind });

    ADD_DEF(p, { .col = { 0xAA666666, 0xBB888888, 0x00DDDDDD, 0x00FFFFFF }, .n10 = 15, .n14 = 30,
        .f18 = 0.020000001f, .f1C = 0.060000002f, .f20 = 120.0f, .f24 = 0.02f, .f28 = 0.04f, .f2C = 0.08f,
        .f30 = 0.1f, .f34 = 0.052359883f, .f38 = 0.104719765f, .f3C = 0.31415927f,
        .f40 = powf(0.97f, 1.0f), .f44 = powf(0.98f, 1.0f), .kind_49 = 2 });

    ADD_DEF(p, { .col = { 0xAA666666, 0xBB888888, 0x00DDDDDD, 0x00FFFFFF }, .n10 = 15, .n14 = 30,
        .f18 = 0.050000004f, .f1C = 0.050000004f, .f20 = 60.0f, .f24 = 0.05f, .f28 = 0.05f, .f2C = 0.3f,
        .f30 = 0.3f, .f34 = 0.052359883f, .f38 = 0.104719765f,
        .f40 = powf(0.1f, 1.0f), .f44 = powf(0.1f, 1.0f), .kind_49 = 2 });
}
