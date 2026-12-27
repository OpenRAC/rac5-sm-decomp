/* RAC5 role
 * Symbol: func_153B08
 * Name: initStatics__LevelMusic
 * Kind: descriptive
 * Subsystem: Static initialization
 * Confidence: medium
 * Behavior: Generated static initialization of one source file. When it is
 *   called for the initialization pass with the default priority, it sets the
 *   vector (0, 0, 0, 1) and fills three settings records with constants and
 *   the results of powf: two of 0x50 bytes with two colours each, and one of
 *   0x48 bytes with two colours, an angle range of plus and minus 10 degrees
 *   and limits of 60 and 90.
 * Evidence: The two arguments are the initialize flag and the default
 *   priority 0xFFFF of a file initializer; LEVEL_01:0x18CFC0 calls it with
 *   these values. The code lies directly before LevelMusic (0x18CFE0), so the
 *   file it belongs to is not certain; the records look like particle or
 *   effect settings.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x154E48
 */

/* LEVEL_17.REL:0x154E48 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float at_00;
    float at_04;
    float at_08;
    float at_0C;
    float at_10;
    float at_14;
    float at_18;
    float at_1C;
    float at_20;
    float at_24;
    float at_28;
    float at_2C;
    float at_30;
    float at_34;
    float at_38;
    float at_3C;
    unsigned int at_40;
    unsigned int at_44;
    int at_48;
    int at_4C;
} Wide;

typedef struct {
    float at_00;
    float at_04;
    float at_08;
    float at_0C;
    float at_10;
    float at_14;
    float at_18;
    float at_1C;
    float at_20;
    float at_24;
    float at_28;
    float at_2C;
    float at_30;
    float at_34;
    unsigned int at_38;
    unsigned int at_3C;
    int at_40;
    int at_44;
    int more[0];
} Narrow;

extern Vec4 D_002D64F0;
extern Wide D_002D6500;
extern Wide D_002D6550;
extern Narrow D_002D65A0;

extern float powf(float x, float y);

void func_153B08(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_002D64F0.x = 0.0f;
        D_002D64F0.y = 0.0f;
        D_002D64F0.z = 0.0f;
        D_002D64F0.w = 1.0f;
        D_002D6500 = (Wide){
            at_00: (0.008f * STEP * STEP),
            at_04: powf(1.0f, 30.0f * (1.0f / 25)),
            at_08: 0.2f,
            at_0C: (0.060000002f * STEP),
            at_10: 0.0960000008f,
            at_14: 0.25f,
            at_18: 0.7f,
            at_1C: 1.0f,
            at_20: 1.5f,
            at_34: 25.0f,
            at_38: 37.5f,
            at_3C: 1.0f,
            at_40: 0xFFFFFFFF,
            at_44: 0xFFFFBBBB,
            at_48: 1,
            at_4C: 2,
        };
        D_002D6550 = (Wide){
            at_04: powf(0.97f, 30.0f * (1.0f / 25)),
            at_08: 0.2f,
            at_0C: (0.10000001f * STEP),
            at_10: 0.192000002f,
            at_14: 0.25f,
            at_18: 0.7f,
            at_1C: 1.75f,
            at_20: 2.0f,
            at_28: (0.10000001f * STEP),
            at_34: 37.5f,
            at_38: 50.0f,
            at_3C: 1.0f,
            at_40: 0xFFFFFFFF,
            at_44: 0x80FFFFFF,
            at_48: 1,
            at_4C: 1,
        };
        D_002D65A0 = (Narrow){
            at_00: powf(0.97f, 30.0f * (1.0f / 25)),
            at_04: 0.2f,
            at_08: (0.10000001f * STEP),
            at_0C: 0.192000002f,
            at_10: 0.5f,
            at_14: 4.0f,
            at_18: 3.0f,
            at_1C: 5.0f,
            at_20: -0.17453294f,
            at_24: 0.17453294f,
            at_28: -0.0240000002f,
            at_2C: 0.0240000002f,
            at_30: 50.0f,
            at_34: 75.0f,
            at_38: 0x88FFFFFF,
            at_3C: 0x44FFFFFF,
            at_40: 1,
            at_44: 1,
        };
    }
}
