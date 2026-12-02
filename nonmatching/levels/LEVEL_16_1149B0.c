/* USA LEVEL_16.REL:0x1149B0. Selects an eligible multiplayer position. */

typedef struct Player {
    char pad00[0x30];
    float x;
    float y;
    float z;
    char pad3c[0xB8];
    int active;
} Player;

typedef struct Position {
    char pad00[0x30];
    float x;
    float y;
    float z;
    char pad3c[0xC];
} Position;

extern int rand(void);
extern int func_112E68(void);
extern int func_114DC0(Player *player, int index);
extern Player *func_112CE8(unsigned int index);
extern unsigned int D_002DF960;
extern Position D_002DF688[];
extern const float D_001CF858;

int func_1149B0(Player *player)
{
    int candidates[10];
    int count = 0;
    unsigned int i;

    if (func_112E68()) {
        int index;
        int n = D_002DF960;

        index = n != 0 ? rand() % n : 0;
        while (!func_114DC0(player, index)) {
            n = D_002DF960;
            index = n != 0 ? rand() % n : 0;
        }
        return index;
    }

    for (i = 0; i < D_002DF960; i++) {
        if (func_114DC0(player, i)) {
            Position *position = &D_002DF688[i];
            float distance = D_001CF858;
            unsigned int j;

            for (j = 0; j < 2; j++) {
                Player *other = func_112CE8(j);

                if (other && other->active && other != player) {
                    float dx = position->x - other->x;
                    float dz = position->z - other->z;
                    float squared = dx * dx + dz * dz;

                    if (squared < distance)
                        distance = squared;
                }
            }
            if (distance > 625.0f)
                candidates[count++] = i;
        }
    }

    if (count == 0)
        return -0x5431300;
    return candidates[rand() % count];
}
