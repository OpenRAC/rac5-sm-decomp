/* LEVEL_08:0x1B85A0. Unlinks a Microbot record before releasing its resource. */
typedef struct Link Link;
struct Link {
    Link *previous;
    char pad04[0x10];
    Link *next;
};

typedef struct {
    char pad00[4];
    Link link;
} Record;

typedef struct {
    char pad00[0x58];
    Record *record;
} Microbot;

extern void func_038678(Microbot *, Record *);

void func_1B85A0(Microbot *object)
{
    Record *record = object->record;
    Link *link = &record->link;

    if (link->next) {
        link->next->previous = link->previous;
        if (link->previous) {
            link->previous->next = link->next;
        }
        link->next = 0;
    }
    func_038678(object, record);
}
