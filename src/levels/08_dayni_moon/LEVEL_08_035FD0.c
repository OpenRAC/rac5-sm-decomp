/* RAC5 role
 * Symbol: func_035FD0
 * Name: TurnMatrixBySpring
 * Kind: descriptive
 * Subsystem: Animation / Spring motion
 * Confidence: high
 * Behavior: Moves an angle toward a target with a damped spring and rotates
 *   a matrix by the result. The step runs once per elapsed frame at 60 frames
 *   per second, two times at most, and each step limits the rate to plus or
 *   minus the configured maximum. The matrix is multiplied by a rotation of
 *   minus the angle times the scale of the configuration. Returns nothing.
 * Evidence: The frame count comes from the global time step D_00237E1C times
 *   59.9988. The spring values are at 0x20 to 0x28 of the configuration and
 *   the scale at 0x8. func_135350 builds a rotation about the vertical axis
 *   and func_136C80 multiplies a matrix by it. Which part of an object is
 *   turned is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x035FD0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x035FD0 */
typedef struct Spring {
    float stiffness;
    float damping;
    float limit;
} Spring;

typedef struct Matrix3 {
    float m[12];
} Matrix3;

typedef struct State {
    float value;
    float angle;
    float rate;
} State;

typedef struct Config {
    char pad00[8];
    float scale;
    char pad0C[0x14];
    Spring spring;
} Config;

extern float D_00237E1C;

extern void func_135350(Matrix3 *m, float angle);
extern void func_136C80(void *out, void *a, Matrix3 *b);

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline void StepSpring(float *angle, float *rate, float target, const Spring *spring)
{
    float stiffness = spring->stiffness;
    float damping = spring->damping;
    float limit = spring->limit;
    int most = 2;
    int count = (int)(D_00237E1C * 59.998802185058594f);
    int frames = *Min(&count, &most);
    int i;

    for (i = 0; i < frames; i++) {
        *rate = (target - *angle) * stiffness - *rate * damping;
        if (*rate > limit)
            *rate = limit;
        else if (*rate < -limit)
            *rate = -limit;
        *angle += *rate;
    }
}

void func_035FD0(State *state, void *matrix, Config *config, float target)
{
    Matrix3 turn;

    StepSpring(&state->angle, &state->rate, target, &config->spring);
    func_135350(&turn, -(state->angle * config->scale));
    func_136C80(matrix, matrix, &turn);
}
