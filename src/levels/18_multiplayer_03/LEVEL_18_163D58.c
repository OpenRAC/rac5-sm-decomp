/* RAC5 role
 * Symbol: func_163D58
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
 *   func_086E78 fills a particle key and func_087050 returns the group for it,
 *   and func_105B48 finds a sound by its signature. That the two floats at
 *   0x18 and 0x1C of the sound are its near and far distance is inferred from
 *   their use elsewhere.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x163D58; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x163D58 */
struct Link;
struct RenderContext;

typedef struct {
    char pad00[0x18];
    float near_distance;
    float far_distance;
} Sound;

extern int D_0024E5C0[];
extern unsigned int D_001BF404;
extern unsigned int D_001BF408;
extern struct { Sound *value; } D_001BF40C;
extern int D_002E5620;
extern int D_002E5624;

extern int func_1641B8(void *packet, int capacity, struct Link *link, const struct RenderContext *context);
extern void func_163E80(struct Link *link);
extern void func_086E78(unsigned int *record, unsigned int first, unsigned int second, int third, int fourth, int fifth, unsigned int sixth);
extern int func_087050(const void *key_data);
extern Sound *func_105B48(unsigned int signature);

void func_163D58(void)
{
    unsigned int first[4];
    unsigned int second[4];

    D_001BF404 = (D_001BF404 & 0xF800FFFF) | (D_0024E5C0[4] << 16);
    D_001BF408 = (D_001BF408 & 0xF800FFFF) | (D_0024E5C0[1] << 16);
    func_086E78(first, D_001BF404, (unsigned int)func_1641B8, 0x48, 0, -1, (unsigned int)func_163E80);
    func_086E78(second, D_001BF408, (unsigned int)func_1641B8, 0x48, 0, -1, (unsigned int)func_163E80);
    D_002E5620 = func_087050(first);
    D_002E5624 = func_087050(second);
    D_001BF40C.value = func_105B48(0x6F4AE907);
    if (D_001BF40C.value != 0) {
        D_001BF40C.value->near_distance = 12.0f;
        D_001BF40C.value->far_distance = 50.0f;
    }
}
