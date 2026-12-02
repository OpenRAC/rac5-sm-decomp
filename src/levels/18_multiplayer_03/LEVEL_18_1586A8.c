/* LEVEL_18:0x1586A8 -- integrates a clamped angular velocity and rotates the object. */
typedef struct SwitcherState {
    int pending;
    int latched;
    char pad08[8];
    float startAngle;
    float endAngle;
    float angle;
    float angularSpeed;
    float angularAcceleration;
    float rotationAxis[3];
    int timerSlot;
    char pad34[0x40 - 0x34];
    unsigned char timerSetting;
    unsigned char previousSetting;
    unsigned char phasePending;
} SwitcherState;

typedef struct Switcher {
    float side[3];
    char pad0C[0x20 - 0x0C];
    float axis[3];
    char pad2C[4];
    float position[3];
    char pad3C[9];
    unsigned char mode;
    char pad46;
    unsigned char direction;
    char pad48[0x10];
    SwitcherState *state;
    char pad5C[0x70 - 0x5C];
    float timer;
} Switcher;

extern float D_0019C1A4;
extern float D_001D5F58[3];

extern void func_1021B8(void *m, float a);
extern void func_1029C0(void *a, void *b, void *c);
extern void func_158840(Switcher *o);

static inline const int *Min(const int *x, const int *y)
{
    return *x < *y ? x : y;
}

void func_1586A8(Switcher *o, float t)
{
    int b = 2;
    int a = (int)(D_0019C1A4 * 59.9988022f);
    int n;
    SwitcherState *s = o->state;
    float *pv = &s->angularSpeed;
    float *pvel = &s->angularAcceleration;
    float m[12];
    float d;
    int neg;

    float hp = 1.5707964f;
    float k0 = D_001D5F58[0];
    float k1 = D_001D5F58[1];
    float k2 = D_001D5F58[2];
    n = *Min(&a, &b);
    if (n > 0) {
        do {
            float x = (hp - *pv) * k0 - *pvel * k1;
            *pvel = x;
            if (x > k2)
                *pvel = k2;
            else if (x < -k2)
                *pvel = -k2;
            *pv += *pvel;
            n--;
        } while (n != 0);
    }
    neg = 0;
    d = s->angularSpeed * t;
    if (s->endAngle < s->startAngle) {
        d = -d;
        neg = 1;
    }
    func_1021B8(m, d);
    func_1029C0(o, o, m);
    s->angle += d;
    if (neg ? s->angle <= s->endAngle : s->endAngle <= s->angle)
        func_158840(o);
}
