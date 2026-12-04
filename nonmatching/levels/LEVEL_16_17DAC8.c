/* USA LEVEL_16 17DAC8. Pinned GNU EE links 160 of 164 bytes.
 * Thirteen words differ starting at +0x38, first a branch displacement.
 * Reopen with evidence for the loop-latch alignment and the message setter ABI.
 */
typedef struct Region Region;

typedef struct ObjectiveLinks {
    Region *entrance;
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
extern Player *func_112CE8(unsigned int playerIndex);
extern int func_0A1F18(int row, int message);
extern int func_0763F8(const Region *region, const float *position);
extern int func_0A2180(int row, const char *objective, int message, unsigned int color);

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
