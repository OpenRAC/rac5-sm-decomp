typedef struct Node {
    struct Node *next;
    int a;
    int b;
} Node;

typedef struct Ctx {
    char *buf0[2];
    int size0;
    char *buf1[2];
    int size1;
    int w18;
    int w1C;
    int w20;
    unsigned int toggle;
    char *list;
    int f2C;
    int count2;
    char pad34[0x76 - 0x34];
    unsigned char ready;
    char pad77[0xC44 - 0x77];
    Node nodes[32];
    Node *head;
    char table[0x100];
    char tail[0x844];
} Ctx;

extern Ctx DRAW_CONTEXTS[];
extern char *DRAW_CONTEXT_END[];
extern char DRAW_ALLOC_LABEL[];
extern void *memset(void *dst, int value, unsigned int size);
extern char *ALLOCATE_DRAW_BUFFER(unsigned int size, int type, char *file, unsigned int line);
extern char *ALLOCATE_DRAW_LIST(int a, int size, int b, char *file, int line);
extern void INIT_DRAW_SUBSYSTEM(void);
extern void RESET_DRAW_CONTEXT_GLOBALS(void);

static __inline__ void InitNodes(Node **headp, Node *first)
{
    Node *n;
    Node *last;

    last = first + 31;
    n = first;
    while (n != last) {
        n->next = n + 1;
        n++;
    }
    first[31].next = 0;
    *headp = first;
}
