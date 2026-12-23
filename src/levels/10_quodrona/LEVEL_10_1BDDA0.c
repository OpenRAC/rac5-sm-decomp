/* RAC5 role
 * Symbol: func_1BDDA0
 * Name: SkillPointL10_Update
 * Kind: descriptive
 * Subsystem: Progress / Skill points
 * Confidence: high
 * Behavior: Advances two independent skill point trackers of the level. The
 *   first starts when the hero enters an area; it is awarded when the counter
 *   of the tracker goes above 40 and fails when the hero leaves the area. The
 *   second starts its clock when the hero enters a start area; it is awarded
 *   when the hero reaches the finish area and fails when 0xC4F time units have
 *   passed. An award shows the message 0x2B8 and sets the bit 4 or 5 of the
 *   entry 0x7B.
 * Evidence: Class callback SkillPoint_L10::update. The activate callback of
 *   the class relocates the three area pointers and sets the two state bytes
 *   from the same bits of entry 0x7B. func_084D08 tests a point against a
 *   volume. What the counter at offset 8 counts is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1BDDA0; one complete USA placement
 */

/* LEVEL_10.REL:0x1BDDA0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Hero;

typedef struct {
    char pad00[0x59C];
    Hero *hero;
} Player;

typedef struct {
    const struct TriggerVolume *arena;
    const struct TriggerVolume *start;
    const struct TriggerVolume *finish;
} Areas;

typedef struct {
    char pad00[0x54];
    Areas *areas;
} Object;

typedef struct {
    unsigned int start_time;
    char pad04[4];
    unsigned char count;
    char pad09[3];
    unsigned char arena_state;
    unsigned char race_state;
} Progress;

extern Progress D_0023A330;
extern Player D_0023E540;
extern unsigned int D_001FCFB8;
extern char D_002314F8[];

extern int func_084D08(const struct TriggerVolume *volume, const float *point);
extern void func_0BA2B0(void *text, void *message);
extern void func_026DB0(int index, unsigned char value, unsigned char bit);

static __inline__ void Award(int bit)
{
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
        func_0BA2B0(D_002314F8, (void *)0x2B8);
        func_026DB0(0x7B, 0xFF, bit);
    } while (0);
}

void func_1BDDA0(Object *object)
{
    Areas *areas = object->areas;
    Player *player = &D_0023E540;

    switch (D_0023A330.arena_state) {
    case 0:
        break;
    case 1:
        if (func_084D08(areas->arena, &player->hero->position.x))
            D_0023A330.arena_state = 2;
        break;
    case 2:
        if (D_0023A330.count > 40) {
            Award(4);
            D_0023A330.arena_state = 0x40;
        }
        if (!func_084D08(areas->arena, &player->hero->position.x))
            D_0023A330.arena_state = 0x80;
        break;
    case 0x40:
    case 0x80:
        break;
    }
    switch (D_0023A330.race_state) {
    case 0:
        break;
    case 1:
        if (func_084D08(areas->start, &player->hero->position.x)) {
            D_0023A330.race_state = 2;
            D_0023A330.start_time = D_001FCFB8;
        }
        break;
    case 2:
        if (func_084D08(areas->finish, &player->hero->position.x)) {
            Award(5);
            D_0023A330.race_state = 0x40;
        } else if (D_001FCFB8 - D_0023A330.start_time >= 0xC4F) {
            D_0023A330.race_state = 0x80;
        }
        break;
    case 0x40:
    case 0x80:
        break;
    }
}
