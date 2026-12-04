/* LEVEL_01:0x1AE238 -- starts the object's effect with unit scale from the record behind it. */
typedef struct Rec {
    char pad0[0x24];
    const void *parameters;
} Rec;

typedef struct Obj {
    char pad0[0x58];
    Rec *rec;
} Obj;

extern int func_1CFF28(void *object, void *state, const void *parameters, float scale);

void func_1AE238(Obj *o)
{
    func_1CFF28(o, o->rec, o->rec->parameters, 1.0f);
}
