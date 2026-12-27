/* RAC5 role
 * Symbol: func_16BD20
 * Name: InitClankBotTables
 * Kind: inferred
 * Subsystem: Actors / Start-up data
 * Confidence: low
 * Behavior: Start-up initializer that runs only for priority 0xFFFF with a
 *   nonzero first argument. It resets a four-word record with scale 1, clears
 *   and fills a record of three callbacks and one float, and builds four
 *   ranges from the reverse speed, speed, brake, acceleration and turn rate of
 *   a movement tuning table; the last range is a fixed one of 1/90. Every
 *   range gets the same two constants.
 * Evidence: LEVEL_04:0x165130 calls it with 1 and 0xFFFF, the form of a
 *   static initializer. The callback record is passed to a registration helper
 *   by LEVEL_04:0x164528, and D_00278930 is the tuning table that the movement
 *   function of the accepted source LEVEL_04_031D58 reads. The use of the four
 *   ranges is only known from one steering call.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x16D048
 */

/* LEVEL_08.REL:0x16D048 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Object Object;
typedef struct Vec2 Vec2;

typedef struct {
    int count;
    int unused04;
    int unused08;
    float scale;
} Gauge;

typedef struct {
    void (*activate)(Object *object, void *active);
    void (*push)(Object *object, int unused, Vec2 *direction);
    void *unused08;
    void (*locate)(Object *object, float *position);
    float reach;
} Handlers;

typedef struct {
    float minimum;
    float maximum;
    float unknown08;
    float unknown0C;
} Range;

typedef struct {
    float max_speed;
    float max_reverse;
    float turn;
    float acceleration;
    float reverse;
    float brake;
    float drag;
    float decay;
} Tuning;

extern Gauge D_003E2C38;
extern Handlers D_003E2C48;
extern Range D_003E2C60[4];
extern float D_00257728;
extern const Tuning D_00278930;

extern void *memset(void *destination, int value, unsigned int size);
extern void func_16B9F0(Object *object, void *active);
extern void func_204350(Object *object, int unused, Vec2 *direction);
extern void func_16BE78(Object *object, float *position);

void func_16BD20(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        D_003E2C38.count = 0;
        D_003E2C38.unused04 = 0;
        D_003E2C38.unused08 = 0;
        D_003E2C38.scale = 1.0f;
        memset(&D_003E2C48, 0, sizeof(D_003E2C48));
        D_003E2C48.activate = func_16B9F0;
        D_003E2C48.push = func_204350;
        D_003E2C48.locate = func_16BE78;
        D_003E2C48.reach = D_00257728;
        memset(D_003E2C60, 0, sizeof(D_003E2C60));
        D_003E2C60[0].minimum = -D_00278930.max_reverse;
        D_003E2C60[0].maximum = D_00278930.max_speed;
        D_003E2C60[0].unknown08 = (0.33333334f * STEP);
        D_003E2C60[0].unknown0C = 0.7165313f;
        D_003E2C60[1].minimum = -D_00278930.brake;
        D_003E2C60[1].maximum = D_00278930.acceleration;
        D_003E2C60[1].unknown08 = (0.33333334f * STEP);
        D_003E2C60[1].unknown0C = 0.7165313f;
        D_003E2C60[2].minimum = -D_00278930.turn;
        D_003E2C60[2].maximum = D_00278930.turn;
        D_003E2C60[2].unknown08 = (0.33333334f * STEP);
        D_003E2C60[2].unknown0C = 0.7165313f;
        D_003E2C60[3].minimum = -(0.011111112f * STEP * STEP);
        D_003E2C60[3].maximum = (0.011111112f * STEP * STEP);
        D_003E2C60[3].unknown08 = (0.33333334f * STEP);
        D_003E2C60[3].unknown0C = 0.7165313f;
    }
}
