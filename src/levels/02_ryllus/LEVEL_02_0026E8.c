/* RAC5 role
 * Symbol: func_0026E8
 * Name: ResetCamera
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: high
 * Behavior: Resets the camera record: clears and sets its state flags,
 *   rebuilds the camera axes from the world up vector, snaps every smoothed
 *   angle, distance and point to its target, recomputes the boom length from
 *   distance and height, and derives the look-at point and view direction. All
 *   shake values and counters are set to zero.
 * Evidence: The accepted camera manager reset at 0x2C50 calls it last. The
 *   record is the one at D_00203ED4, whose angle and distance tracks are reset
 *   by func_001920 and combined by func_002318 and func_0025C8. The names of
 *   the individual springs and shake fields are inferred from how they are
 *   copied.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0026E8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0026E8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float value_00;
    int step_04;
    float target_08;
    int count_0C;
    int mode_10;
} Track;

typedef struct {
    float value_00;
    float speed_04;
    float target_08;
} Spring;

typedef struct {
    Vec3 value_00;
    float time_0C;
    Vec3 target_10;
} Point;

typedef struct {
    Vec3 current_00;
    Vec3 next_0C;
    Vec3 previous_18;
    float blend_24;
    int count_28;
} History;

typedef struct {
    char pad_000[0x40];
    unsigned long flag0_040 : 4;
    unsigned long flag4_040 : 1;
    unsigned long flag5_040 : 1;
    unsigned long flag6_040 : 1;
    unsigned long flag7_040 : 1;
    unsigned long flag8_040 : 1;
    unsigned long flag9_040 : 1;
    unsigned long flag10_040 : 7;
    unsigned long flag17_040 : 1;
    Vec3 worldUp_044;
    float roll_050;
    Vec3 right_054;
    Vec3 up_060;
    Vec3 forward_06C;
    Track distance_078;
    Track height_08C;
    Track yaw_0A0;
    Track pitch_0B4;
    char pad_0C8[4];
    float length_0CC;
    float baseLength_0D0;
    float inverse_0D4;
    float timer_0D8;
    float speed_0DC;
    char pad_0E0[4];
    float timer_0E4;
    char pad_0E8[0x24];
    Point focus_10C;
    Spring yaw_128;
    Spring pitch_134;
    Spring length_140;
    float yaw_14C;
    char pad_150[8];
    Spring offset_158;
    char pad_164[8];
    History history_16C;
    Vec3 last_198;
    Vec3 normal_1A4;
    char pad_1B0[0x34];
    Track tilt_1E4;
    Spring tilt_1F8;
    Spring spring_204;
    Spring spring_210;
    Spring yaw_21C;
    Spring spring_228;
    Point look_234;
    char pad_250[0x14];
    float shake_264;
    float shake_268;
    float shake_26C;
    float shake_270;
    char pad_274[0x14];
    float shake_288;
    float shake_28C;
    char pad_290[0x1C];
    float shake_2AC;
    float shake_2B0;
    char pad_2B4[0x3C];
    Point blend_2F0;
    Spring yaw_30C;
    Spring pitch_318;
    Spring length_324;
    Spring spring_330;
    char pad_33C[0x18];
    float yaw_354;
    float pitch_358;
    Vec3 view_35C;
    Vec3 up_368;
    char pad_374[0x12C];
    Spring spring_4A0;
    char pad_4AC[0x1804];
    int count_1CB0;
    int count_1CB4;
} Camera;

extern Camera *D_00203ED4[];
extern Vec3 D_0022CDD8;
extern Vec3 D_0022CDF8;

extern float sqrtf(float x);
extern void func_12DB00(Vec3 *forward, Vec3 *right, Vec3 *up, Vec3 *a, Vec3 *b);
extern void func_001920(Track *t);
extern void func_0018C0(History *h);
extern void func_002318(float *yaw, float *pitch, float *length, float a, float b, float c, float d);
extern void func_0025C8(Vec3 *eye, Vec3 *view, Vec3 *look, float yaw, float pitch, float length);

static __inline__ void Copy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void AddScaled(Vec3 *d, Vec3 *a, Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void SetSpring(Spring *s, float v)
{
    s->target_08 = v;
    s->value_00 = v;
    s->speed_04 = 0.0f;
}

static __inline__ void SnapSpring(Spring *s)
{
    s->value_00 = s->target_08;
    s->speed_04 = 0.0f;
}

static __inline__ void SnapPoint(Point *p)
{
    p->value_00 = p->target_10;
    p->time_0C = 0.0f;
}

static __inline__ void MovePoint(Point *p, Vec3 *v)
{
    p->target_10 = *v;
    SnapPoint(p);
}

static __inline__ void SetPoint(Point *p, Vec3 *v)
{
    Copy(&p->target_10, v);
    Copy(&p->value_00, v);
    p->time_0C = 0.0f;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Square(float x)
{
    return x * x;
}

static __inline__ void SetUp(Camera *c, Vec3 *up)
{
    func_12DB00(&c->right_054, &c->forward_06C, up, &c->forward_06C, &c->right_054);
    Copy(&c->up_060, up);
}

static __inline__ void InitSpring(Spring *s, float value, float target)
{
    s->value_00 = value;
    s->speed_04 = 0.0f;
    s->target_08 = target;
}

void func_0026E8(void)
{
    Vec3 look;
    Vec3 eye;
    float height;
    float length;

    D_00203ED4[0]->flag4_040 = 0;
    D_00203ED4[0]->flag5_040 = 0;
    D_00203ED4[0]->flag7_040 = 1;
    D_00203ED4[0]->flag8_040 = 0;
    D_00203ED4[0]->flag9_040 = 1;
    D_00203ED4[0]->flag17_040 = 0;
    Copy(&D_00203ED4[0]->up_060, &D_00203ED4[0]->worldUp_044);
    SetUp(D_00203ED4[0], &D_00203ED4[0]->up_060);
    D_00203ED4[0]->roll_050 = 0.0f;
    func_001920(&D_00203ED4[0]->yaw_0A0);
    func_001920(&D_00203ED4[0]->pitch_0B4);
    func_001920(&D_00203ED4[0]->distance_078);
    func_001920(&D_00203ED4[0]->height_08C);
    height = Square(D_00203ED4[0]->height_08C.value_00 - 0.3f);
    length = Sqrt(Square(D_00203ED4[0]->distance_078.value_00) + height);
    D_00203ED4[0]->length_0CC = length;
    length = Sqrt(Square(D_00203ED4[0]->distance_078.value_00) + height);
    D_00203ED4[0]->baseLength_0D0 = length;
    D_00203ED4[0]->inverse_0D4 = 1.0f / D_00203ED4[0]->baseLength_0D0;
    D_00203ED4[0]->timer_0E4 = 0.0f;
    D_00203ED4[0]->yaw_14C = D_00203ED4[0]->yaw_0A0.value_00;
    D_00203ED4[0]->timer_0D8 = 0.0f;
    D_00203ED4[0]->speed_0DC = 15.0f;
    Copy(&D_00203ED4[0]->focus_10C.target_10, &D_00203ED4[0]->history_16C.previous_18);
    SnapPoint(&D_00203ED4[0]->focus_10C);
    func_002318(&D_00203ED4[0]->yaw_128.target_08, &D_00203ED4[0]->pitch_134.target_08, &D_00203ED4[0]->length_140.target_08, D_00203ED4[0]->yaw_0A0.target_08, D_00203ED4[0]->pitch_0B4.target_08, D_00203ED4[0]->distance_078.target_08, D_00203ED4[0]->height_08C.target_08);
    SnapSpring(&D_00203ED4[0]->yaw_128);
    SnapSpring(&D_00203ED4[0]->pitch_134);
    SnapSpring(&D_00203ED4[0]->length_140);
    SetSpring(&D_00203ED4[0]->offset_158, 0.0f);
    func_0018C0(&D_00203ED4[0]->history_16C);
    D_00203ED4[0]->last_198 = D_00203ED4[0]->history_16C.current_00;
    Copy(&D_00203ED4[0]->normal_1A4, &D_0022CDF8);
    func_001920(&D_00203ED4[0]->tilt_1E4);
    SetSpring(&D_00203ED4[0]->spring_204, 0.0f);
    SetSpring(&D_00203ED4[0]->tilt_1F8, D_00203ED4[0]->tilt_1E4.value_00);
    SetSpring(&D_00203ED4[0]->spring_210, 0.0f);
    SetSpring(&D_00203ED4[0]->yaw_21C, D_00203ED4[0]->yaw_128.target_08);
    SetSpring(&D_00203ED4[0]->spring_228, 0.0f);
    AddScaled(&look, &D_00203ED4[0]->history_16C.current_00, &D_00203ED4[0]->up_060, 0.3f);
    MovePoint(&D_00203ED4[0]->look_234, &look);
    D_00203ED4[0]->shake_264 = 0.0f;
    D_00203ED4[0]->shake_268 = 0.0f;
    D_00203ED4[0]->shake_26C = 0.0f;
    D_00203ED4[0]->shake_270 = 0.0f;
    D_00203ED4[0]->shake_288 = 0.0f;
    D_00203ED4[0]->shake_28C = 0.0f;
    D_00203ED4[0]->shake_2AC = 0.0f;
    D_00203ED4[0]->shake_2B0 = 0.0f;
    SetPoint(&D_00203ED4[0]->blend_2F0, &D_00203ED4[0]->focus_10C.value_00);
    SetSpring(&D_00203ED4[0]->yaw_30C, D_00203ED4[0]->yaw_128.value_00);
    SetSpring(&D_00203ED4[0]->pitch_318, D_00203ED4[0]->pitch_134.value_00);
    SetSpring(&D_00203ED4[0]->length_324, D_00203ED4[0]->length_140.value_00);
    InitSpring(&D_00203ED4[0]->spring_330, 0.0f, 0.0f);
    D_00203ED4[0]->yaw_354 = D_00203ED4[0]->yaw_0A0.value_00;
    D_00203ED4[0]->pitch_358 = D_00203ED4[0]->pitch_0B4.value_00;
    D_00203ED4[0]->count_1CB0 = 0;
    D_00203ED4[0]->count_1CB4 = 0;
    SnapSpring(&D_00203ED4[0]->spring_4A0);
    func_0025C8(&eye, &D_00203ED4[0]->view_35C, &look, D_00203ED4[0]->yaw_0A0.value_00, D_00203ED4[0]->pitch_0B4.value_00, D_00203ED4[0]->length_0CC);
    D_00203ED4[0]->up_368 = D_0022CDD8;
}
