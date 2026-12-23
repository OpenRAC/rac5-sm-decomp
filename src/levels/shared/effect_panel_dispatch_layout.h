typedef struct Panel {
    unsigned int state;
    char pad04[0x18 - 4];
    unsigned int color;
    char pad1C[0x38 - 0x1C];
} Panel;
