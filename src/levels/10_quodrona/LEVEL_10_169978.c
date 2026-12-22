/* RAC5 role
 * Symbol: func_169978
 * Name: SpawnFromTemplate
 * Kind: descriptive
 * Subsystem: Moby / Spawning
 * Confidence: medium
 * Behavior: Searches a table that ends with key 0 for the class key of a
 *   template and takes an alpha byte and a setup function from the entry. It
 *   creates the object at the holder and stores it in the holder's record.
 *   When the setup function rejects it, the object is destroyed, the record is
 *   cleared and 0 is returned; otherwise flag 0x10 is set on the object, the
 *   holder enters state 1 and the object is returned.
 * Evidence: func_169A58 creates an object from a template, a transform and
 *   an alpha, func_07CCA0 tears an object down and func_169818 switches the
 *   holder's state. The caller at 0x169EB8 steps through a list of templates
 *   and advances only when the result is not 0. What the table entries
 *   D_00229638 stand for is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x169978; one complete USA placement
 */

/* LEVEL_10.REL:0x169978 */
typedef struct Thing {
    char pad00[0x64];
    unsigned int flags;
} Thing;

typedef struct Entry {
    int key;
    int (*setup)(Thing *thing);
    unsigned char alpha;
    char pad09[3];
} Entry;

typedef struct Record {
    char pad00[8];
    Thing *thing;
} Record;

typedef struct Holder {
    char pad00[0x58];
    Record *record;
} Holder;

typedef struct Class {
    char pad00[0x24];
    int key;
} Class;

typedef struct Template {
    char pad00[0x40];
    Class *cls;
} Template;

extern Entry D_00229638[];

extern Thing *func_169A58(Template *source, Holder *holder, int alpha);
extern void func_169818(Holder *holder, unsigned char state);
extern void func_07CCA0(Thing *thing, int notify);

Thing *func_169978(Holder *holder, Template *source)
{
    int alpha = 0;
    int i = 0;
    int (*setup)(Thing *) = 0;
    Record *record = holder->record;
    int key = source->cls->key;

    while (D_00229638[i].key != 0) {
        if (D_00229638[i].key == key) {
            alpha = D_00229638[i].alpha;
            setup = D_00229638[i].setup;
            break;
        }
        i++;
    }
    record->thing = func_169A58(source, holder, alpha);
    if (record->thing != 0) {
        if (setup != 0 && !setup(record->thing)) {
            func_07CCA0(record->thing, 1);
            record->thing = 0;
            return 0;
        }
        record->thing->flags |= 0x10;
        func_169818(holder, 1);
    }
    return record->thing;
}
