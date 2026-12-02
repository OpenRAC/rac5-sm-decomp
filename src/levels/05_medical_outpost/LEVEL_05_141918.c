struct WAD_FILE_SOUND_BLOCK {
    unsigned int signature;
    char reserved_04[0xC];
    unsigned int flags;
    float value_14;
    float value_18;
    float value_1c;
    float value_20;
    int cleared_24;
};

extern struct WAD_FILE_SOUND_BLOCK *D_001F6254;
extern void func_07E070(int, struct WAD_FILE_SOUND_BLOCK *, char *, int, int, int, int, int,
                        float, float, float, float);

void func_141918(int a0)
{
    struct WAD_FILE_SOUND_BLOCK *n = D_001F6254;
    char *frame = *(char **)(a0 + 0x58);

    if (n) {
        func_07E070(a0, n, frame + 0x58, 0, 0, 0, 0, 1,
                    n->value_14, n->value_18, n->value_1c, n->value_20);
    }
}
