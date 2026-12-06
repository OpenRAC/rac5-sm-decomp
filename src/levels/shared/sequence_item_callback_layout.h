typedef struct {
    char pad00[0x20];
    void *items[0];
} ItemTable;

typedef struct {
    char pad00[4];
    ItemTable *table;
    char pad08[0x2C];
} Entry;

typedef struct {
    char pad00[4];
    Entry *entries;
} Sequence;

typedef struct {
    char pad00[0xC];
    int index;
    char pad10[0xD4];
    int handle;
} Actor;

typedef struct {
    char pad00[0x40];
    Sequence *sequence;
    unsigned char entry;
    char pad45[3];
    Actor *actor;
} Object;
