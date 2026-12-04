/* Deliver a notification to each collected entry that accepts it. */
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
extern const char D_0016C608[];
extern int func_1331E0(const float *point, int filter, int flags, float range);

void func_133AC8(const float *point, int argument, int filter, int flags, float range)
{
    Entry **slot;
    Entry **end;
    ContactObject *item;
    Callbacks *callbacks;
    int count;

    count = func_1331E0(point, filter, flags, range);
    slot = D_002F3E9C;
    end = slot + count;
    for (; slot != end; slot++) {
        item = (*slot)->object;
        callbacks = item->callbacks;
        if (callbacks->accept != 0 && callbacks->accept(item, point, range) == 0)
            continue;
        if (callbacks->notify != 0)
            callbacks->notify(item, point, D_0016C608, argument);
    }
}
