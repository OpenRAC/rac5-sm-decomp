/* The effect update reads three fields of each 0x38-byte slot. */
typedef struct EffectUpdateSlot {
    int state;
    unsigned char reserved04[8];
    int pending_state;
    unsigned char reserved10[0x1C];
    float threshold;
    unsigned char reserved30[8];
} EffectUpdateSlot;
