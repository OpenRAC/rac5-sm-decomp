/* Choose the next object state from its collision test. */
typedef struct {
    char reserved[0x38];
    void *collision_data;
    char reserved_3c[8];
    float scale;
} ObjectProperties;

typedef struct {
    char reserved[0x64];
    int counter;
    char reserved_68[0x18];
    unsigned char collision_index;
} ObjectData;

typedef struct {
    char reserved[0x45];
    unsigned char state;
    char reserved_46[0xe];
    ObjectProperties *properties;
    ObjectData *data;
} LevelObject;

extern int func_15C8F0(char *object);
extern int func_0311D0(void *properties, void *object, void *collision_data,
                       int index, float min, float scale, int flags);

int func_15C960(void *context)
{
    LevelObject *object = context;
    ObjectProperties *properties = object->properties;
    ObjectData *data = object->data;

    int result;

    if (!func_15C8F0((char *)object)) {
        unsigned int state = object->state;
        if (state - 13 < 2 || state == 11)
            return 22;
        return 4;
    }

    result = func_0311D0(properties, object, properties->collision_data,
                         data->collision_index, 0.9f,
                         properties->scale * 1.85f, 0);
    if (result == 2)
        return data->counter <= 0 ? 13 : 14;
    return result ? 14 : 11;
}
