/* RAC5 role
 * Symbol: func_02E598
 * Name: FitWeaponToBody
 * Kind: descriptive
 * Subsystem: Player / Model pose
 * Confidence: medium
 * Behavior: Fits the held model of a player to the pose of the body. When
 *   the held model exists and the flag is set, it resets the time of its
 *   animation, fills 32 matrices from the bone list of its part, using the
 *   bone table of the current body variant when there is one, and gives the
 *   matrices, the player and the callback func_02E390 to the animation. It
 *   then does the same for the other parts with func_02E420.
 * Evidence: func_0706A0 copies one matrix per bone through an optional index
 *   table. LEVEL_01:0x039E08 calls this function from an animation callback.
 *   That the model at 0x5A4 is the held weapon is inferred, not proven.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x02E598, LEVEL_21.REL + 0x02E598; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x02E598 */
/* LEVEL_01.REL:0x039CD0 -- fits the weapon model of a player to the pose of the player's body and then does the same for the other parts. */
typedef struct {
    float m[12];
} Mat;

typedef struct {
    char pad00[0x10];
    unsigned char *bones;
    unsigned char *remap;
} Part;

typedef struct {
    char pad00[0x20];
    Part *parts[1];
} Skeleton;

typedef struct {
    char pad00[4];
    Skeleton *skeleton;
    char pad08[0x2C];
} Entry;

typedef struct {
    char pad00[4];
    Entry *entries;
} Model;

typedef struct Player Player;
typedef struct Body Body;

typedef struct {
    char pad00[0xC];
    int variant;
    char pad10[0xC4];
    void (*callback)(Body *body);
    Player *owner;
    char padDC[8];
    Mat *matrices;
} Animation;

struct Body {
    char pad00[0x40];
    Model *model;
    unsigned char entry;
    char pad45[3];
    Animation *animation;
};

struct Player {
    char pad000[0x59C];
    Body *body;
    char pad5A0[4];
    Body *weapon;
    char pad5A8[0x425];
    unsigned char fitted;
    char pad9CE[0x622];
    Mat matrices[32];
};

extern void func_02E390(Body *body);
extern void func_02E420(Player *player, Body *body);
extern void func_0708B8(char *animation, int value);
extern int func_0706A0(Part *part, unsigned char *remap, Mat *out, unsigned int first, int flag);

static inline Entry *GetEntry(Body *body)
{
    return &body->model->entries[body->entry];
}

void func_02E598(Body *source, Player *player)
{
    if (player->weapon != 0 && player->fitted) {
        Entry *weapon = GetEntry(player->weapon);
        Entry *body = GetEntry(player->body);
        int variant = player->body->animation->variant;

        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
            func_0708B8((char *)player->weapon->animation, 0);
            if (weapon->skeleton->parts[0]->bones != 0) {
                if (variant == 0) {
                    func_0706A0(weapon->skeleton->parts[0], 0, player->matrices, 32, 1);
                } else {
                    func_0706A0(weapon->skeleton->parts[0], body->skeleton->parts[variant]->remap, player->matrices, 32, 1);
                }
                player->weapon->animation->callback = func_02E390;
                player->weapon->animation->owner = player;
                player->weapon->animation->matrices = player->matrices;
            }
        } while (0);
    }
    func_02E420(player, source);
}
