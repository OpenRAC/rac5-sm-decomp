/* Query the collected entries and return the last contact. */
typedef struct ContactObject ContactObject;

typedef struct {
    void (*notify)(ContactObject *, const float *, const char *, int);
    int reserved;
    int (*accept)(ContactObject *, const float *, float);
    char pad_0C[4];
    int (*sweep)(char *member, float *origin, float *direction, float travel, float radius);
    int (*query)(float *range, float *point, float *normal,
                 ContactObject *object, float *center, float radius);
} Callbacks;

struct ContactObject {
    Callbacks *callbacks;
};

typedef struct {
    float center[3];
    float radius;
    char pad_10[4];
    ContactObject *object;
} Entry;

extern Entry **D_002F3E9C;
extern int func_1331E0(const float *center, int filter, int flags, float range);
extern int func_0E1500(float *range, float *point, float *normal,
                       float *center, float *entry_center, float radius, float entry_radius);

Entry *func_1339B8(float *range, float *point, float *normal,
                   float *center, int filter, int flags, float initial_range)
{
    Entry **slot;
    Entry **end;
    Entry *result = 0;
    float limit;
    int count;

    count = func_1331E0(center, filter, flags, initial_range);
    slot = D_002F3E9C;
    end = slot + count;
    limit = initial_range;
    for (; slot != end; slot++) {
        Entry *entry = *slot;
        ContactObject *object = entry->object;

        if (object->callbacks->query != 0) {
            if (object->callbacks->query(&limit, point, normal, object, center, limit))
                result = entry;
        } else {
            if (func_0E1500(&limit, point, normal, center, entry->center, limit, entry->radius))
                result = entry;
        }
    }
    if (result != 0)
        *range = limit;
    return result;
}
