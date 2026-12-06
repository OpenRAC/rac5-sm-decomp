/* Fields used by the child update. */
typedef struct Obj Obj;
typedef struct ChildState ChildState;
typedef struct Child Child;

struct Child {
    unsigned char reserved[0x58];
    ChildState *state;
};

typedef struct ChildMethods {
    unsigned char reserved[0x14];
    void (*update)(Child *child, ChildState *state);
} ChildMethods;

struct ChildState {
    const ChildMethods *methods;
};

typedef struct UpdateState {
    Child *child;
    unsigned char reserved[0x108];
    unsigned char phase;
} UpdateState;
