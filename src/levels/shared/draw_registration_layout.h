typedef struct DrawCallback {
    struct DrawCallback *next;
    void (*function)(void);
    void *context;
} DrawCallback;
typedef struct {
    DrawCallback *free;
    DrawCallback *heads[0x251];
    char next_layer[0xDC4];
} DrawQueues;

extern DrawQueues DRAW_QUEUES[];
