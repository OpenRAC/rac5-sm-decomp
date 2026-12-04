/* Forward a Giant Clank step's array index to its registered handler. */
typedef struct Step {
    unsigned char data[0x38];
} Step;

typedef struct HandlerState HandlerState;
typedef struct StepHandler StepHandler;

struct HandlerState {
    unsigned char pad00[8];
    void (*update)(HandlerState *state, int step_index);
};

struct StepHandler {
    StepHandler *next;
    int kind;
    void (*update)(StepHandler *handler, Step *step);
    HandlerState *state;
};

extern Step *D_002A8B5C;

void func_0F5EB8(StepHandler *handler, Step *step)
{
    HandlerState *state = handler->state;
    int step_index = step - D_002A8B5C;

    state->update(state, step_index);
}
