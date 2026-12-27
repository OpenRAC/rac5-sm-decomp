/* RAC5 role
 * Symbol: func_17EC48
 * Name: RotateFlyingCar
 * Kind: descriptive
 * Subsystem: Dreamtime / Flying car
 * Confidence: high
 * Behavior: Advances the flying car's three angles by their rates in degrees per second
 *   at 25 frames per second. Wraps each result into the interval from minus pi inclusive
 *   to pi exclusive.
 * Evidence: The wrap helper converts degrees to radians and corrects both ends after
 *   fmodf.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x17FFB0
 */
typedef struct Rot {
    char pad0[0x38];
    float rate[3];
    float ang[3];
} Rot;
typedef struct Obj { char pad0[0x54]; Rot *rot; } Obj;

extern float fmodf(float a, float b);

static inline float wrap(float ang, float rate)
{
    float r;

    r = fmodf(ang + rate * 3.1415927410125732f / 180.0f * (1.0f / 25.0f), 6.2831854820251465f);
    if (r < -3.1415927410125732f) r += 6.2831854820251465f;
    else if (r >= 3.1415927410125732f) r -= 6.2831854820251465f;
    return r;
}

void func_17EC48(Obj *o)
{
    Rot *e;

    e = o->rot;
    e->ang[0] = wrap(e->ang[0], e->rate[0]);
    e->ang[1] = wrap(e->ang[1], e->rate[1]);
    e->ang[2] = wrap(e->ang[2], e->rate[2]);
}
