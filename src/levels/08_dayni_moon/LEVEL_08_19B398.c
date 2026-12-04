/* Per-object callback installed in the handler at offset 0xDC. */
struct CallbackState {
    char pad00[0x64];
    float amount;
    char pad68[0x15];
    unsigned char index;
};

struct CallbackObject {
    char pad00[0x58];
    struct CallbackState *state;
};

extern float D_002576AC;
extern void func_035D10(struct CallbackObject *object, unsigned int index,
                        float amount, float phase);

void func_19B398(struct CallbackObject *object)
{
    struct CallbackState *state = object->state;

    func_035D10(object, state->index, state->amount / 20.0f, D_002576AC);
}
