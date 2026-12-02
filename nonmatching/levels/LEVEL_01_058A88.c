/* USA LEVEL_01.REL, 0x058A88. Sweep an offset from the object and apply
 * the first contact that satisfies the ray test. */
typedef struct {
    float value[3];
} SweepPoint;

typedef struct {
    float value[3][4];
    SweepPoint position;
    unsigned char reserved_3c[0x59C - 0x3C];
    void *callback_context;
} SweepObject;

typedef struct {
    unsigned char reserved_00[0xC];
    unsigned short flags;
    unsigned char reserved_0e[6];
    int kind;
} SweepHit;

extern SweepPoint D_0020E918;
extern float sqrtf(float);
extern float ceilf(float);
extern void func_125D40(SweepPoint *, SweepObject *, SweepPoint *);
extern float func_01F918(float *, char *, float *, float, int, int, int);
extern int func_11A7E8(float *, float *, float *, float *, float, float);
extern void func_0584D8(float *, int, int, float, float, float *, int, int);
extern void func_0588A8(SweepObject *, void *, float);
extern void func_058738(float, char *);

void func_058A88(SweepObject *object, SweepPoint *movement, void *track)
{
    SweepPoint offset, origin, axis, advance, point;
    float probe[4];
    SweepHit hit;
    float length, reciprocal, segments, slice, distance;
    int count, i;
    const float probe_radius = 0.40000000596046448f;

    func_125D40(&offset, object, &D_0020E918);
    origin.value[0] = object->position.value[0] + offset.value[0] - movement->value[0];
    origin.value[1] = object->position.value[1] + offset.value[1] - movement->value[1];
    origin.value[2] = object->position.value[2] + offset.value[2] - movement->value[2];
    length = sqrtf(movement->value[0] * movement->value[0]
                 + movement->value[1] * movement->value[1]
                 + movement->value[2] * movement->value[2]);
    if (length < 0.00048828125f)
        return;

    reciprocal = 1.0f / length;
    axis.value[0] = reciprocal * movement->value[0];
    axis.value[1] = reciprocal * movement->value[1];
    axis.value[2] = reciprocal * movement->value[2];
    segments = ceilf(length * 2.5f);
    slice = 1.0f / segments;
    count = (int)segments;
    advance.value[0] = slice * movement->value[0];
    advance.value[1] = slice * movement->value[1];
    advance.value[2] = slice * movement->value[2];
    point = origin;

    for (i = 0; i < count; ++i) {
        float remaining;

        point.value[0] += advance.value[0];
        point.value[1] += advance.value[1];
        point.value[2] += advance.value[2];
        remaining = func_01F918(probe, (char *)&hit, point.value, probe_radius, 0x68, 0, 0);
        if (hit.kind == 1 && (hit.flags & 0x100))
            continue;
        if (0.10000000149011612f <= probe_radius - remaining &&
            func_11A7E8(&distance, origin.value, axis.value, probe, length, 0.16000001132488251f)) {
            point.value[0] = origin.value[0] + axis.value[0] * distance;
            point.value[1] = origin.value[1] + axis.value[1] * distance;
            point.value[2] = origin.value[2] + axis.value[2] * distance;
            func_0584D8(probe, 2, 1, probe_radius, 1.0f, axis.value,
                       (int)(unsigned int)object->callback_context, 0);
            object->position.value[0] = point.value[0] - offset.value[0];
            object->position.value[1] = point.value[1] - offset.value[1];
            object->position.value[2] = point.value[2] - offset.value[2];
            func_0588A8(object, track, length);
            func_058738(1.0f, (char *)object);
            break;
        }
    }
}

/* Local linked comparison at LEVEL_01: 824 of 888 bytes,
 * 214 differing words, first at +0x4. Recover the temporary vector
 * lifetimes across the square root and the sweep loop.
 */
