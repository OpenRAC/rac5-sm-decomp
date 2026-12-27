/* RAC5 role
 * Symbol: func_03CBE8
 * Name: UpdateIdleAnimations
 * Kind: descriptive
 * Subsystem: Hero / Animation
 * Confidence: medium
 * Behavior: Play animation 4 after the idle cooldown or alternate animations 2 and 3 at
 *   random intervals of about 10 to 24. Restore animation 0 when playback finishes.
 * Evidence: func_03CDE0 updates the linked part. func_07CB08 starts each blend at 0.2 and
 *   func_07C8B0 checks completion. The gestures are unidentified.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x03CD18
 */
typedef struct Sub {
    char pad00[0x48];
    void *guard_object;
} Sub;

typedef struct Actor {
    char pad00[0x100];
    short h100;
    char pad102[0x49E];
    Sub *sub;
    char pad5A4[0x3BC];
    unsigned long long flags;
    char pad968[0x11C];
    float timer;
    int phase;
    float cooldown;
} Actor;

extern int rand(void);

static inline float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * ((float)rand() * (1.0f / 2147483648.0f));
}

extern unsigned int func_07CC20(Sub *s);
extern int func_088A00(void *object);
extern int func_07C8B0(Sub *s, int a);
extern void func_07CB08(float a, float b, Sub *s, int c, int d, int e);

void func_03CBE8(Actor *a)
{
    unsigned int r;
    int v;
    if (a->sub == 0) {
        return;
    }
    r = func_07CC20(a->sub);
    if (a->flags & 0x1000000000000ULL) {
        if (a->cooldown == 0.0f && a->h100 == 0 && r == 0) {
            a->cooldown = 24.000479f;
            a->timer = RandRange(10.000199f, 24.000479f);
            func_07CB08(0.2f, 0.0f, a->sub, 4, 0, 1);
            return;
        }
        if (a->timer == 0.0f && r == 0) {
            Sub *s = a->sub;
            v = 2;
            if (a->phase == 2) {
                v = 3;
            }
            a->phase = v;
            func_07CB08(0.2f, 0.0f, s, v, 0, 1);
            a->timer = RandRange(10.000199f, 24.000479f);
            return;
        }
    }
    if (r >= 2 && func_088A00(a->sub->guard_object) == 0 && func_07C8B0(a->sub, 0) != 0) {
        func_07CB08(0.2f, 0.0f, a->sub, 0, 0, 1);
    }
}
