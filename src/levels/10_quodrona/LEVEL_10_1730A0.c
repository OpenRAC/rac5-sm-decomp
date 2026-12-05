typedef struct Entry {
    float pose;
    int value;
    float rate;
} Entry;

typedef struct Owner {
    char pad_00[0x48];
    float *pose;
} Owner;

typedef struct Obj {
    Owner *owner;
    char pad_04[0xE0];
    int index;
    int value;
    float rate;
} Obj;

extern Entry D_0022A4E8[];
extern void func_07D358(Owner *owner, int index, int blend, int transfer, float begin, float end);

void func_1730A0(Obj *o, int index, float first, float second)
{
    float *dst;
    float pose;
    int value;
    float rate;

    func_07D358(o->owner, index, 0, 1, second, first);
    o->index = index;
    dst = o->owner->pose;
    pose = D_0022A4E8[index].pose;
    value = D_0022A4E8[index].value;
    rate = D_0022A4E8[index].rate;
    dst[2] = pose;
    o->value = value;
    o->rate = rate;
}
