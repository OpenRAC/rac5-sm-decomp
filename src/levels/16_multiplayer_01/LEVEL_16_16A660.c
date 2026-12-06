typedef struct {
    char pad00[0x30];
    float position[3];
    char pad3c[0xC0];
    int id;
    char pad100[0x4D8];
    int pending;
} Player;

extern void *func_112CE8(int index);

int func_16A660(void *unused, int id)
{
    unsigned int i;

    for (i = 0; i < 2; ++i) {
        Player *player = func_112CE8(i);
        if (player != 0 && player->id == id && player->pending != 0)
            return 1;
    }
    return 0;
}
