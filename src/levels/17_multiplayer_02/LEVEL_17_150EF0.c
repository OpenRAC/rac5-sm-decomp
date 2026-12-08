typedef struct State {
    int owner;
    char pad_04[0x58 - 0x04];
    unsigned int flags;
} State;

typedef struct Owner {
    char pad_00[0xF4];
    int counter;
    char pad_F8[0x59C - 0xF8];
    int id;
} Owner;

typedef struct Obj {
    char pad_00[0x58];
    State *state;
} Obj;

typedef struct Other {
    Owner *owner;
} Other;

extern char D_001C6E08[];
extern void func_0A1660(int a0, char *a1, int a2, unsigned int a3);
extern void func_150D40(float dt, Obj *o, Other *other);

void func_150EF0(float dt, Obj *o, Other *other)
{
    State *s = o->state;

    if (s->flags == 0)
        return;
    if ((s->flags & 1) != 0) {
        if (other->owner->id == s->owner)
            func_0A1660(other->owner->counter - 1, D_001C6E08, -0x69, 0xFFFFFFFFu);
    }
    if ((s->flags & 2) != 0)
        func_150D40(dt, o, other);
}
