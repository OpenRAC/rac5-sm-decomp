/* LEVEL_10:0x1A5CF8 -- finds up to four targets near the object and calls each one's hit handler (when it has one) with a strength picked from a table by a random index. */
struct Target;

typedef struct Handlers {
    char pad_00[0x20];
    int (*hit)(struct Target *target, int kind, int count, char *pos, char *vel, char *source, float strength);
} Handlers;

typedef struct Target {
    char pad_00[0x40];
    Handlers *handlers;
} Target;

typedef struct Obj {
    char pad_00[0x20];
    char vel[0x10];
    char pos[0x10];
} Obj;

extern float D_0022ED40[];
extern unsigned int func_01BA68(void *out, int capacity, const void *position,
                               int include, int exclude, float range,
                               int filter, int shape);
extern int func_027B98(void);

void func_1A5CF8(Obj *object)
{
    Target *targets[4];
    unsigned int count;
    unsigned int i;
    Handlers *h;

    count = func_01BA68(targets, 4, object->pos, 0x129, 0x101, 2.0f, 0xAE3E, 1);
    for (i = 0; i < count; i++) {
        h = targets[i]->handlers;
        if (h->hit != 0) {
            h->hit(targets[i], 0, 3, object->pos, object->vel, (char *)object, D_0022ED40[func_027B98()]);
        }
    }
}
