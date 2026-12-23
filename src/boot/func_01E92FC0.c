/* RAC5 role
 * Symbol: func_01E92FC0
 * Name: CalcSoundVolumeAndPan
 * Kind: descriptive
 * Subsystem: Sound / Positional sounds
 * Confidence: high
 * Behavior: Gives the volume and the pan angle of a sound record. A record
 *   with a position uses the nearest listener camera: the pan is the angle of
 *   the sound in the space of that camera in degrees from 0 to 359, and the
 *   volume falls with the square of the distance between two limits and is 0
 *   beyond the second. The distance is stored in the record. Without a
 *   position only the base volume counts. A null record gives volume 1024 and
 *   pan 0.
 * Evidence: SND_PlayPositionalSound__FP14SND_PositionalUi and func_1E92B40
 *   call it. VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3 and atan2f give the
 *   angle, sqrtf the distance and func_1E92E98 converts the volume. The array
 *   of two cameras in g_snd is inferred from the record size.
 * Scope: SCUS_976.15, BOOT 0x01E92FC0, one placement
 */

/* USA boot 0x01E92FC0, 792 bytes. */
typedef struct { float x, y, z; } VEC3;
typedef struct { float m[16]; } MATRIX4;
typedef struct {
    MATRIX4 inverse;
    VEC3 position;
    char pad[4];
} SoundCamera;
typedef struct {
    char pad[0x50];
    SoundCamera camera[2];
    unsigned int camera_count;
} SoundGlobals;
typedef struct SND_Positional {
    int state;
    void *sound;
    unsigned int result;
    char pad0c[4];
    struct SND_Positional **link;
    float field14;
    float field18;
    unsigned char field1c, field1d, field1e, field1f;
    unsigned char field20, field21, field22;
    char pad23;
    VEC3 position;
    float field30, field34, field38, field3c, field40, field44, field48;
    int field4c, field50;
    unsigned char field54;
    char pad55[3];
} SND_Positional;
extern SoundGlobals g_snd;
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *, const MATRIX4 *, const VEC3 *);
extern float atan2f(float, float);
extern float sqrtf(float);
extern float fabsf(float);
extern int func_1E92E98(float volume);

static inline float DistSq(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    return (x * x + y * y) + z * z;
}

void func_01E92FC0(SND_Positional *p, int *volumeOut, int *panOut)
{
    int pan = 0;
    int volume = 1024;

    if (p) {
        if (p->field20) {
            float distanceSquared = 100000.0f;
            const MATRIX4 *matrix = 0;

            if (g_snd.camera_count < 2) {
                const VEC3 *b = &g_snd.camera[0].position;
                const VEC3 *a = &p->position;
                float x = a->x - b->x;
                float y = a->y - b->y;
                float z = a->z - b->z;
                matrix = &g_snd.camera[0].inverse;
                distanceSquared = (x * x + y * y) + z * z;
            } else {
                float best = distanceSquared;
                unsigned int i;

                for (i = 0; i < g_snd.camera_count; i++) {
                    if (!matrix) {
                        matrix = &g_snd.camera[i].inverse;
                        best = DistSq(&p->position, &g_snd.camera[i].position);
                    } else {
                        float distance = DistSq(&p->position, &g_snd.camera[i].position);
                        if (distance < best) {
                            best = distance;
                            matrix = &g_snd.camera[i].inverse;
                        }
                    }
                }
                distanceSquared = best;
            }
            if (panOut) {
                VEC3 transformed;
                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&transformed, matrix, &p->position);
                if (fabsf(transformed.x) > 0.0001f || fabsf(transformed.z) > 0.0001f) {
                    float angle = -atan2f(transformed.x, transformed.z);

                    angle = angle * 180.0f / 3.1415927f;
                    pan = (int)angle;
                    if (pan < 0)
                        pan += 360;
                }
            }
            if (volumeOut) {
                float level = p->field14 * 0.8935546875f;
                float distance = sqrtf(distanceSquared);
                if (distance > p->field40) {
                    level = 0.0f;
                } else if (distance > p->field3c) {
                    float attenuation = (p->field40 - distance) / (p->field40 - p->field3c);
                    level *= attenuation * attenuation;
                }
                volume = func_1E92E98(level);
                p->field30 = distance;
                if (p->field34 < 0.0f)
                    p->field34 = distance;
            }
        } else {
            volume = func_1E92E98(p->field14);
        }
    }
    if (panOut)
        *panOut = pan;
    if (volumeOut)
        *volumeOut = volume;
}
