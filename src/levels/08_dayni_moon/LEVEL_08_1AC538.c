/* Dayni Moon actor callback installed in handler slot 0xDC.
 * The handler and callback share the initializer's actor type.
 * Replay the updated declarations with the pinned compiler.
 */
typedef struct State {
    int w0;
} State;

struct Obj;

typedef struct Handler {
    char pad_00[0xDC];
    void (*update)(struct Obj *);
} Handler;

typedef struct Obj {
    char pad_00[0x45];
    unsigned char b45;
    char pad_46[0x2];
    Handler *handler;
    char pad_4C[8];
    int *rec;
    State *state;
    char pad_5C[8];
    unsigned int flags;
} Obj;

extern int func_02A968(unsigned int bit);
extern void func_07B5F0(Obj *object, void *state);

void func_1AC538(Obj *object)
{
    State *state = object->state;

    if (func_02A968(9)) {
        func_07B5F0(object, state);
    }
}
