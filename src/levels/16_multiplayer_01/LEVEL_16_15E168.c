/* RAC5 role
 * Symbol: func_15E168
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
 *   func_087530 fills a particle key and func_087708 returns the group for it,
 *   and func_106E98 finds a sound by its signature. That the two floats at
 *   0x18 and 0x1C of the sound are its near and far distance is inferred from
 *   their use elsewhere.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x15E168; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x15E168 */
struct Link;
struct RenderContext;

typedef struct {
    char pad00[0x18];
    float near_distance;
    float far_distance;
} Sound;

extern int D_0024E240[];
extern unsigned int D_001BDDEC;
extern unsigned int D_001BDDF0;
extern struct { Sound *value; } D_001BDDF4;
extern int D_002E5348;
extern int D_002E534C;

extern int func_15E5C8(void *packet, int capacity, struct Link *link, const struct RenderContext *context);
extern void func_15E290(struct Link *link);
extern void func_087530(unsigned int *record, unsigned int first, unsigned int second, int third, int fourth, int fifth, unsigned int sixth);
extern int func_087708(const void *key_data);
extern Sound *func_106E98(unsigned int signature);

void func_15E168(void)
{
    unsigned int first[4];
    unsigned int second[4];

    D_001BDDEC = (D_001BDDEC & 0xF800FFFF) | (D_0024E240[4] << 16);
    D_001BDDF0 = (D_001BDDF0 & 0xF800FFFF) | (D_0024E240[1] << 16);
    func_087530(first, D_001BDDEC, (unsigned int)func_15E5C8, 0x48, 0, -1, (unsigned int)func_15E290);
    func_087530(second, D_001BDDF0, (unsigned int)func_15E5C8, 0x48, 0, -1, (unsigned int)func_15E290);
    D_002E5348 = func_087708(first);
    D_002E534C = func_087708(second);
    D_001BDDF4.value = func_106E98(0x6F4AE907);
    if (D_001BDDF4.value != 0) {
        D_001BDDF4.value->near_distance = 12.0f;
        D_001BDDF4.value->far_distance = 50.0f;
    }
}
