/* USA Metalis and Dayni Moon homing-arrival callback for the state at +0x11C. */
struct Ent {
    char pad0[0x29];
    unsigned char f29;
    char pad2A[2];
    int f2C;
};

struct ArrivalTarget {
    char pad0[0x58];
    struct ArrivalState *state;
};

struct ArrivalState {
    char pad0[0x11C];
    struct Ent arrival;
};

extern void func_1E7520(struct Ent *state, int mode);

void func_166140(struct ArrivalTarget *target, int mode)
{
    func_1E7520(&target->state->arrival, mode);
}
