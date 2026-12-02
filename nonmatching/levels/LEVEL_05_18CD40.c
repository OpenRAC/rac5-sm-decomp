/* Clears the owner flags, restores six members, and notifies the two listeners.
 *
 * Isolated SN link: 256/256 bytes, first difference at +0x7C.
 * Review the compiler scheduling of the color immediate and three live flag masks before the listener loop.
 */
typedef struct Target Target;

typedef struct {
    unsigned char reserved_00[0x28];
    void (*notify)(Target *target);
} Methods;

typedef struct {
    unsigned char reserved_00[0x10];
    Methods *methods;
} Type;

struct Target {
    unsigned char reserved_00[0x40];
    Type *type;
    unsigned char reserved_44[0x18];
    unsigned int color;
    unsigned char reserved_60;
    unsigned char flags_61;
    unsigned char reserved_62[2];
    int flags;
    unsigned int color_68;
};

typedef struct {
    Target *members[6];
    Target *listeners[2];
} Record;

typedef struct {
    unsigned char reserved_00[0x54];
    Record *record;
    unsigned char reserved_58[0xC];
    int flags;
} Obj;

void func_18CD40(Obj *object)
{
    Record *record = object->record;
    unsigned int member_index;
    unsigned int listener_index;

    object->flags &= ~0x10;

    for (member_index = 0; member_index < 6; ++member_index) {
        record->members[member_index]->flags_61 |= 1;
        record->members[member_index]->color = 0xFFFFFF;
    }
    for (listener_index = 0; listener_index < 2; ++listener_index) {
        Target *target = record->listeners[listener_index];
        void (*notify)(Target *);

        target->color_68 = 0xFFFFFF;
        target->flags &= ~0x400;
        target->flags &= ~0x10;
        target->flags &= ~0x20;
        target->flags |= 0x40;
        notify = target->type->methods->notify;
        if (notify != 0)
            notify(target);
    }
}
