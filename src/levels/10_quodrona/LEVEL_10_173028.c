/* Select an entry, blend its pose and retain its index and per-entry values. */

/* LEVEL_10:0x173028 -- selects entry index: notifies the helper, records the index and copies the entry's fields into the target pose and the object. */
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
extern void func_07D188(Owner *owner, float time, unsigned int index);

void func_173028(Obj *o, int index, float time)
{
    float *dst;
    float pose;
    int value;
    float rate;

    func_07D188(o->owner, time, index);
    o->index = index;
    dst = o->owner->pose;
    pose = D_0022A4E8[index].pose;
    value = D_0022A4E8[index].value;
    rate = D_0022A4E8[index].rate;
    dst[2] = pose;
    o->value = value;
    o->rate = rate;
}
