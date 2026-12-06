typedef struct {
    char pad00[0x1C];
    float decrement;
} Step;

typedef struct {
    float remaining;
    const Step *step;
    unsigned int value_08;
    unsigned int value_0C;
} Entry;

typedef struct Node {
    struct Node *previous;
    struct Node *next;
    Entry *entries;
    unsigned short start;
    unsigned short count;
} Node;
