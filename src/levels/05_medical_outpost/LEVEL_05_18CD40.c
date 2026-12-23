/* RAC5 role
 * Symbol: func_18CD40
 * Name: WakeGroup
 * Kind: descriptive
 * Subsystem: Objects / Groups
 * Confidence: medium
 * Behavior: Clears one flag bit of the object, then sets a flag bit and a
 *   white colour on six member objects. For two more objects it clears three
 *   flag bits, sets one, stores a white tint and calls the notify method of
 *   their type when there is one.
 * Evidence: The member and listener pointers are eight consecutive words of
 *   the record at offset 0x54, and the method is read from slot 0x28 of the
 *   table of the object type. Which objects these are is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x18CD40; one complete USA placement
 */

/* LEVEL_05.REL:0x18CD40 */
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

        target->flags &= ~0x400;
        target->flags &= ~0x10;
        target->flags &= ~0x20;
        target->flags |= 0x40;
        target->color_68 = 0xFFFFFF;
        notify = target->type->methods->notify;
        if (notify != 0)
            notify(target);
    }
}
