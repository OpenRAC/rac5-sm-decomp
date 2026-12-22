/* RAC5 role
 * Symbol: func_1A5988
 * Name: ActivateShakeyBush
 * Kind: descriptive
 * Subsystem: Environment / Shakey bush
 * Confidence: medium
 * Behavior: Turns the link of the object's record from an offset into an
 *   address when it is set, or clears it when the target is not valid. When
 *   the selected entry of the object's table is not busy it fills the global
 *   effect settings D_00397070 with mode 4, the color D_00217E78, 0.4 and 1.0,
 *   marks the request D_00397098 active and sets a rate of 0.5 in the entry.
 *   It then copies the 64-byte transform of the object into the record and
 *   returns 1.
 * Evidence: The body is ShakeyBush::activate in the class table. D_00206D94
 *   is added to the stored link as in other relocation steps. That the two
 *   values 0.4 and 1.0 are a duration and a scale and that D_00217E78 is a
 *   color is inferred, not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1A5988; one complete USA placement
 */

/* LEVEL_01.REL:0x1A5988 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    Vec4 rows[4];
} Matrix;

typedef struct EffectSettings {
    int mode;
    Vec4 color;
    float duration;
    float scale;
} EffectSettings;

typedef struct EffectRequest {
    unsigned char active;
    char pad_01[3];
    EffectSettings *settings;
} EffectRequest;

typedef struct Entry {
    char pad_00[0x10];
    int busy;
    char pad_14[0x14];
    float rate;
    char pad_2C[8];
} Entry;

typedef struct EntryTable {
    char pad_00[4];
    Entry *entries;
} EntryTable;

typedef struct Link {
    char pad_00[0x40];
    int valid;
} Link;

typedef struct Record {
    Matrix transform;
    char pad_40[0xC];
    int link;
} Record;

typedef struct Object {
    Matrix transform;
    EntryTable *table;
    unsigned char selected;
    char pad_45[0xF];
    Record *record;
} Object;

extern char *D_00206D94;
extern Vec4 D_00217E78;
extern EffectSettings D_00397070;
extern EffectRequest D_00397098;

static __inline__ void Set(Vec4 *d, float x, float y, float z, float w)
{
    d->x = x;
    d->y = y;
    d->z = z;
    d->w = w;
}

int func_1A5988(Object *object)
{
    Record *record = object->record;

    if (record->link != 0) {
        char *link = D_00206D94 + record->link;

        if (((Link *)link)->valid == 0) {
            record->link = 0;
        } else {
            record->link = (int)link;
        }
    }
    if (object->table->entries[object->selected].busy == 0) {
        D_00397098.active = 1;
        D_00397098.settings = &D_00397070;
        D_00397070.mode = 4;
        D_00397070.duration = 0.4f;
        D_00397070.scale = 1.0f;
        Set(&D_00397070.color, D_00217E78.x, D_00217E78.y, D_00217E78.z, D_00217E78.w);
        object->table->entries[object->selected].rate = 0.5f;
    }
    record->transform.rows[2].x = object->transform.rows[2].x;
    record->transform.rows[2].y = object->transform.rows[2].y;
    record->transform.rows[2].z = object->transform.rows[2].z;
    record->transform.rows[2].w = object->transform.rows[2].w;
    record->transform.rows[0].x = object->transform.rows[0].x;
    record->transform.rows[0].y = object->transform.rows[0].y;
    record->transform.rows[0].z = object->transform.rows[0].z;
    record->transform.rows[0].w = object->transform.rows[0].w;
    record->transform.rows[1].x = object->transform.rows[1].x;
    record->transform.rows[1].y = object->transform.rows[1].y;
    record->transform.rows[1].z = object->transform.rows[1].z;
    record->transform.rows[1].w = object->transform.rows[1].w;
    record->transform.rows[3].x = object->transform.rows[3].x;
    record->transform.rows[3].y = object->transform.rows[3].y;
    record->transform.rows[3].z = object->transform.rows[3].z;
    record->transform.rows[3].w = object->transform.rows[3].w;
    return 1;
}
