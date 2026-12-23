/* RAC5 role
 * Symbol: MCPTRANS_Animate__Ff
 * Name: MCPTRANS_Animate
 * Kind: recovered
 * Subsystem: Memory card screen / Transitions
 * Confidence: high
 * Behavior: Advances the level transition by the given time step. It fades
 *   the planet name in when the camera looks far enough forward, moves the
 *   particle origin against the flight direction, and then depends on the
 *   transition state: state 2 sways the model with two sine angles, state 3
 *   only adds to two timers, and the others interpolate position and rotation
 *   between two keys of the current path and restart or finish the transition
 *   at its last key. At the end it updates the star streaks and emits the
 *   exhaust particles of the model shown, or counts down the frames until
 *   particles may be drawn.
 * Evidence: The boot symbol table names this address, mcptrans_textState,
 *   g_planetTextAlpha, m_bDrawParticlesCountdown and the callees
 *   MCPTRANS_InitState__Fb, MCPTRANS_UpdateStarStreaks__Fv and the three
 *   exhaust emitters. VFPU_Slerp__FP4QUATPC4QUATT1f receives the rotations of
 *   two keys. The meaning of the key flags 1 and 2 is read from their use;
 *   func_01E6BF80 has no symbol.
 * Scope: SCUS_976.15, BOOT 0x01E6A2F0, one placement
 */

/* USA boot 0x01E6A2F0, 1780 bytes. */
/* The float array gives the components by index. */
struct VEC3 {
    union {
        struct {
            float x, y, z;
        };
        float v[3];
    };
};

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    float x, y, z, w;
} QUAT;

typedef struct {
    VEC4 rows[4];
} MATRIX4;

typedef struct {
    QUAT rotation;
    VEC3 position;
    unsigned int flags;
} TransitionKey;

typedef struct RatchetShipExhaust_JointStorage RatchetShipExhaust_JointStorage;
typedef struct ClankTransExhaust_JointStorage ClankTransExhaust_JointStorage;
typedef struct SkyboardTransExhaust_JointStorage SkyboardTransExhaust_JointStorage;

extern "C" {
extern float D_01EDE344;
extern unsigned char D_01EDE35C;
extern VEC3 D_01EF0360;
extern float D_01EF0370;
extern unsigned int D_01EF0378;
extern unsigned char D_01EF037C;
extern unsigned char D_01EF037E;
extern int D_01EF0380;
extern int D_01EF0384;
extern int D_01EF0388;
extern int m_bDrawParticlesCountdown;
extern unsigned int D_01EF0394;
extern unsigned int D_01EF0398;
extern RatchetShipExhaust_JointStorage D_01EF03A0;
extern ClankTransExhaust_JointStorage D_01EF0430;
extern unsigned int D_01EF04D8;
extern SkyboardTransExhaust_JointStorage D_01EF04E0;
extern unsigned char g_bSkyboardInSpace;
extern float g_planetTextAlpha;
extern float D_01EF05E8;
extern float D_01EF05EC;
extern VEC3 D_01EF05F0;
extern int mcptrans_textState;
extern MATRIX4 D_01F66C40;
extern VEC3 D_01F66EA0;
extern float D_01F66EAC;
extern float D_01F66EB0;
extern VEC3 D_01F66F00;
extern VEC3 D_01F66F10;
extern MATRIX4 D_01F66F30;
extern VEC3 D_01F66FD0;
extern unsigned char D_01F66FE0;
extern TransitionKey *D_01F677E8;
extern RatchetShipExhaust_JointStorage D_01F677F0;
extern ClankTransExhaust_JointStorage D_01F67880;
extern SkyboardTransExhaust_JointStorage D_01F67910;

extern float sqrtf(float x);
extern float sinf(float x);
extern float fmodf(float x, float y);
extern double sin(double x);
extern void VEC_MakeMat3x4FromYawPitch__FP7MATRIX4ff(MATRIX4 *out, float yaw, float pitch);
extern QUAT *VFPU_Slerp__FP4QUATPC4QUATT1f(QUAT *out, const QUAT *a, const QUAT *b, float t);
extern MATRIX4 *VFPU_Quat_ConvertToMatrix__FP7MATRIX4PC4QUAT(MATRIX4 *out, const QUAT *q);
extern void MCPTRANS_InitState__Fb(int keep_particles);
extern void MCPTRANS_UpdateStarStreaks__Fv(void);
extern void RatchetShipExhaust_EmitParticles__FiUiP31RatchetShipExhaust_JointStorageT2f(
    int system, unsigned int count, RatchetShipExhaust_JointStorage *joints,
    RatchetShipExhaust_JointStorage *previous, float limit);
extern void ClankTransExhaust_EmitParticles__FiUiP30ClankTransExhaust_JointStorageT2(
    int system, unsigned int count, ClankTransExhaust_JointStorage *joints,
    ClankTransExhaust_JointStorage *previous);
extern void SkyboardTransExhaust_EmitParticles__FiUiP33SkyboardTransExhaust_JointStorageT2(
    int system, unsigned int count, SkyboardTransExhaust_JointStorage *joints,
    SkyboardTransExhaust_JointStorage *previous);
extern void GCSPAR_StreckSetDragMotion__FRC4VEC3(const VEC3 *motion);
extern void func_01E6BF80(const VEC3 *position);

}

static inline float Length(const VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    return sqrtf(square);
}

static inline void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static inline void Normalize(VEC3 *out, const VEC3 *v)
{
    float length = Length(v);
    float inverse = 1.0f / length;

    Scale(out, v, inverse);
}

static inline void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Lerp(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    float s = 1.0f - t;

    out->x = a->x * s + b->x * t;
    out->y = a->y * s + b->y * t;
    out->z = a->z * s + b->z * t;
}

static inline void SetOrigin(VEC4 *out)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    out->w = 1.0f;
}

extern "C" void MCPTRANS_Animate__Ff(float dt)
{
    VEC3 view = D_01F66FD0;
    VEC3 step;
    VEC3 direction;

    Normalize(&view, &view);
    if (view.z > 0.7f && D_01EDE35C) {
        g_planetTextAlpha += dt * 200.0f;
        if (g_planetTextAlpha > 255.0f)
            g_planetTextAlpha = 255.0f;
    }
    Normalize(&direction, &D_01F66F00);
    Scale(&step, &direction, -dt * 400.0f);
    step.y += dt * 10.0f;
    Add(&D_01F66EA0, &step, &D_01F66EA0);

    if (mcptrans_textState == 2) {
        float yaw;
        float pitch;

        D_01EF0370 += dt * 60.0f;
        if (D_01EF0370 > 300.0f)
            D_01EF0370 -= 200.0f;
        D_01EF05E8 += dt;
        D_01EF05EC += dt * 0.633f;
        yaw = sinf(D_01EF05E8) * 0.2f;
        pitch = sin(D_01EF05EC) * 0.2f;
        VEC_MakeMat3x4FromYawPitch__FP7MATRIX4ff(&D_01F66F30, yaw, pitch);
        D_01F66F00 = D_01EF0360;
        SetOrigin(&D_01F66F30.rows[3]);
        D_01F66FD0 = D_01F66F00;
    } else if (mcptrans_textState == 3) {
        D_01F66EB0 += dt * 0.0165f;
        D_01F66EAC += dt * 0.00825f;
    } else if (!D_01EF037C) {
        float t = fmodf(D_01EDE344, 0.5f) * 2.0f;
        unsigned int current = D_01EDE344 * 2.0f;
        unsigned int next = current + 1;
        unsigned int i;
        int interpolate = 1;
        int landing;

        for (i = D_01EF0378; i <= next; i++) {
            if (D_01F677E8[i].flags & 2) {
                interpolate = 0;
                if (D_01EDE35C)
                    D_01EF037C = 1;
                else
                    MCPTRANS_InitState__Fb(0);
                break;
            }
            if (D_01EDE35C && !D_01EF037E && (D_01F677E8[i + 15].flags & 2)) {
                D_01EF037E = 1;
                break;
            }
        }
        D_01EF0378 = next;
        if (interpolate) {
            QUAT rotation;
            unsigned int hidden;

            Lerp(&D_01F66F00, &D_01F677E8[current].position, &D_01F677E8[next].position, t);
            Add(&D_01F66F00, &D_01F66F00, &D_01F66F10);
            VFPU_Slerp__FP4QUATPC4QUATT1f(&rotation, &D_01F677E8[current].rotation, &D_01F677E8[next].rotation, t);
            VFPU_Quat_ConvertToMatrix__FP7MATRIX4PC4QUAT(&D_01F66F30, &rotation);
            hidden = D_01F677E8[current].flags & 1;
            D_01F66FE0 = hidden;
        }
    }

    if (m_bDrawParticlesCountdown == 0) {
        switch (mcptrans_textState) {
        case 0:
            MCPTRANS_UpdateStarStreaks__Fv();
            RatchetShipExhaust_EmitParticles__FiUiP31RatchetShipExhaust_JointStorageT2f(
                D_01EF0380, D_01EF0394, &D_01EF03A0, &D_01F677F0, -100000.0f);
            break;
        case 1:
            MCPTRANS_UpdateStarStreaks__Fv();
            ClankTransExhaust_EmitParticles__FiUiP30ClankTransExhaust_JointStorageT2(
                D_01EF0384, D_01EF0398, &D_01EF0430, &D_01F67880);
            break;
        case 2:
            SkyboardTransExhaust_EmitParticles__FiUiP33SkyboardTransExhaust_JointStorageT2(
                D_01EF0388, D_01EF04D8, &D_01EF04E0, &D_01F67910);
            if (g_bSkyboardInSpace) {
                VEC3 position = {{{ D_01F66C40.rows[3].x, D_01F66C40.rows[3].y,
                                    D_01F66C40.rows[3].z }}};

                GCSPAR_StreckSetDragMotion__FRC4VEC3(&D_01EF05F0);
                func_01E6BF80(&position);
            }
            break;
        }
    } else {
        m_bDrawParticlesCountdown--;
    }
}
