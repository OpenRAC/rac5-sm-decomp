/* RAC5 role
 * Symbol: func_182CB8
 * Name: LaunchTowardHero
 * Kind: descriptive
 * Subsystem: Medical Outpost / Thrown object
 * Confidence: medium
 * Behavior: Copies the hero position and sets the velocity of the object's
 *   flight record so that the horizontal distance is covered in the stored
 *   flight time, with a vertical velocity of 0. The sign of the quotient is
 *   the negative of the difference of start and target. It sets the state byte
 *   at 0x45 to 2 and the timer at 0x70 to 0, and also computes the point
 *   reached after that time under the gravity vector, which is not used.
 * Evidence: D_00220E40 is the hero object used by many bodies of the level,
 *   and LEVEL_05_181D68 evaluates an arc with the same gravity vector
 *   D_00210F50. What kind of object this is and what state 2 means are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x182CB8; one complete USA placement
 */

/* LEVEL_05.REL:0x182CB8 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Hero {
    char pad_00[0x30];
    Vec3 position;
} Hero;

typedef struct Flight {
    Vec3 position;
    Vec3 velocity;
    float time;
} Flight;

typedef struct Object {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0x12];
    Flight *flight;
    char pad_5C[0x14];
    int timer;
} Object;

extern Hero D_00220E40;
extern Vec3 D_00210F50;

static __inline__ const Vec3 *GetPosition(const Hero *hero)
{
    return &hero->position;
}

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Predict(Vec3 *out, float x, float y, float z, const Vec3 *velocity, const Vec3 *gravity, float time)
{
    float fall = 0.5f * time * time;

    x += velocity->x * time;
    y += velocity->y * time;
    z += velocity->z * time;
    x += gravity->x * fall;
    y += gravity->y * fall;
    z += gravity->z * fall;
    out->x = x;
    out->y = y;
    out->z = z;
}

void func_182CB8(Object *object)
{
    Flight *flight = object->flight;
    Vec3 *velocity = &flight->velocity;
    Vec3 target;
    Vec3 end;

    Copy(&target, GetPosition(&D_00220E40));
    velocity->y = 0.0f;
    velocity->x = (flight->position.x - target.x) / -flight->time;
    velocity->z = (flight->position.z - target.z) / -flight->time;
    Predict(&end, flight->position.x, flight->position.y, flight->position.z, velocity, &D_00210F50, flight->time);
    object->state = 2;
    object->timer = 0;
}
