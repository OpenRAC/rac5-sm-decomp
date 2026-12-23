/* RAC5 role
 * Symbol: func_1669E0
 * Name: PickUpPowerCell
 * Kind: descriptive
 * Subsystem: Multiplayer / Power cell
 * Confidence: medium
 * Behavior: Gives the power cell to a player. The cell and the player are
 *   linked to each other, the state byte of the cell becomes 3, its matrix is
 *   scaled by one half, the pick-up of the player is counted, bit 0 of the
 *   body flags is set and a sound is played at the cell when it is loaded.
 *   Without a player nothing happens.
 * Evidence: LEVEL_16:0x1668E8 calls it for the first player within 1.6 units
 *   of the cell, and LEVEL_16:0x1663E8, which drops the cell, scales by two
 *   and clears the same holder. func_0380F8 stores the cell in the player,
 *   func_1040F8 multiplies the matrix, func_117290 increments a counter chosen
 *   by a word of the player and func_073518 plays the sound at D_001BE014. The
 *   meaning of flag bit 0 is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1669E0; one complete USA placement
 */

/* LEVEL_16.REL:0x1669E0 */
struct Vec3 {
    float x, y, z;
};

struct Matrix3 {
    union {
        float m[3][3];
        struct {
            Vec3 right;
            Vec3 up;
            Vec3 forward;
        };
    };
};

struct Player;

struct Body {
    Player *holder;
    char pad04[0x3C];
    unsigned int flags;
};

struct Cell {
    char pad00[0x45];
    char state;
    char pad46[0x12];
    Body *body;
};

struct Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
};

struct SoundSlot {
    Sound *sound;
};

extern "C" {
extern SoundSlot D_001BE014;

extern void func_0380F8(Player *player, Cell *cell);
extern void func_1040F8(Cell *out, Cell *cell, Matrix3 *matrix);
extern void func_117290(Player *player);
extern void func_073518(Cell *cell, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0,
                        float volume, float pitch, float near, float far);

void func_1669E0(Cell *cell, Player *player);
}

static __inline__ void ScaleCell(Cell *cell, float scale)
{
    Matrix3 matrix = { { { { scale, 0.0f, 0.0f }, { 0.0f, scale, 0.0f }, { 0.0f, 0.0f, scale } } } };

    func_1040F8(cell, cell, &matrix);
}

void func_1669E0(Cell *cell, Player *player)
{
    Body *body = cell->body;
    Sound *sound;

    if (player != 0) {
        func_0380F8(player, cell);
        body->holder = player;
        cell->state = 3;
        ScaleCell(cell, 0.5f);
        func_117290(player);
        body->flags |= 1;
        sound = D_001BE014.sound;
        if (sound != 0)
            func_073518(cell, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
    }
}
