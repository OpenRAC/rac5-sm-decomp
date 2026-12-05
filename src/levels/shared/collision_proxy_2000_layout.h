typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0xC];
    int record_0C;
    int record_10;
    int record_14;
    char pad_18[0x1C];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *records;
    char pad_08[0x37];
    unsigned char mode_3F;
} Cfg;

typedef struct Node {
    struct Node *next;
    char pad_04[0xB];
    unsigned char pool_index;
    void *owner;
    struct Node **prev_link;
} Node;

typedef struct {
    char pad_00[0x40];
    Cfg *model;
    unsigned char model_index;
    char pad_45[0x13];
    Node *proxy;
    char pad_5C[8];
    unsigned int flags;
} Obj;

typedef struct {
    char pad_00[0x68];
} Entry;

extern Entry PROXY_POOL[];
extern int MEASURE_PROXY_BOUNDS(void *a, void *b, void *c);
extern void LINK_PROXY_TO_POOL(Entry *e, Node *n, Vec3 *a, Vec3 *b, unsigned int fl);

static __inline__ void unlinkProxy(Node *n)
{
    if (n->prev_link != 0) {
        *n->prev_link = n->next;
        if (n->next != 0) {
            n->next->prev_link = n->prev_link;
        }
        n->prev_link = 0;
    }
}

static __inline__ void insertProxy(Node *n, Vec3 *a, Vec3 *b, unsigned int fl, int idx)
{
    unlinkProxy(n);
    n->pool_index = idx;
    LINK_PROXY_TO_POOL(&PROXY_POOL[idx], n, a, b, fl);
}

static __inline__ int selectPool(Vec3 *a, Vec3 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}
