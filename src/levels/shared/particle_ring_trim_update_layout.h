typedef struct Node {
    struct Node *prev;
    struct Node *next;
    char *data;
    unsigned short first;
    unsigned short count;
} Node;

typedef struct {
    Node nodes;
    unsigned char reserved_10[8];
    float displacement;
} Effect;

extern int func_0EBDB0(void **output, Node *head, int stride, int float_offset);
extern void func_0EBEA0(Node *node, char *first, float delta, Node *stop,
                        int stride, int float_offset);
