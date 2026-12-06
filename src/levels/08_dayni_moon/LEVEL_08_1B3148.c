/* Render the enabled actor parts and restore their previous render state. */
typedef struct {
    char pad00[0x64];
    unsigned int flags;
    char pad68[0x18];
} Part;

typedef struct {
    char pad00[0xC];
    Part *parts;
    char pad10[0x20];
    unsigned int count;
} PartList;

typedef struct {
    char pad00[0x10C];
    PartList *list;
} ActorData;

typedef struct {
    char pad00[0x58];
    ActorData *data;
} Actor;

extern int func_1B3030(void);
extern void func_1B6B10(char *part);
extern void func_1B3100(int restore);

void func_1B3148(void *argument)
{
    Actor *actor = argument;
    PartList *list = actor->data->list;
    int render_state = func_1B3030();
    Part *end = list->parts + list->count;
    Part *part = list->parts;
    while (part != end) {
        if (part->flags & 1)
            func_1B6B10((char *)part);
        ++part;
    }
    func_1B3100(render_state);
}
