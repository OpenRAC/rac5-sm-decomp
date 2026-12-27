/* RAC5 role
 * Symbol: func_193970
 * Name: EmitModeSprite
 * Kind: descriptive
 * Subsystem: Particles / Emission
 * Confidence: high
 * Behavior: Emits one drifting sprite with random speed, size and angle. Mode zero uses
 *   one color pair and modes two and three share another.
 * Evidence: SpawnDriftingSprite receives drift between 0.004 and 0.0052 and an angle up
 *   to a quarter turn. Other modes skip emission.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x194D80
 */
typedef struct { char pad[0x105]; unsigned char mode; } State;
typedef struct { char pad[0x58]; State *state; } Obj;

extern int rand(void);
extern void func_0D2058(int one, int p2, int p3, float a, float b, float c, float d, float e, unsigned int k1, unsigned int k2, Obj *obj, int one2, int type);

static __inline__ float Rnd(float lo, float range)
{
    return (float)rand() * 4.656613e-10f * range + lo;
}

void func_193970(Obj *obj, int p2, int p3)
{
    State *s;
    float speed;
    float angle;
    float drift;
    float size;

    s = obj->state;
    speed = Rnd(0.002f, 0.098f);
    angle = Rnd(0.0f, 1.5707964f);
    drift = Rnd(0.004f, 0.0011999994f);
    size = Rnd(0.2f, 0.10000001f);
    if (s->mode == 0) {
        func_0D2058(1, p2, p3, speed, size, 1.0f, drift, angle, 0xFFFABD63, 0xA0CA7B07, obj, 1, 14);
    } else if ((unsigned char)(s->mode - 2) < 2) {
        func_0D2058(1, p2, p3, speed, size, 1.0f, drift, angle, 0xFF4040FA, 0xA00707CA, obj, 1, 14);
    }
}
