/* RAC5 role
 * Symbol: func_1E4A18
 * Name: EmitImpactEffects
 * Kind: descriptive
 * Subsystem: Particles / Emission
 * Confidence: high
 * Behavior: Emits the particles of one impact at the given point. A burst of
 *   60 gets a velocity along the object's forward vector scaled by half the
 *   strength, one ring particle is placed at the point when the emitter grants
 *   it, and two sprays of 20 use the object's axes, the second one with the
 *   third axis reversed.
 * Evidence: func_09A760 is the accepted PAR_Emit, which returns the reserved
 *   record and a granted count. The effect handles come from D_002227FC,
 *   D_00222800 and D_00222804; what the presets look like is still unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1E4A18; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1E4A18 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Object {
    Vec3 right_00;
    float pad_0C;
    Vec3 up_10;
    float pad_1C;
    Vec3 forward_20;
    float pad_2C;
    Vec3 position_30;
} Object;

typedef struct Burst {
    Vec3 position;
    Vec3 velocity;
    Object *owner;
    float low;
    float high;
    float height;
    char *preset;
} Burst;

typedef struct Spray {
    Vec3 axis[3];
    Vec3 position;
    float spread;
    float offset;
    float scale;
    char *preset;
    Vec3 acceleration;
} Spray;

typedef struct Ring {
    float scale;
    Vec3 position;
    char *preset;
} Ring;

extern int D_002227FC;
extern int D_00222800;
extern int D_00222804;
extern char D_00222808[];
extern char D_00244868[];
extern char D_003B3E40[];
extern void func_10B0D0(int effect, Burst *burst, int count, float start, float end);
extern Ring *func_09A760(int *granted, int effect, int count);
extern void func_10D188(int effect, Spray *spray, int count, float start, float end);

static __inline__ void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(Vec3 *out, Vec3 *in, float k)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static __inline__ void Negate(Vec3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void EmitRing(int effect, Vec3 *position, char *preset)
{
    int granted;
    Ring *ring = func_09A760(&granted, effect, 1);

    if (granted) {
        ring->scale = 1.0f;
        ring->position = *position;
        ring->preset = preset;
    }
}

void func_1E4A18(Object *object, Vec3 *point, float strength)
{
    Burst burst;
    Spray spray;

    Copy(&burst.position, point);
    burst.owner = object;
    burst.preset = D_00244868;
    burst.height = object->position_30.y;
    burst.low = -0.34f;
    burst.high = 0.34f;
    Scale(&burst.velocity, &object->forward_20, strength * 0.5f);
    func_10B0D0(D_002227FC, &burst, 60, 0.0f, 0.0f);
    EmitRing(D_00222800, &burst.position, D_00222808);
    spray.position = burst.position;
    Copy(&spray.axis[2], &object->right_00);
    Copy(&spray.axis[1], &object->up_10);
    Copy(&spray.axis[0], &object->forward_20);
    spray.offset = 0.3f;
    spray.scale = 0.5f;
    spray.preset = D_003B3E40;
    spray.spread = 0.9238795f;
    Set(&spray.acceleration, 0.0f, 0.0f, 0.0f);
    func_10D188(D_00222804, &spray, 20, 0.0f, 0.0f);
    Negate(&spray.axis[2]);
    func_10D188(D_00222804, &spray, 20, 0.0f, 0.0f);
}
