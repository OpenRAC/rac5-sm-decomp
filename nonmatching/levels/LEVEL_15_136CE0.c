/* USA LEVEL_15.REL and LEVEL_21.REL at 0x136CE0.
 * Linked with pinned, 972 of 960 bytes.
 * 165 differing words by offset, first difference at +0x34.
 * Trace the indirect contact payload type and test the existing divide-
 * latency route with the corrected sound field order.
 */
typedef struct {
    float component[3];
} Vec3;

typedef struct ContactObject ContactObject;
typedef struct {
    int category;
    float magnitude;
} Hit;

typedef struct {
    void (*notify)(ContactObject *, const float *, const char *, int);
} ContactCallbacks;

struct ContactObject {
    ContactCallbacks *callbacks;
};

typedef struct {
    float center[3];
    float radius;
    char pad10[4];
    ContactObject *object;
} Entry;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Listener;

typedef struct {
    char pad00[0x2C];
    float shake;
    char pad30[0x128];
    float cooldown;
} CameraState;

typedef struct {
    char pad08[8];
    float fade;
    float volume;
    float pitch;
    char pad14[0x14];
    float distance;
} SoundParams;

typedef struct SoundObject SoundObject;
typedef struct Voice Voice;

extern Vec3 D_002ECBA8;
extern Vec3 D_002F500C;
extern Vec3 D_00171B30;
extern Vec3 D_00171B40;
extern float D_002F3D68[];
extern Listener D_00177D78;
extern CameraState D_002F4F88;
extern SoundObject D_002F3008;
extern SoundParams D_0015D620;
extern float D_002F3018;

extern Entry *func_1339B8(float *, float *, float *, float *, int, int, float);
extern void func_0EB6D0(float *, float *, float *);
extern void func_1369E0(float);
extern Voice *func_12B2C0(int, SoundObject *, void *, void **, float, float, float, float);
extern void func_080C30(int, float, float, float);
extern void func_136478(int);
extern void func_135DE8(Vec3 *);

static __inline__ const float *ClampComponent(const float *value, const float *min,
                                             const float *max)
{
    if (*value < *min)
        return min;
    if (*max < *value)
        return max;
    return value;
}

void func_136CE0(void)
{
    Vec3 point;
    Vec3 normal;
    Vec3 correction;
    Vec3 delta;
    Vec3 position;
    Vec3 push;
    float range;
    float factor;
    float x, y, z;
    Entry *entry;
    ContactObject *object;
    Hit hit;

    entry = func_1339B8(&range, point.component, normal.component,
                       D_002ECBA8.component, 1, 0, 3.0f);
    if (!entry)
        return;

    if (0.001f < range) {
        factor = 1.0f - 3.0f / range;
        delta.component[0] = point.component[0] - D_002ECBA8.component[0];
        delta.component[2] = point.component[2] - D_002ECBA8.component[2];
        delta.component[1] = point.component[1] - D_002ECBA8.component[1];
        correction.component[0] = factor * delta.component[0];
        correction.component[1] = factor * delta.component[1];
        correction.component[2] = factor * delta.component[2];
    } else {
        correction.component[0] = normal.component[0] * 3.0f;
        correction.component[1] = normal.component[1] * 3.0f;
        correction.component[2] = normal.component[2] * 3.0f;
    }
    func_0EB6D0(delta.component, D_002F3D68, correction.component);

    if (delta.component[2] < -0.5f) {
        if (D_002F4F88.cooldown <= 0.0f) {
            D_002F4F88.cooldown = 30.0f;
            func_1369E0(10.0f);
            x = D_00177D78.position.component[0] - D_002ECBA8.component[0];
            y = D_00177D78.position.component[1] - D_002ECBA8.component[1];
            z = D_00177D78.position.component[2] - D_002ECBA8.component[2];
            if (!(D_002F3018 < x * x + y * y + z * z)) {
                func_12B2C0(2, &D_002F3008, &D_002ECBA8, 0, D_0015D620.volume,
                            D_0015D620.pitch, D_0015D620.distance, D_0015D620.fade);
            }
            func_080C30(0, 5.0f, 10.0f, 0.4f);
            if (0.0f < D_002F4F88.shake)
                func_136478(2);
        }

        object = entry->object;
        if (object->callbacks->notify) {
            push.component[0] = -normal.component[0];
            push.component[1] = -normal.component[1];
            push.component[2] = -normal.component[2];
            hit.category = 3;
            hit.magnitude = 100.0f;
            object->callbacks->notify(object, point.component, (const char *)&push,
                                      (int)&hit);
        }
    }

    delta.component[2] = 0.0f;
    position.component[0] = D_002F500C.component[0] + delta.component[0];
    position.component[1] = D_002F500C.component[1] + delta.component[1];
    position.component[2] = D_002F500C.component[2] + delta.component[2];
    position.component[0] = *ClampComponent(&position.component[0],
                                          &D_00171B30.component[0], &D_00171B40.component[0]);
    position.component[1] = *ClampComponent(&position.component[1],
                                          &D_00171B30.component[1], &D_00171B40.component[1]);
    position.component[2] = *ClampComponent(&position.component[2],
                                          &D_00171B30.component[2], &D_00171B40.component[2]);
    func_135DE8(&position);
}
