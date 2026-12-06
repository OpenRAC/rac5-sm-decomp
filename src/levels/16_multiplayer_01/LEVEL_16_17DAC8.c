/* Update the objective when an active player reaches its trigger volume. */
typedef struct TriggerVolume TriggerVolume;

typedef struct ObjectiveLinks {
    TriggerVolume *entrance;
} ObjectiveLinks;

typedef struct Objective {
    char pad00[0x54];
    ObjectiveLinks *links;
} Objective;

typedef struct Player {
    char pad00[0x30];
    float position[3];
    char pad3C[0xF4 - 0x3C];
    int number;
} Player;

extern const char D_001D8D68[];
extern void *func_112CE8(int playerIndex);
extern int func_0A1F18(int row, int offset);
extern int func_0763F8(const TriggerVolume *region, const float *position);
extern int func_0A2180(int row, const void *sound, int key, unsigned int duration);

void func_17DAC8(Objective *objective)
{
    ObjectiveLinks *links = objective->links;
    unsigned int index = 0;

    do {
        Player *player = func_112CE8(index++);
        if (player != 0 && !func_0A1F18(player->number - 1, -0x5E)) {
            if (func_0763F8(links->entrance, player->position))
                func_0A2180(player->number - 1, D_001D8D68, -0x5E, 0xFFFFFFFFu);
        }
    } while (index < 2);
}
