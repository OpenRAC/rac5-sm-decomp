/* RAC5 role
 * Symbol: func_136A88
 * Name: UpdateShipSteering
 * Kind: descriptive
 * Subsystem: Giant Clank / Flying ship
 * Confidence: medium
 * Behavior: Scales the two stick values, builds per-axis limits and
 *   thresholds from constant tables and lets func_1368F8 compute the next
 *   input point and its velocity. Moves two tilt angles toward 0.3 times the
 *   stick with a time-step spring, sets the volume and pitch of the attached
 *   sound from the size of the tilt, and passes the new point to the routine
 *   that rebuilds the ship's transform.
 * Evidence: func_135DE8 rebuilds a transform of D_002F4F88 from the supplied
 *   point, and D_002F4F80 multiplies every velocity term like a frame time.
 *   The names stick, volume and pitch come from how the fields at 0x128,
 *   0x12C, 0x14 and 0x18 are used; the setter of the stick values was not
 *   traced.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x138180
 */

/* LEVEL_15.REL:0x138180 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float pos_00;
    float vel_04;
    float target_08;
} Spring;

typedef struct {
    Vec3 vel_00;
    Spring tilt_x_0C;
    Spring tilt_y_18;
} Motion;

typedef struct {
    char pad_00[0x14];
    float volume_14;
    float pitch_18;
} Sound;

typedef struct {
    char pad_00[0x34];
    Sound *sound_34;
    char pad_38[0x4C];
    Vec3 point_84;
    char pad_90[0x6C];
    Motion motion_FC;
    char pad_120[8];
    float stick_x_128;
    float stick_y_12C;
    float scale_130;
    float gain_134;
} Ship;

typedef struct {
    char pad_00[0x4405C];
    float f_4405C;
} World;

extern Ship D_002F4F88;
extern World D_002A8B58;
extern float D_002F4F80;
extern const Vec3 D_00171B30;
extern const Vec3 D_00171B40;
extern const Vec3 D_00171B50;
extern const Vec3 D_00171B60;
extern const Vec3 D_00171B70;
extern float D_0015D5D0;
extern float D_0015D5F0;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_1368F8(Vec3 *value, Vec3 *change, Vec3 *base, const Vec3 *delta, const Vec3 *threshold, const Vec3 *width, const Vec3 *limit, const Vec3 *low, const Vec3 *high);
extern void func_135DE8(Vec3 *point);

static __inline__ void StepSpring(float *pos, float *vel, float target, float dt)
{
    float d = *pos - target;
    float v = (*vel + d * (0.33333334f * STEP)) * dt;
    float p = v + d * dt;

    *pos = p + target;
    *vel = v - p * (0.33333334f * STEP);
}

static __inline__ void SetVolume(Sound *s, float v)
{
    if (s != 0) {
        s->volume_14 = D_0015D5F0 * v;
    }
}

static __inline__ void SetPitch(Sound *s, float v)
{
    if (s != 0) {
        s->pitch_18 = D_0015D5D0 * v;
    }
}

void func_136A88(void)
{
    Vec3 limit;
    Vec3 threshold;
    Vec3 point;
    float x;
    float y;
    float k;
    float m;
    float vol;
    float pitch;
    Motion *mo = &D_002F4F88.motion_FC;

    x = D_002F4F88.stick_x_128;
    y = D_002F4F88.stick_y_12C;
    k = D_002F4F88.scale_130 * D_002F4F88.gain_134;
    x = x * k;
    y = y * k;
    D_002A8B58.f_4405C = 3.0f;
    limit.x = D_00171B70.x * fabsf(x);
    limit.y = D_00171B70.y * fabsf(y);
    limit.z = D_00171B70.z;
    threshold.x = D_00171B60.x * x;
    threshold.y = D_00171B60.y * y;
    threshold.z = 0.0f;
    func_1368F8(&point, &mo->vel_00, &D_002F4F88.point_84, &mo->vel_00, &threshold, &D_00171B50, &limit, &D_00171B30, &D_00171B40);
    D_002F4F88.motion_FC.tilt_x_0C.target_08 = x * 0.3f;
    D_002F4F88.motion_FC.tilt_y_18.target_08 = y * 0.3f;
    StepSpring(&D_002F4F88.motion_FC.tilt_x_0C.pos_00, &D_002F4F88.motion_FC.tilt_x_0C.vel_04, mo->tilt_x_0C.target_08, D_002F4F80);
    StepSpring(&D_002F4F88.motion_FC.tilt_y_18.pos_00, &D_002F4F88.motion_FC.tilt_y_18.vel_04, mo->tilt_y_18.target_08, D_002F4F80);
    m = sqrtf(D_002F4F88.motion_FC.tilt_x_0C.pos_00 * D_002F4F88.motion_FC.tilt_x_0C.pos_00 + D_002F4F88.motion_FC.tilt_y_18.pos_00 * D_002F4F88.motion_FC.tilt_y_18.pos_00) * 3.3333333f;
    pitch = m * 0.3f + 0.5f;
    vol = m * 0.2f + 0.2f;
    SetVolume(D_002F4F88.sound_34, vol);
    SetPitch(D_002F4F88.sound_34, pitch);
    func_135DE8(&point);
}
