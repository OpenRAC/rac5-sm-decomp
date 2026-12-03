/* Multiplayer variant of the single-player per-frame timer update. */
extern int *D_001A1AB4;

void func_046660(char *param_1)
{
    unsigned int *base = (unsigned int *)(param_1 + 0xC0);
    float value;

    if (*(int *)(param_1 + 0x168) != 1)
        return;
    if ((D_001A1AB4[9] == 2 && (base[5] & 0x4100) != 0) ||
        (D_001A1AB4[9] != 2 && (base[5] & 0x4000) != 0)) {
        float timer;

        value = *(float *)(param_1 + 0x13C);
        value -= 1.0f;
        *(float *)(param_1 + 0x13C) = value;
        if (value > 0.0f)
            return;
        timer = *(float *)(param_1 + 0x138) + 0.008f;
        *(float *)(param_1 + 0x138) = timer;
        if (0.028000008f < timer)
            *(float *)(param_1 + 0x138) = 0.028000008f;
        return;
    }
    *(float *)(param_1 + 0x13C) = 10000.0f;
}
