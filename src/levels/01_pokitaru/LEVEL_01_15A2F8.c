/* LEVEL_01 0x15A2F8. Stores the linked object before requesting state 9.
   The original helper takes the object and two byte-valued states.
   It sees the newly stored link even when both states agree. */

typedef struct LevelObject LevelObject;

typedef struct {
    char reserved[0x6c];
    LevelObject *linked_object;
} ObjectState;

struct LevelObject {
    char reserved[0x45];
    unsigned char state;
    char reserved_46[0x12];
    ObjectState *data;
};

extern void func_15C260(void *object, unsigned char old_state, unsigned char new_state);

void func_15A2F8(LevelObject *object, LevelObject *linked_object)
{
    object->data->linked_object = linked_object;
    func_15C260(object, object->state, 9);
}
