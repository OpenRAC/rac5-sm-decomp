/* RAC5 role
 * Symbol: func_158000
 * Name: InitCrossbowShotEffect
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Sets up the shot effect with the supplied value, color 0xFF2040FF, scale
 *   three and alpha 0.4. Sets both position components to 2.4 and the time to about
 *   1.67.
 * Evidence: CrossbowShot_Create calls this initializer. D_001DACA0 supplies the shared
 *   handle and the position calculation uses the 30/25 ratio.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x1592E0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned int u32;
typedef struct {
    u32 value;
    u32 color;
    float position_x;
    float position_y;
    u32 reserved_10;
    float scale;
    u32 reserved_18;
    float time;
    float size;
    u32 reserved_24;
    u32 reserved_28;
    float alpha;
    u32 handle;
} Record;

extern u32 D_001DACA0[];

void func_158000(Record *record, u32 value)
{
    record->size = 1.2f;
    record->value = value;
    record->color = 0xff2040ffu;
    record->position_y = record->position_x = (2.0f * STEP);
    record->scale = 3.0f;
    record->time = 1.6666999f;
    record->reserved_10 = 0;
    record->reserved_18 = 0;
    record->reserved_24 = 0;
    record->handle = D_001DACA0[0];
    record->alpha = 0.4f;
    record->reserved_28 = 0;
}
