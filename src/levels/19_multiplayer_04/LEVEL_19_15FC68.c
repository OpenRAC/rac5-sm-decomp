/* RAC5 role
 * Symbol: func_15FC68
 * Name: SetupMushroomCloud
 * Kind: descriptive
 * Subsystem: Moby classes / MushroomCloud
 * Confidence: high
 * Behavior: Level setup of the mushroom cloud. It writes two texture numbers
 *   into two particle keys, registers a particle group for each key with the
 *   same draw and update routines and a record size of 72 bytes, and stores
 *   the two group handles. It then looks up a sound and, when it exists, sets
 *   its two distances to 12 and 50.
 * Evidence: The class table names this slot MushroomCloud::level_setup.
 *   func_0879E0 fills a particle key and func_087BB8 returns the group for it,
 *   and func_107538 finds a sound by its signature. That the two floats at
 *   0x18 and 0x1C of the sound are its near and far distance is inferred from
 *   their use elsewhere.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x15FC68; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x15FC68 */
struct Link;
struct RenderContext;

typedef struct {
    char pad00[0x18];
    float near_distance;
    float far_distance;
} Sound;

extern int D_0024E3C0[];
extern unsigned int D_001BF0A4;
extern unsigned int D_001BF0A8;
extern struct { Sound *value; } D_001BF0AC;
extern int D_002E5908;
extern int D_002E590C;

extern int func_1600C8(void *packet, int capacity, struct Link *link, const struct RenderContext *context);
extern void func_15FD90(struct Link *link);
extern void func_0879E0(unsigned int *record, unsigned int first, unsigned int second, int third, int fourth, int fifth, unsigned int sixth);
extern int func_087BB8(const void *key_data);
extern Sound *func_107538(unsigned int signature);

void func_15FC68(void)
{
    unsigned int first[4];
    unsigned int second[4];

    D_001BF0A4 = (D_001BF0A4 & 0xF800FFFF) | (D_0024E3C0[4] << 16);
    D_001BF0A8 = (D_001BF0A8 & 0xF800FFFF) | (D_0024E3C0[1] << 16);
    func_0879E0(first, D_001BF0A4, (unsigned int)func_1600C8, 0x48, 0, -1, (unsigned int)func_15FD90);
    func_0879E0(second, D_001BF0A8, (unsigned int)func_1600C8, 0x48, 0, -1, (unsigned int)func_15FD90);
    D_002E5908 = func_087BB8(first);
    D_002E590C = func_087BB8(second);
    D_001BF0AC.value = func_107538(0x6F4AE907);
    if (D_001BF0AC.value != 0) {
        D_001BF0AC.value->near_distance = 12.0f;
        D_001BF0AC.value->far_distance = 50.0f;
    }
}
