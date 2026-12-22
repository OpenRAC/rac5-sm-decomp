/* RAC5 role
 * Symbol: func_189DF0
 * Name: UpdateFollowerGroup
 * Kind: inferred
 * Subsystem: Medical Outpost / Follower group
 * Confidence: medium
 * Behavior: Loops over three units of the group. For a unit whose slot value
 *   is not negative it calls func_014D08 at the unit position; when that
 *   returns nonzero the slot is set to -1, the vector from the unit to the
 *   leader of the configuration is stored, scaled to a length of 2/15, and the
 *   distance plus 9 is stored in the unit at 0x70. Every present unit then
 *   goes through func_18A0E8 and func_18A028. Returns 1 when no unit had an
 *   active slot.
 * Evidence: The group holds three unit pointers, three vectors and three
 *   signed bytes, and func_18A028 receives the unit and the object value at
 *   0x34 minus 5. What func_014D08 tests and what the value at 0x70 controls
 *   are not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x189DF0; one complete USA placement
 */

/* LEVEL_05.REL:0x189DF0 */
typedef struct Unit {
    char pad00[0x30];
    float pos[3];
    char pad3C[0x34];
    float speed;
} Unit;

typedef struct Config {
    Unit *leader;
    char pad04[0x24];
    int ids[3];
} Config;

typedef struct Group {
    Unit *units[3];
    float offsets[3][3];
    signed char slots[3];
} Group;

typedef struct Obj {
    char pad00[0x34];
    float height;
    char pad38[0x1C];
    Config *config;
    Group *group;
    char pad5C[0x14];
    float f70;
} Obj;

extern float sqrtf(float x);
extern int func_014D08(float *pos, int id, signed char *slot, int a, int b, int c, float f);
extern void func_18A0E8(Unit *unit, float intensity);
extern void func_18A028(Unit *unit, float arg);

static __inline__ void Copy3(float *out, const float *a)
{
    out[0] = a[0];
    out[1] = a[1];
    out[2] = a[2];
}

static __inline__ void Sub3(float *out, const float *a, const float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static __inline__ void Scale3(float *v, float s)
{
    v[0] = v[0] * s;
    v[1] = v[1] * s;
    v[2] = v[2] * s;
}

static __inline__ float Length3(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

int func_189DF0(Obj *o)
{
    Group *group = o->group;
    Config *config = o->config;
    Unit *active = 0;
    unsigned int i;

    for (i = 0; i < 3; i++) {
        if (group->units[i] == 0)
            continue;
        if (group->slots[i] >= 0) {
            float before[3];
            float target[3];

            active = group->units[i];
            Copy3(before, active->pos);
            if (func_014D08(active->pos, config->ids[i], &group->slots[i], 1, 0, 0, o->f70)) {
                float length;

                group->slots[i] = -1;
                Copy3(target, config->leader->pos);
                Sub3(group->offsets[i], target, active->pos);
                length = Length3(group->offsets[i]);
                Scale3(group->offsets[i], 0.13333334f / length);
                active->speed = length + 9.0f;
            }
        }
        func_18A0E8(group->units[i], 1.0f);
        func_18A028(group->units[i], o->height - 5.0f);
    }
    return active == 0;
}
