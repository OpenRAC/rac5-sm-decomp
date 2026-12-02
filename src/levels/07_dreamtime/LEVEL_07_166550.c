/* Apply the pending request, or expire the current one according to its owner.
 * The current record is required when no transition is pending.
 */
typedef struct Obj Obj;

typedef struct {
    char pad00[0x0C];
    Obj *owner;
    char pad10[8];
    unsigned int mode;
} Request;

typedef struct {
    char pad00[0xC4];
    Request *current;
    Request *pending;
} State;

typedef struct {
    char pad00[0x58];
    State *state;
} Object;

extern void func_165B88(unsigned char *object, unsigned int mode);
extern void func_16D118(Obj *object);

void func_166550(Object *object)
{
    State *state = object->state;
    Request *pending = state->pending;
    unsigned int mode = 4;

    if (pending) {
        state->current = pending;
        state->pending = 0;
        mode = pending->mode;
    } else {
        Obj *owner = state->current->owner;

        if (owner && !(*(unsigned int *)((unsigned char *)owner + 0x64) & 0x10u)) {
            state->current = 0;
            func_16D118(owner);
            return;
        }
        if (!owner)
            state->current = 0;
    }
    func_165B88((unsigned char *)object, mode);
}
