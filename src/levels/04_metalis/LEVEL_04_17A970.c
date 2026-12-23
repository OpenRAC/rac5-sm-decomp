/* RAC5 role
 * Symbol: func_17A970
 * Name: DrawElectroTorso
 * Kind: descriptive
 * Subsystem: Moby classes / EnemyElectroTorso
 * Confidence: high
 * Behavior: Draw callback of the enemy. It draws the health sprite above the
 *   object with a size of health / 20, then the motion effect, the swinging
 *   part, the muzzle glow, the damage smoke and the beam flare.
 * Evidence: The activation function LEVEL_04:0x17A1C8 stores this function
 *   in the class callbacks and sets the health to 20. func_032A98 draws a
 *   sprite above an object, func_1E1530 updates the muzzle glow, func_1F0B48
 *   shows damage from a health fraction and func_1E2520 draws the flare. The
 *   meaning of func_1E7190 is taken from its use of a vector and a fade only.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x17A970; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x17A970 */
typedef struct Object Object;

typedef struct {
    char pad000[0xD4];
    Object *part;
    char pad0D8[8];
    char damage[0x18];
    char motion[0x5C];
    float health;
    int sprite;
    float swing;
} State;

struct Object {
    char pad00[0x34];
    float height;
    char pad38[0x20];
    State *data;
};

extern struct {
    float value;
} D_002273AC;
extern struct {
    int value;
} D_00244488;
extern char D_0023A5A8[];
extern char D_002444F0[];

extern void func_032A98(Object *object, int sprite, float size, float height);
extern void func_1E7190(void *motion, int object, void *settings);
extern void func_032890(State *data, int object, Object *part, float *swing, int joint);
extern void func_1E1530(State *data, Object *object, char *table, int kind);
extern void func_1F0B48(void *damage, Object *part, Object *source, float health, float scale);
extern void func_1E2520(State *data, Object *object);

void func_17A970(Object *object)
{
    State *data = object->data;
    float fraction;

    fraction = data->health / 20.0f;
    func_032A98(object, data->sprite, fraction, D_002273AC.value);
    func_1E7190(data->motion, (int)object, D_002444F0);
    func_032890(data, (int)object, data->part, &data->swing, D_00244488.value);
    func_1E1530(data, object, D_0023A5A8, 1);
    func_1F0B48(data->damage, data->part, object, data->health / 20.0f, object->height);
    func_1E2520(data, object);
}
