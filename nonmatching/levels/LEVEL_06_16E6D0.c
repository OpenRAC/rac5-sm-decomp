/* USA LEVEL_06.REL:0x16E6D0. Updates HeavyTorsoShrapnel and creates
 * additional particles along its path and around its position.
 * Measured divpad at 960 of 972 bytes, with 165 differing words from +0x4.
 * Revisit the timer and normalization paths after confirming the LEVEL_19 tail.
 */
typedef struct {
    float radius_00;
    float threshold_04;
} MotionConfig;

typedef struct {
    int min_count_00;
    int max_count_04;
    float min_angle_08;
    float max_angle_0C;
} SpawnConfig;

typedef struct TrailConfig TrailConfig;

typedef struct {
    float velocity_00[3];
    char pad_0C[0x18];
    float trail_time_24;
    float burst_time_28;
} Motion;

typedef struct {
    char pad_00[0x30];
    float pos_30[4];
    char pad_40[5];
    unsigned char mode_45;
    char pad_46[0x12];
    Motion *motion_58;
    char pad_5C[0x14];
    float life_70;
} Shrapnel;

extern MotionConfig D_002100B0;
extern SpawnConfig D_002100F8;
extern TrailConfig D_00382C78;
extern void func_0E89F0(unsigned int index, float *pos);
extern int func_1BBF08(Shrapnel *obj, Motion *motion, MotionConfig *config, float scale);
extern void func_0DA930(float *pos, float *direction, TrailConfig *config, float *time);
extern void func_0D7298(float *pos, float *direction, SpawnConfig *config, void *attachment);
extern void func_0D7128(float *pos, SpawnConfig *config, void *attachment);
extern int rand(void);
extern float sqrtf(float);
extern float cosf(float);

static __inline__ int Normalize(float *out, const float *in)
{
    float length2 = in[0] * in[0] + in[1] * in[1] + in[2] * in[2];
    float s;

    if (length2 < 2.3841858e-7f) {
        return 0;
    }
    s = 1.0f / sqrtf(length2);
    out[0] = s * in[0];
    out[1] = s * in[1];
    out[2] = s * in[2];
    return 1;
}

void func_16E6D0(Shrapnel *object, float step)
{
    Motion *motion = object->motion_58;
    MotionConfig *config = &D_002100B0;
    float direction[3];
    float azimuth;
    float cosine;
    float sine;
    float horizontal;
    float distance;

    func_1BBF08(object, motion, config, 1.0f);
    if (motion->burst_time_28 != -1.0f) {
        motion->burst_time_28 -= 0.033333335f;
        if (motion->burst_time_28 <= 0.0f) {
            func_0E89F0(0, object->pos_30);
            motion->burst_time_28 = -1.0f;
        }
    }
    if (object->mode_45 == 0) {
        if (Normalize(direction, motion->velocity_00)) {
            func_0DA930(object->pos_30, direction, &D_00382C78, &motion->trail_time_24);
            if ((float)rand() * 0x1p-31f <= 0.16666667f) {
                direction[0] = -direction[0];
                direction[1] = -direction[1];
                direction[2] = -direction[2];
                func_0D7298(object->pos_30, direction, &D_002100F8, 0);
            }
        }
    } else if (config->threshold_04 <= object->life_70 &&
               (float)rand() * 0x1p-31f <= 0.008333334f) {
        direction[2] = (float)rand() * 0x1p-30f - 1.0f;
        azimuth = (float)rand() * 2.92583624E-09f - 3.1415927f;
        cosine = cosf(azimuth);
        sine = sqrtf(1.0f - cosine * cosine);
        if (azimuth < 0.0f) {
            sine = -sine;
        }
        horizontal = sqrtf(1.0f - direction[2] * direction[2]);
        direction[0] = cosine * horizontal;
        direction[1] = sine * horizontal;
        distance = config->radius_00;
        distance *= (float)rand() * 0x1p-31f;
        direction[0] = object->pos_30[0] + direction[0] * distance;
        direction[1] = object->pos_30[1] + direction[1] * distance;
        direction[2] = object->pos_30[2] + direction[2] * distance;
        func_0D7128(direction, &D_002100F8, 0);
    }
}
