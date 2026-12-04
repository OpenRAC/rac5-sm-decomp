/* USA boot 0x01E6A2F0. Isolated gnu-ee-trial-divpad/ps2eeas body 1676 bytes.
 * First differing word at +0x0.
 * Recover the type and lifetime of the temporary vector on the skyboard path and verify the
 * stock soft-double call lowering.
 */
/* SCUS_976.15 transition animation, keyframe interpolation and exhaust dispatch. */
typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { float x, y, z, w; } QUAT;
typedef struct { VEC4 rows[4]; } MATRIX4;
typedef struct {
    QUAT rotation;
    VEC3 position;
    unsigned int flags;
} TransitionKey;

struct RatchetShipExhaust_JointStorage;
struct ClankTransExhaust_JointStorage;
struct SkyboardTransExhaust_JointStorage;

extern float D_01EDE344;
extern unsigned char D_01EDE35C;
extern VEC3 D_01EF0360;
extern float D_01EF0370;
extern unsigned int D_01EF0378;
extern unsigned char D_01EF037C, D_01EF037E;
extern int D_01EF0380, D_01EF0384, D_01EF0388;
extern unsigned int D_01EF0394, D_01EF0398, D_01EF04D8;
extern struct RatchetShipExhaust_JointStorage D_01EF03A0, D_01F677F0;
extern struct ClankTransExhaust_JointStorage D_01EF0430, D_01F67880;
extern struct SkyboardTransExhaust_JointStorage D_01EF04E0, D_01F67910;
extern float D_01EF05E8, D_01EF05EC;
extern VEC3 D_01EF05F0;
extern VEC3 D_01F66C70, D_01F66EA0, D_01F66F00, D_01F66F10, D_01F66FD0;
extern float D_01F66EAC, D_01F66EB0;
extern MATRIX4 D_01F66F30;
extern unsigned char D_01F66FE0;
extern TransitionKey *D_01F677E8;
extern int transition_state, m_bDrawParticlesCountdown;
extern unsigned char g_bSkyboardInSpace;
extern float g_planetTextAlpha;

extern float sqrtf(float), sinf(float), fmodf(float, float);
extern double sin(double), fptodp(float), dpmul(double, double);
extern float dptofp(double);
extern unsigned int fptoui(float);
extern void VEC_MakeMat3x4FromYawPitch__FP7MATRIX4ff(float, float, float *);
extern QUAT *VFPU_Slerp__FP4QUATPC4QUATT1f(QUAT *, const QUAT *, const QUAT *, float);
extern MATRIX4 *VFPU_Quat_ConvertToMatrix__FP7MATRIX4PC4QUAT(MATRIX4 *, const QUAT *);
extern void MCPTRANS_InitState__Fb(int);
extern void MCPTRANS_UpdateStarStreaks__Fv(void);
extern void RatchetShipExhaust_EmitParticles__FiUiP31RatchetShipExhaust_JointStorageT2f(
    int, unsigned int, struct RatchetShipExhaust_JointStorage *,
    struct RatchetShipExhaust_JointStorage *, float);
extern void ClankTransExhaust_EmitParticles__FiUiP30ClankTransExhaust_JointStorageT2(
    int, unsigned int, struct ClankTransExhaust_JointStorage *, struct ClankTransExhaust_JointStorage *);
extern void SkyboardTransExhaust_EmitParticles__FiUiP33SkyboardTransExhaust_JointStorageT2(
    int, unsigned int, struct SkyboardTransExhaust_JointStorage *, struct SkyboardTransExhaust_JointStorage *);
extern void GCSPAR_StreckSetDragMotion__FRC4VEC3(const VEC3 *);
extern void func_1E6BF80(VEC3 *);

static __inline__ float inverse_length(const VEC3 *vector)
{
    float x = vector->x;
    float y = vector->y;
    float z = vector->z;
    return 1.0f / sqrtf(x * x + y * y + z * z);
}

void MCPTRANS_Animate__Ff(float dt)
{
    VEC3 direction = D_01F66FD0;
    float inverse = inverse_length(&direction);
    float speed;
    VEC3 displacement;

    direction.z *= inverse;
    direction.x *= inverse;
    direction.y *= inverse;
    if (direction.z > 0.7f && D_01EDE35C) {
        g_planetTextAlpha += dt * 200.0f;
        if (g_planetTextAlpha > 255.0f)
            g_planetTextAlpha = 255.0f;
    }
    inverse = inverse_length(&D_01F66F00);
    speed = -dt * 400.0f;
    displacement.x = speed * (inverse * D_01F66F00.x);
    displacement.y = speed * (inverse * D_01F66F00.y) + dt * 10.0f;
    displacement.z = speed * (inverse * D_01F66F00.z);
    D_01F66EA0.z = displacement.z + D_01F66EA0.z;
    D_01F66EA0.x = displacement.x + D_01F66EA0.x;
    D_01F66EA0.y = displacement.y + D_01F66EA0.y;

    if (transition_state == 2) {
        float yaw, pitch;
        D_01EF0370 += dt * 60.0f;
        if (D_01EF0370 > 300.0f)
            D_01EF0370 -= 200.0f;
        D_01EF05E8 += dt;
        D_01EF05EC += dt * 0.633f;
        yaw = sinf(D_01EF05E8) * 0.2f;
        pitch = dptofp(dpmul(sin(fptodp(D_01EF05EC)), (double)0.2f));
        VEC_MakeMat3x4FromYawPitch__FP7MATRIX4ff(yaw, pitch, &D_01F66F30.rows[0].x);
        D_01F66F00 = D_01EF0360;
        D_01F66F30.rows[3].w = 1.0f;
        D_01F66F30.rows[3].x = 0.0f;
        D_01F66F30.rows[3].y = 0.0f;
        D_01F66F30.rows[3].z = 0.0f;
        D_01F66FD0 = D_01F66F00;
    } else if (transition_state == 3) {
        D_01F66EB0 += dt * 0.0165f;
        D_01F66EAC += dt * 0.00825f;
    } else if (!D_01EF037C) {
        float step = fmodf(D_01EDE344, 0.5f) * 2.0f;
        unsigned int key_index = fptoui(D_01EDE344 + D_01EDE344);
        unsigned int next = key_index + 1;
        unsigned int previous = D_01EF0378;
        int interpolate = 1;

        while (previous <= next) {
            const TransitionKey *key = &D_01F677E8[previous];
            if (key->flags & 2) {
                interpolate = 0;
                if (D_01EDE35C)
                    D_01EF037C = 1;
                else
                    MCPTRANS_InitState__Fb(0);
                break;
            }
            ++previous;
            if (D_01EDE35C && !D_01EF037E && (key[15].flags & 2)) {
                D_01EF037E = 1;
                break;
            }
        }
        D_01EF0378 = next;
        if (interpolate) {
            const TransitionKey *from = &D_01F677E8[key_index];
            const TransitionKey *to = &D_01F677E8[next];
            float rest = 1.0f - step;
            QUAT rotation;
            D_01F66F00.x = from->position.x * rest + to->position.x * step + D_01F66F10.x;
            D_01F66F00.y = from->position.y * rest + to->position.y * step + D_01F66F10.y;
            D_01F66F00.z = from->position.z * rest + to->position.z * step + D_01F66F10.z;
            VFPU_Slerp__FP4QUATPC4QUATT1f(&rotation, &from->rotation, &to->rotation, step);
            VFPU_Quat_ConvertToMatrix__FP7MATRIX4PC4QUAT(&D_01F66F30, &rotation);
            D_01F66FE0 = D_01F677E8[key_index].flags & 1;
        }
    }

    if (m_bDrawParticlesCountdown) {
        --m_bDrawParticlesCountdown;
    } else if (transition_state == 1) {
        MCPTRANS_UpdateStarStreaks__Fv();
        ClankTransExhaust_EmitParticles__FiUiP30ClankTransExhaust_JointStorageT2(
            D_01EF0384, D_01EF0398, &D_01EF0430, &D_01F67880);
    } else if (transition_state == 0) {
        MCPTRANS_UpdateStarStreaks__Fv();
        RatchetShipExhaust_EmitParticles__FiUiP31RatchetShipExhaust_JointStorageT2f(
            D_01EF0380, D_01EF0394, &D_01EF03A0, &D_01F677F0, -100000.0f);
    } else if (transition_state == 2) {
        SkyboardTransExhaust_EmitParticles__FiUiP33SkyboardTransExhaust_JointStorageT2(
            D_01EF0388, D_01EF04D8, &D_01EF04E0, &D_01F67910);
        if (g_bSkyboardInSpace) {
            VEC3 position = D_01F66C70;
            GCSPAR_StreckSetDragMotion__FRC4VEC3(&D_01EF05F0);
            func_1E6BF80(&position);
        }
    }
}
