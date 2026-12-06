/* USA LEVEL_08.REL:0x18E418 (156 bytes), representative placement.
 * Pinned compiler, GNU EE assembler, default options.
 * Linked 152/156 bytes with 9 differing words,
 * first at +0x78. No matching credit.
 * Reopen with the load-to-divide delay and the placement of the
 * index load around the projection call.
 */

typedef struct Wob Wob;

struct CallbackState {
    char pad00[0x18];
    char wobble[0x28];
    float amount;
    char pad44;
    unsigned char index;
};

struct CallbackObject {
    char pad00[0x58];
    struct CallbackState *state;
};

typedef struct {
    char pad00[0x10];
    float weights[3];
} DisplayRecord;

extern void func_21FF68(Wob *w, int frozen);
extern char *func_093F68(int index);
extern void func_035D10(struct CallbackObject *object, unsigned int index,
                        float amount, float phase);

void func_18E418(struct CallbackObject *object)
{
    struct CallbackState *state = object->state;
    DisplayRecord *record;
    float *weights;

    func_21FF68((Wob *)state->wobble, 0);
    record = (DisplayRecord *)func_093F68(0);
    weights = record->weights;
    weights[0] *= 0.85f;
    weights[1] *= 0.85f;
    weights[2] *= 0.85f;
    func_035D10(object, state->index, state->amount / 25.0f, 1.5f);
}
