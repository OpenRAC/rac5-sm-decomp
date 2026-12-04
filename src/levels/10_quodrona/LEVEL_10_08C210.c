/* LEVEL_10 0x08C210. Checks the record and its kind and weight before applying the active-record and override tests. */

typedef struct Obj Obj;

typedef struct {
    char pad_00[4];
    signed char kind;
    char pad_05[3];
    Obj *record;
} Sub;

extern int func_088F40(Obj *record);

int func_08C210(Sub *s, int n)
{
    Obj *record = s->record;
    int active;

    if (!record) {
        return 0;
    }
    if (s->kind == -1) {
        return 0;
    }
    if (*(const float *)((const char *)record + 0x0C) == 0.0f) {
        return 0;
    }

    active = func_088F40(record);
    if (active != 0) {
        if (n) {
            return 1;
        }
        return 0;
    }
    return 1;
}
