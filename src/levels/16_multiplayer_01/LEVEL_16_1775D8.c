/* RAC5 role
 * Symbol: func_1775D8
 * Name: SiloDoors_Update
 * Kind: descriptive
 * Subsystem: Multiplayer / Silo doors
 * Confidence: high
 * Behavior: Update of the silo doors. In state 1 it waits until the target
 *   object is finished, ends the barrier, announces to both players which team
 *   can escape and goes to state 0. In state 0 it draws a cone effect at the
 *   doors while the first linked object holds a value, and when the identifier
 *   of that object is registered, or the trigger zone reaches its needed value
 *   in the normal mode, it goes back to state 1, starts the counter, prepares
 *   the camera path and plays a sound at the ship. In state 2 it flies the
 *   ship and the camera along their paths, closes the round for both players
 *   and enters state 3 when the camera path ends. State 3 only keeps the ship
 *   position and the players.
 * Evidence: The class table names this body SiloDoors::update. The two names
 *   D_001D8268 and D_001D8280 are the texts mp24_blue_escape and
 *   mp23_red_escape. func_1361B0 looks an identifier up in a global list,
 *   func_177F88 flies a body along a path, func_177990 moves the path camera
 *   and func_178618 prepares it. The exact meaning of the timed calls with
 *   5000 is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1775D8; one complete USA placement
 */

/* LEVEL_16.REL:0x1775D8 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct ConeEffect {
    void *source;
    float angle;
    float radius;
    void *definition;
} ConeEffect;

typedef struct Actor Actor;

typedef struct Doors {
    Actor *engine;
    Actor *barrier;
    Actor *target;
    Actor *ship;
    char pad_10[0xC];
    int team;
    unsigned int needed;
    char pad_24[0x24];
    int counter;
    char *queue;
} Doors;

struct Actor {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[9];
    unsigned char state;
    char pad_46[0xE];
    Doors *doors;
    int *work;
    int id;
};

typedef struct Sound {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

extern const char D_001D8268[];
extern const char D_001D8280[];
extern char D_002E5AB8[];
extern unsigned int D_002E5AF8;
extern Sound *D_001BE304;

extern void func_0008E8(int wide);
extern void func_073518(Actor *actor, Sound *sound, void **handle, int loop, int a, int b, int priority, int c, float volume, float pitch, float near, float far);
extern void func_0A1EF0(int index);
extern void func_0A5FA8(int time);
extern void func_0A7F48(int index, const char *name, int id);
extern void func_0D1960(unsigned int *key, ConeEffect *effect, int count, float a, float b);
extern void func_0DAC90(unsigned int index, Vec3 *pos);
extern unsigned int func_112E38(void);
extern int func_112E48(void);
extern void func_116930(int index);
extern void func_117D48(unsigned int time);
extern void func_118608(int time);
extern void func_11D978(float a, float b, int index);
extern void func_11DC28(unsigned int time);
extern int func_1361B0(int id);
extern int func_1599A8(char *queue, unsigned int value);
extern void func_159F48(void *item);
extern int func_168B80(Actor *actor);
extern int func_177990(Actor *self);
extern int func_177F60(Actor *self);
extern void func_177F88(Actor *self);
extern void func_178618(Actor *self);

#define ANNOUNCE(player, name, sound) do { func_0A7F48(player, name, sound); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 8 bytes shorter */

static __inline__ void DrawCone(unsigned int *key, ConeEffect *effect, int count)
{
    func_0D1960(key, effect, count, 0.0f, 0.0f);
}

static __inline__ void ResetPlayers(void)
{
    unsigned int i;

    for (i = 0; i < 2; i++)
        func_116930(i);
}

static __inline__ void PlayShipSound(const Doors *doors)
{
    Sound *sound = D_001BE304;

    if (sound != 0)
        func_073518(doors->ship, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

void func_1775D8(Actor *self)
{
    Doors *doors = self->doors;

    if (self->state == 1) {
        if (func_168B80(doors->target)) {
            int i;

            func_159F48(doors->barrier);
            for (i = 0; i < 2; i++) {
                if (doors->team != 0 && func_112E48())
                    ANNOUNCE(i, D_001D8268, 0x682);
                else
                    ANNOUNCE(i, D_001D8280, 0x681);
            }
            self->state = 0;
        }
    } else if (self->state == 0) {
        Actor *engine = doors->engine;

        if (engine->work[0] != 0) {
            ConeEffect effect;
            unsigned int key[2];

            effect.source = self;
            effect.angle = 0.5235988f;
            effect.definition = D_002E5AB8;
            effect.radius = 6.5f;
            key[0] = D_002E5AF8;
            key[1] = 0;
            DrawCone(key, &effect, 2);
        }
        if (func_1361B0(engine->id) || (func_112E38() && func_1599A8(doors->queue, doors->needed))) {
            self->state = 1;
            func_11D978(1.0f, 1.0f, doors->counter);
            func_178618(self);
            PlayShipSound(doors);
        }
    } else if (self->state == 2) {
        int i;

        func_0008E8(1);
        ResetPlayers();
        func_177F88(self);
        func_0DAC90(0, &doors->ship->pos);
        func_0A5FA8(5000);
        func_11DC28(5000);
        func_118608(5000);
        func_117D48(5000);
        for (i = 0; i < 2; i++)
            func_0A1EF0(i);
        if (func_177990(self) && !func_177F60(self))
            self->state = 3;
    } else if (self->state == 3) {
        func_0DAC90(0, &doors->ship->pos);
        ResetPlayers();
    }
}
