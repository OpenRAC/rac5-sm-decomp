/* RAC5 role
 * Symbol: func_03A998
 * Name: UpdateIdleBlink
 * Kind: inferred
 * Subsystem: Hero / Animation
 * Confidence: medium
 * Behavior: Starts animation four when the cooldown allows or alternates animations two
 *   and three while idle. Picks a new delay of roughly five to twelve and returns to
 *   animation zero on completion.
 * Evidence: The player update calls this for an attached model. The random timing
 *   suggests blinking, but the animation names are unknown.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x03AA88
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

extern int func_06FDC0(char *a0);
extern int func_07A180(void *object);
extern int func_06FB50(Sub *s, int a);
extern void func_06FCA8(float a, float b, Sub *s, int c, int d, int e);

void func_03A998(Actor *a)
{
    unsigned int r;
    int v;
    if (a->sub == 0) {
        return;
    }
    r = func_06FDC0((char *)a->sub);
    if (a->flags & 0x1000000000000ULL) {
        if (a->cooldown == 0.0f && a->h100 == 0 && r == 0) {
            a->cooldown = 12.0002394f;
            a->timer = RandRange(5.0000997f, 12.0002394f);
            func_06FCA8(0.2f, 0.0f, a->sub, 4, 0, 1);
            return;
        }
        if (a->timer == 0.0f && r == 0) {
            Sub *s = a->sub;
            v = 2;
            if (a->phase == 2) {
                v = 3;
            }
            a->phase = v;
            func_06FCA8(0.2f, 0.0f, s, v, 0, 1);
            a->timer = RandRange(5.0000997f, 12.0002394f);
            return;
        }
    }
    if (r >= 2 && func_07A180(a->sub->guard_object) == 0 && func_06FB50(a->sub, 0) != 0) {
        func_06FCA8(0.2f, 0.0f, a->sub, 0, 0, 1);
    }
}
