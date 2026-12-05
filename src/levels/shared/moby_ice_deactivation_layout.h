typedef struct Target Target;
typedef struct Obj Obj;

typedef struct Class {
    char pad_00[0x20];
    int (*fn)(Target *target, int element, int hit_class, const float *source,
              float scale, const float *direction, Obj *owner);
} Class;

struct Target {
    char pad_00[0x40];
    Class *cls;
};

typedef struct Node {
    struct Node *next;
    char pad04[0x10];
    struct Node *prev;
} Node;

typedef struct Rec {
    int w00;
    Node node;
    char pad1C[0x24 - 0x1C];
    int w24;
    Target *target;
} Rec;

struct Obj {
    char pad00[0x45];
    unsigned char b45;
    char pad46[0x12];
    Rec *rec;
};

typedef struct Sub {
    int mode;
    float scale;
    int b;
    int c;
} Sub;

typedef struct Cfg {
    char pad_00[0xFA0];
    Sub sub;
} Cfg;

extern Cfg MOBY_ICE_CONFIG;

static __inline__ int GetMode(Cfg *c)
{
    return c->sub.mode;
}
