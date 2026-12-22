/* RAC5 role
 * Symbol: func_0807D0
 * Name: UpdateControllerVibration
 * Kind: descriptive
 * Subsystem: Input / Controller vibration
 * Confidence: high
 * Behavior: Handles both controller ports. For a port in state 6 it takes
 *   the larger of two requested strengths, divides it by 10, limits it to 1
 *   and sends it to the second actuator as 0 to 255. The actuator stays off
 *   when the option word is 0, the strength is at most 0.01 or the current
 *   game mode is 6. Stores the strength, clears both requests and selects port
 *   0 at the end.
 * Evidence: scePadGetState and scePadSetActDirect are the pad library calls.
 *   D_001B46C8 holds one record per port and D_00148C2C the option word at
 *   +0x44. func_016A50 compares the current mode with its argument, and
 *   func_06C538 selects the input block of a port. The sources of the two
 *   requested strengths are not named here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0807D0; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x0807D0 */
struct Pad_09FE90 {
    unsigned char motor[2];
    char pad2[0x0A];
    float level;
    float imp_a;
    float imp_b;
    char pad18[0x104];
};

struct Config_09FE90 {
    char pad0[0x44];
    int vibration;
};

extern struct Pad_09FE90 D_001B46C8[];
extern struct Config_09FE90 *D_00148C2C;

extern void func_06C538(unsigned int port);
extern int func_016A50(int a0);
extern int scePadGetState(int port, int slot);
extern int scePadSetActDirect(int port, int slot, unsigned char *data);
extern float fabsf(float x);

static __inline__ float *MaxRef(float *a, float *b)
{
    return *a > *b ? a : b;
}

static __inline__ float *MinRef(float *a, float *b)
{
    return *a < *b ? a : b;
}

static __inline__ int NearZero(float x, float eps)
{
    return fabsf(x) <= eps;
}

void func_0807D0(void)
{
    unsigned int i;
    struct Pad_09FE90 *p;
    float level;
    float v;
    float one;

    for (i = 0; i < 2; i++) {
        p = &D_001B46C8[i];
        level = 0.0f;
        func_06C538(i);
        if (scePadGetState(i, 0) == 6) {
            p->motor[1] = 0;
            p->motor[0] = 0;
            v = *MaxRef(&p->imp_a, &p->imp_b) / 10.0f;
            one = 1.0f;
            level = *MinRef(&v, &one);
            if (D_00148C2C->vibration != 0 && !(unsigned char)NearZero(level, 0.01f) && func_016A50(6) == 0) {
                p->motor[0] = 0;
                p->motor[1] = (int)(level * 255.0f);
            }
            scePadSetActDirect(i, 0, p->motor);
        }
        p->level = level;
        p->imp_a = 0.0f;
        p->imp_b = 0.0f;
    }
    func_06C538(0);
}
