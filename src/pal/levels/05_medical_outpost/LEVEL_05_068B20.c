/* RAC5 role
 * Symbol: func_068B20
 * Name: InitCameraDamping
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: high
 * Behavior: Clear three camera parameters, set the scale to one and calculate the damping
 *   factor as the exponential of -0.6.
 * Evidence: func_06AF18 supplies the required nonzero argument and 0xFFFF.
 *   UpdateFollowCamera multiplies both the pull rate and position correction by
 *   D_00239230.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x068CA8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int f_00;
    int f_04;
    int f_08;
    float f_0C;
} Rec;

extern Rec D_00224F20;
extern float D_00224F30;

extern float expf(float a0);

void func_068B20(void *a0, int a1)
{
    if (a1 == 0xFFFF) {
        if (a0 != 0) {
            float *p = &D_00224F30;

            D_00224F20.f_00 = 0;
            D_00224F20.f_04 = 0;
            D_00224F20.f_08 = 0;
            D_00224F20.f_0C = 1.0f;
            *p = expf(-(0.5f * STEP));
        }
    }
}
