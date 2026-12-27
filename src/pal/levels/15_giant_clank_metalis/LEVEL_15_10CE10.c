/* RAC5 role
 * Symbol: func_10CE10
 * Name: __static_initialization_CannonBall
 * Kind: inferred
 * Subsystem: Giant Clank / Cannon ball
 * Confidence: medium
 * Behavior: Static initialiser of the cannon ball module, run only for the
 *   default priority 0xFFFF with the initialise flag. Sets an identity
 *   quaternion, three decay rates exp(-1/2), exp(-4/15) and exp(-1/2), the 512
 *   byte settings of the flight effects (two trails, a burst, a flash and a
 *   ring) and the 48 byte setup of the ball.
 * Evidence: Same frame as the accepted static initialisers LEVEL_17:16ADD0
 *   and LEVEL_17:15D950 with the 0xFFFF test. D_002EF6D0 is the turning rate
 *   used by the exact ball update LEVEL_15:10C9C0. The meaning of the single
 *   effect fields is inferred from the value ranges, sprite numbers and flag
 *   words only.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x10E098
 */

/* LEVEL_15.REL:0x10E098 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Quat;

typedef struct {
    float value;
} Rate;

/* Settings of one trail behind the ball. */
typedef struct {
    int count_00;
    float width_04;
    float start_08;
    float end_0C;
    float fade_10;
    float slow_14;
    unsigned int flags_18;
    int sprite_1C;
    float size_min_20;
    float size_max_24;
    float life_min_28;
    float life_max_2C;
    float speed_min_30;
    float speed_max_34;
    float gravity_38;
    float drag_3C;
    float spin_min_40;
    float spin_max_44;
    unsigned int color_min_48;
    unsigned int color_max_4C;
    int rate_50;
    int blend_54;
    char pad_58[0x64];
} Trail;

typedef struct {
    void *model_000;
    Trail trails_004[2];
    char pad_17C[4];
    int burst_sprite_180;
    unsigned int burst_flags_184;
    float burst_width_188;
    float burst_size_18C;
    float burst_gravity_190;
    float burst_speed_194;
    int burst_min_198;
    int burst_max_19C;
    float cone_min_1A0;
    float cone_max_1A4;
    float turn_min_1A8;
    float turn_max_1AC;
    float spin_1B0;
    float life_1B4;
    float grow_1B8;
    float alpha_1BC;
    unsigned int color_1C0;
    float step_min_1C4;
    float step_max_1C8;
    int flash_sprite_1CC;
    unsigned int flash_flags_1D0;
    float flash_size_1D4;
    float flash_alpha_1D8;
    int ring_sprite_1DC;
    unsigned int ring_flags_1E0;
    float ring_size_1E4;
    float ring_alpha_1E8;
    char pad_1EC[0x14];
} FlightEffect;

typedef struct {
    int field_00;
    float field_04;
    float field_08;
    float field_0C;
    float field_10;
    float field_14;
    void *field_18;
    int field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
} BallSetup;

extern Quat D_002EF6C0;
extern Rate D_002EF6D0;
extern Rate D_002EF6D4;
extern Rate D_002EF6D8;
extern FlightEffect D_002EF6E0;
extern BallSetup D_002EF8E0;
extern char D_0016FF20[];
extern char D_0015DE08[];
extern int D_00170E78;

extern float expf(float x);
extern float powf(float x, float y);
extern void *memset(void *p, int c, unsigned int n);

static __inline__ void SetIdentity(Quat *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

void func_10CE10(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        SetIdentity(&D_002EF6C0);
        D_002EF6D0 = (Rate){expf(-(0.5f * STEP))};
        D_002EF6D4 = (Rate){expf(-0.32f)};
        D_002EF6D8 = (Rate){expf(-(0.5f * STEP))};
        D_002EF6E0 = (FlightEffect){
            model_000: D_0016FF20,
            trails_004: {
                {
                    count_00: 4,
                    width_04: 0.9f,
                    start_08: 0.2f,
                    end_0C: 0.3f,
                    fade_10: 0.95f,
                    slow_14: 0.97f,
                    flags_18: 0x87FF1041,
                    sprite_1C: 0xB5,
                    size_min_20: 2.5f,
                    size_max_24: 3.5f,
                    life_min_28: (18.0f / STEP),
                    life_max_2C: (20.0f / STEP),
                    speed_min_30: (0.177f * STEP),
                    speed_max_34: 0.22919999f,
                    gravity_38: -(0.01f * STEP * STEP),
                    drag_3C: powf(1.0f, (30.0f * (1.0f / 25))),
                    spin_min_40: 5.0f,
                    spin_max_44: 10.0f,
                    color_min_48: 0xFFFF0000,
                    color_max_4C: 0xFFFF7000,
                    rate_50: 2,
                    blend_54: 2
                },
                {
                    width_04: 1.8f,
                    end_0C: 0.1f,
                    fade_10: 0.85f,
                    slow_14: 0.95f,
                    flags_18: 0x87FF1041,
                    sprite_1C: 0xA9,
                    size_min_20: 0.9f,
                    size_max_24: 1.3f,
                    life_min_28: 25.0f,
                    life_max_2C: 37.5f,
                    speed_min_30: 0.33599997f,
                    speed_max_34: (0.3f * STEP),
                    gravity_38: 0.0648f,
                    drag_3C: powf(0.99f, (30.0f * (1.0f / 25))),
                    spin_min_40: (2.0f / STEP),
                    spin_max_44: (4.0f / STEP),
                    color_min_48: 0xFFFFFFFF,
                    color_max_4C: 0xFFFF8040,
                    rate_50: 1,
                    blend_54: 1
                }
            },
            burst_sprite_180: 0xB4,
            burst_flags_184: 0x87FF0041,
            burst_width_188: 0.75f,
            burst_size_18C: 8.0f,
            burst_gravity_190: -0.06f,
            burst_speed_194: 5.0f,
            burst_min_198: 6,
            burst_max_19C: 25,
            cone_min_1A0: 0.39269909262657166f,
            cone_max_1A4: 1.5707963705062866f,
            turn_min_1A8: 5.0f,
            turn_max_1AC: (10.0f / STEP),
            spin_1B0: 31.415925979614258f,
            life_1B4: 5.0f,
            grow_1B8: (2.0f * STEP),
            alpha_1BC: (30.0f * (1.0f / 25)),
            color_1C0: 0xFFFFFFFF,
            step_min_1C4: (0.005f * STEP),
            step_max_1C8: (0.02f * STEP),
            flash_sprite_1CC: 0x74,
            flash_flags_1D0: 0x87FF0041,
            flash_size_1D4: 2.0f,
            flash_alpha_1D8: 1.0f,
            ring_sprite_1DC: 0xBA,
            ring_flags_1E0: 0x87FF0041,
            ring_size_1E4: 2.0f,
            ring_alpha_1E8: 1.0f
        };
        memset(&D_002EF8E0, 0, sizeof(D_002EF8E0));
        D_002EF8E0.field_04 = 7.5833335f;
        D_002EF8E0.field_08 = 1.75f;
        D_002EF8E0.field_0C = (6.1f / STEP);
        D_002EF8E0.field_10 = 0.9f;
        D_002EF8E0.field_14 = 1.1f;
        D_002EF8E0.field_18 = D_0015DE08;
        D_002EF8E0.field_1C = D_00170E78;
        D_002EF8E0.field_20 = 1.0f;
        D_002EF8E0.field_24 = 0.5f;
        D_002EF8E0.field_28 = 50.0f;
        D_002EF8E0.field_2C = 200.0f;
    }
}
