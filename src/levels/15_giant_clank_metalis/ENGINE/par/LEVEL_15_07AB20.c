/* RAC5 role
 * Symbol: func_07AB20
 * Name: FindOrCreateRecordNearCursor
 * Kind: descriptive
 * Subsystem: Particles / Record cache
 * Confidence: high
 * Behavior: Looks for the cached record whose first four words equal the
 *   given key, scanning from the last hit D_0014B0E8 to the end of the cache
 *   and then backward from the record before it. When no record matches it
 *   asks func_07A848 to create one. The index found or created becomes the new
 *   last hit, except when creation returns -1, and is returned.
 * Evidence: Records are 40 bytes in D_001B030C, whose count word is also
 *   read as part of the manager D_001B02D0. The neighbour function at 0x096B20
 *   makes the same comparison without a cursor. The meaning of the second
 *   argument 1 of func_07A848 is not established; it is read as permission to
 *   reuse an old record.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x07AB20; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x07AB20 */
typedef struct Record {
    unsigned int key[4];
    unsigned char rest[24];
} Record;

typedef struct Cache {
    Record records[256];
    int count;
} Cache;

typedef struct Manager {
    char pad0000[0x3C];
    Cache cache;
} Manager;

extern int D_0014B0E8;
extern Manager D_001B02D0;
extern Cache D_001B030C;

extern int func_07A848(const void *key, int recycle);

static __inline__ int FindRecord(const unsigned int *key, int cursor)
{
    Record *record = &D_001B030C.records[cursor];
    Record *end = record + D_001B030C.count;

    for (; record != end; ++record) {
        if (key[0] == record->key[0] && key[1] == record->key[1] && key[2] == record->key[2] && key[3] == record->key[3]) {
            return record - D_001B030C.records;
        }
    }
    end = &D_001B030C.records[-1];
    record = &end[cursor];
    for (; record != end; --record) {
        if (key[0] == record->key[0] && key[1] == record->key[1] && key[2] == record->key[2] && key[3] == record->key[3]) {
            return record - D_001B030C.records;
        }
    }
    return D_001B02D0.cache.count;
}

int func_07AB20(const void *key)
{
    int index = FindRecord(key, D_0014B0E8);

    int created;

    if (index != D_001B02D0.cache.count) {
        D_0014B0E8 = index;
        return index;
    }
    created = func_07A848(key, 1);
    if (created != -1) {
        D_0014B0E8 = created;
    }
    return created;
}
