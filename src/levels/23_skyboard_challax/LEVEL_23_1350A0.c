/* RAC5 role
 * Symbol: func_1350A0
 * Name: TestObstacleHitsPlayer
 * Kind: descriptive
 * Subsystem: Skyboard / Moving obstacles
 * Confidence: medium
 * Behavior: Tests whether a moving obstacle hits the player. It does nothing
 *   unless the player can be hit and the obstacle moves forward along its
 *   path, which may be reversed. The offset from the obstacle to the player is
 *   split along its three axes: the player must lie within 3.5 widths to the
 *   side and up, and at least 12 lengths in front. A ray from that front point
 *   must find something closer than 1.5, and the player must not be farther
 *   than that point. Then the player is hit and the obstacle changes to state
 *   1.
 * Evidence: D_002025C0 is the player record; func_05B988 checks its state,
 *   func_01EE58 casts the ray, func_058FB8 starts the hit reaction of the
 *   player and func_134E00 changes the state of the obstacle. What kind of
 *   obstacle uses this is not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x1350A0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x1350A0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec3 start;
    Vec3 end;
    char pad18[0x53];
    unsigned char reversed;
} Path;

typedef struct {
    Vec4 right;
    Vec4 forward;
    Vec4 up;
    Vec4 position;
    char pad40[5];
    unsigned char state;
    char pad46[0x12];
    Path *path;
} Object;

typedef struct {
    char pad00[0x30];
    Vec4 position;
} Player;

typedef struct {
    float w[8];
} Contact;

extern Player D_002025C0;

extern float sqrtf(float value);
extern int func_05B988(void);
extern int func_01EE58(float *distance, Contact *contact, Vec3 *start, Vec4 *direction, int mask, int a, Object *skip, float reach);
extern void func_058FB8(void);
extern void func_134E00(Object *object, int from, int to);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ float Dot(void *a, void *b)
{
    return ((Vec3 *)a)->x * ((Vec3 *)b)->x + ((Vec3 *)a)->y * ((Vec3 *)b)->y + ((Vec3 *)a)->z * ((Vec3 *)b)->z;
}

static __inline__ void Sub(Vec3 *out, void *a, void *b)
{
    out->x = ((Vec3 *)a)->x - ((Vec3 *)b)->x;
    out->y = ((Vec3 *)a)->y - ((Vec3 *)b)->y;
    out->z = ((Vec3 *)a)->z - ((Vec3 *)b)->z;
}

static __inline__ void AddScaled(Vec3 *out, Vec4 *a, Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Scale(Vec3 *out, float scale, Vec4 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Project(Vec3 *out, Vec3 *v, Vec4 *axis)
{
    Scale(out, Dot(axis, v) / Dot(axis, axis), axis);
}

static __inline__ float Square(float value)
{
    return value * value;
}

static __inline__ float Length(void *v)
{
    return Sqrt(Dot(v, v));
}

static __inline__ float Magnitude(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

void func_1350A0(Object *object)
{
    Path *path = object->path;
    Player *player = &D_002025C0;
    Vec3 direction;
    Vec3 offset;
    Vec3 along;
    Vec3 across;
    Vec3 vertical;
    Vec3 side;
    Vec3 start;
    Contact contact;
    float distance;
    float width;
    float limit;
    float front;
    float depth;

    if (!func_05B988()) {
        return;
    }
    if (path->reversed) {
        Sub(&direction, &path->start, &path->end);
    } else {
        Sub(&direction, &path->end, &path->start);
    }
    if (Dot(&direction, &object->forward) < 0.0f) {
        return;
    }
    Sub(&offset, &player->position, &object->position);
    Project(&along, &offset, &object->forward);
    Sub(&across, &offset, &along);
    width = Length(&object->right);
    Project(&vertical, &across, &object->up);
    Project(&side, &across, &object->right);
    limit = Square(width * 3.5f);
    if (Dot(&vertical, &vertical) > limit) {
        return;
    }
    if (Dot(&side, &side) > limit) {
        return;
    }
    front = Magnitude((Vec3 *)&object->forward) * 12.0f;
    depth = Magnitude(&along);
    if (depth < front) {
        return;
    }
    distance = -1.0f;
    AddScaled(&start, &object->position, &object->forward, 12.0f);
    if (func_01EE58(&distance, &contact, &start, &object->forward, 0x78, 0, object, 10.0f)) {
        if (distance < 1.5f && depth < front + distance) {
            func_058FB8();
            func_134E00(object, object->state, 1);
        }
    }
}
