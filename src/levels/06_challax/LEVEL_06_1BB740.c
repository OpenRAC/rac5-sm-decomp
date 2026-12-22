/* RAC5 role
 * Symbol: func_1BB740
 * Name: MoveAlongGround
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Adds the displacement to the object's position, raises the
 *   result by 0.3 and probes for ground below it. On a hit with flag 4, or
 *   when the ground is at most 0.6 away, the object is placed on the ground;
 *   in the first case mode 1 is set and func_1BA7C8 aligns the object to the
 *   contact normal. For a gap up to the configured value plus 0.3 it moves by
 *   the displacement and enters mode 2 with a cleared timer. Without usable
 *   ground the call is passed to func_1BB4B8. An optional output receives the
 *   contact object and id, or zero.
 * Evidence: func_01ED70 returns the distance and a contact record for a drop
 *   to the level D_0021C484. The names of modes 1 and 2 are inferred from the
 *   calls that go with them.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1BB740; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x1BB740 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Hit {
    Vec3 normal_00;
    unsigned short flags_0C;
    char pad_0E[2];
    int id_10;
    int object_14;
    char pad_18[8];
} Hit;

typedef struct Object {
    char pad_00[0x30];
    Vec3 position_30;
} Object;

typedef struct Config {
    char pad_00[0x2C];
    float gap_2C;
} Config;

typedef struct State {
    char pad_00[0x3C];
    float time_3C;
    int mode_40;
} State;

typedef struct Contact {
    int object;
    int id;
} Contact;

extern float D_0021C484;
extern int func_01ED70(float drop, float *distance, Hit *hit, Vec3 *position, int mask, int flags);
extern void func_1BA7C8(State *state, Object *object, float *normal);
extern int func_1BB4B8(State *state, Object *object, Vec3 *delta, Config *config);

static __inline__ void Add(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ int ProbeGround(Vec3 *point, Hit *hit, float *distance)
{
    return func_01ED70(point->y - D_0021C484, distance, hit, point, 0x838, 0);
}

static __inline__ int MoveFreely(State *state, Object *object, Vec3 *delta, Config *config, Contact *contact)
{
    if (contact != 0)
        contact->object = 0;
    return func_1BB4B8(state, object, delta, config);
}

int func_1BB740(State *state, Object *object, Vec3 *delta, Config *config, Contact *contact)
{
    Vec3 point;
    Hit hit;
    float distance;

    Add(&point, &object->position_30, delta);
    point.y += 0.3f;
    if ((ProbeGround(&point, &hit, &distance) & 0xFF) && (((unsigned char)hit.flags_0C ^ 1) & 1)) {
        if (contact != 0) {
            contact->object = hit.object_14;
            contact->id = hit.id_10;
        }
        if (hit.flags_0C & 4) {
            state->mode_40 = 1;
            func_1BA7C8(state, object, &hit.normal_00.x);
            Copy(&object->position_30, &point);
            object->position_30.y -= distance;
            return 1;
        }
        if (distance <= 0.6f) {
            Copy(&object->position_30, &point);
            object->position_30.y -= distance;
            return 1;
        }
        if (distance <= config->gap_2C + 0.3f) {
            state->time_3C = 0.0f;
            state->mode_40 = 2;
            Add(&object->position_30, &object->position_30, delta);
            if (contact != 0)
                contact->object = 0;
            return 1;
        }
        return MoveFreely(state, object, delta, config, contact);
    }
    return MoveFreely(state, object, delta, config, contact);
}
