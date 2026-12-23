/* RAC5 role
 * Symbol: func_1576E8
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
 *   func_087F70 fills a particle key and func_088148 returns the group for it,
 *   and func_106410 finds a sound by its signature. That the two floats at
 *   0x18 and 0x1C of the sound are its near and far distance is inferred from
 *   their use elsewhere.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1576E8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1576E8 */
struct Link;
struct RenderContext;

typedef struct {
    char pad00[0x18];
    float near_distance;
    float far_distance;
} Sound;

extern int D_0023F540[];
extern unsigned int D_001B13F4;
extern unsigned int D_001B13F8;
extern struct { Sound *value; } D_001B13FC;
extern int D_002D67C8;
extern int D_002D67CC;

extern int func_157B48(void *packet, int capacity, struct Link *link, const struct RenderContext *context);
extern void func_157810(struct Link *link);
extern void func_087F70(unsigned int *record, unsigned int first, unsigned int second, int third, int fourth, int fifth, unsigned int sixth);
extern int func_088148(const void *key_data);
extern Sound *func_106410(unsigned int signature);

void func_1576E8(void)
{
    unsigned int first[4];
    unsigned int second[4];

    D_001B13F4 = (D_001B13F4 & 0xF800FFFF) | (D_0023F540[4] << 16);
    D_001B13F8 = (D_001B13F8 & 0xF800FFFF) | (D_0023F540[1] << 16);
    func_087F70(first, D_001B13F4, (unsigned int)func_157B48, 0x48, 0, -1, (unsigned int)func_157810);
    func_087F70(second, D_001B13F8, (unsigned int)func_157B48, 0x48, 0, -1, (unsigned int)func_157810);
    D_002D67C8 = func_088148(first);
    D_002D67CC = func_088148(second);
    D_001B13FC.value = func_106410(0x6F4AE907);
    if (D_001B13FC.value != 0) {
        D_001B13FC.value->near_distance = 12.0f;
        D_001B13FC.value->far_distance = 50.0f;
    }
}
