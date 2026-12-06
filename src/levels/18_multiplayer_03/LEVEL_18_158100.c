/* USA multiplayer record selection for the object's current owner. */
struct Owner { char pad[0x45]; unsigned char type; };
struct OwnerLink { struct Owner *owner; };
struct Binding { char *current; char *remembered; };
struct Object {
    char pad0[0x54];
    struct OwnerLink *link;
    struct Binding *binding;
};
extern int func_036520(char *record);
extern int func_036530(char *record);
extern void *func_111AA0(int index);

int func_158100(struct Object *object)
{
    struct Binding *binding = object->binding;
    struct Owner *owner = object->link->owner;
    if (owner->type == 2) {
        binding->current = 0;
        return 1;
    }
    if (binding->current != 0) {
        if (func_036520(binding->current))
            return 1;
        goto clear;
    }
    {
        unsigned int index;
        for (index = 0; index < 2; ++index) {
            char *record = func_111AA0(index);
            if (record && func_036530(record) == (int)owner) {
                binding->current = record;
                binding->remembered = record;
                return 1;
            }
        }
    }
clear:
    binding->current = 0;
    return 0;
}
