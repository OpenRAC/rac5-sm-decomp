/* RAC5 role
 * Symbol: func_08E160
 * Name: UpdatePadRumble
 * Kind: descriptive
 * Subsystem: Input / Controller
 * Confidence: high
 * Behavior: For each of the two controllers it selects the pad record and
 *   checks that the pad is in state 6. It divides the larger of two requested
 *   strengths by 10, caps it at 1 and, when the player record is active and
 *   mode 6 is not running, writes it as the large motor level before sending
 *   the record with scePadSetActDirect. It then stores the strength and clears
 *   both requests.
 * Evidence: The imports scePadGetState and scePadSetActDirect identify the
 *   controller and its motors, and func_078D18 selects the current controller.
 *   What mode 6 of func_018220 stands for is still unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x08E160; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x08E160 */
extern float fabsf(float x);

struct Pad {
    unsigned char b0;
    unsigned char b1;
    char pad_02[0x0A];
    float strength_0C;
    float t10;
    float t14;
    char pad_18[0x104];
};

struct Player {
    char pad_00[0x50];
    int active_50;
    char pad_54[0x5A4];
};

extern struct Pad D_00254550[];
extern struct Player *D_001A2F38;

extern int scePadGetState(int port, int slot);
extern void scePadSetActDirect(int port, int slot, void *data);
extern void func_078D18(int index);
extern int func_018220(int value);

static __inline__ float *MaxRef(float *a, float *b)
{
    if (*a > *b) {
        return a;
    }
    return b;
}

static __inline__ float *MinRef(float *a, float *b)
{
    if (*a < *b) {
        return a;
    }
    return b;
}

static __inline__ int IsSmall(float v, float eps)
{
    return fabsf(v) <= eps;
}

static __inline__ int IsActive(struct Player *p, int i)
{
    p += i;
    return p->active_50;
}

void func_08E160(void)
{
    unsigned int i;
    struct Pad *pad;
    float x;
    float t;
    float one;

    for (i = 0; i < 2; i++) {
        pad = &D_00254550[i];
        x = 0.0f;
        func_078D18(i);
        if (scePadGetState(i, 0) == 6) {
            pad->b1 = 0;
            pad->b0 = 0;
            t = *MaxRef(&pad->t10, &pad->t14) / 10.0f;
            one = 1.0f;
            x = *MinRef(&t, &one);
            if (IsActive(D_001A2F38, i) && !(unsigned char)IsSmall(x, 0.009999999776482582f) && func_018220(6) == 0) {
                pad->b0 = 0;
                pad->b1 = (int)(x * 255.0f);
            }
            scePadSetActDirect(i, 0, pad);
        }
        pad->strength_0C = x;
        pad->t10 = 0.0f;
        pad->t14 = 0.0f;
    }
    func_078D18(0);
}
