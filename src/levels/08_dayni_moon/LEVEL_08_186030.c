/* RAC5 role
 * Symbol: func_186030
 * Name: DrawElectroTorso
 * Kind: descriptive
 * Subsystem: Moby classes / EnemyElectroTorso
 * Confidence: high
 * Behavior: Draw callback of the enemy. It draws the health sprite above the
 *   object with a size of health / 20, then the motion effect, the swinging
 *   part, the muzzle glow, the damage smoke and the beam flare.
 * Evidence: The activation function LEVEL_04:0x17A1C8 stores this function
 *   in the class callbacks and sets the health to 20. func_035D10 draws a
 *   sprite above an object, func_208B08 updates the muzzle glow, func_21AEB8
 *   shows damage from a health fraction and func_209AF8 draws the flare. The
 *   meaning of func_20ED60 is taken from its use of a vector and a fade only.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x186030; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x186030 */
/* LEVEL_04.REL:0x17A970 -- draw step of an enemy: health bar, motion trail, part, muzzle glow and damage effects. */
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
} D_002576AC;
extern struct {
    int value;
} D_00278B18;
extern char D_0026BAB8[];
extern char D_00278B80[];

extern void func_035D10(Object *object, int sprite, float size, float height);
extern void func_20ED60(void *motion, int object, void *settings);
extern void func_035B08(State *data, int object, Object *part, float *swing, int joint);
extern void func_208B08(State *data, Object *object, char *table, int kind);
extern void func_21AEB8(void *damage, Object *part, Object *source, float health, float scale);
extern void func_209AF8(State *data, Object *object);

void func_186030(Object *object)
{
    State *data = object->data;
    float fraction;

    fraction = data->health / 20.0f;
    func_035D10(object, data->sprite, fraction, D_002576AC.value);
    func_20ED60(data->motion, (int)object, D_00278B80);
    func_035B08(data, (int)object, data->part, &data->swing, D_00278B18.value);
    func_208B08(data, object, D_0026BAB8, 1);
    func_21AEB8(data->damage, data->part, object, data->health / 20.0f, object->height);
    func_209AF8(data, object);
}
