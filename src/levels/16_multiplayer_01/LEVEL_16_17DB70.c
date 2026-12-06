typedef struct {
    char pad00[0x30];
    float position[3];
    char pad3c[0xC0];
    int id;
    char pad100[0x4D8];
    int pending;
} Player;

extern void *func_112CE8(int index);

typedef struct Volume Volume;
typedef struct {
    Volume *volume;
} ActorData;

typedef struct {
    char pad00[0x54];
    ActorData *data;
} Actor;

extern int func_0763F8(const Volume *volume, const float *point);

int func_17DB70(Actor *actor, int id)
{
    ActorData *data = actor->data;
    unsigned int i;

    for (i = 0; i < 2; ++i) {
        Player *player = func_112CE8(i);
        if (player == 0 || player->id != id)
            continue;
        if (player->pending != 0 || func_0763F8(data->volume, player->position))
            return 1;
    }
    return 0;
}
