/* USA LEVEL_01.REL at 0x12B9A0. Retained C candidate.
 * Pinned link: 384 of 404 bytes, 88 differing words, first at +0x10.
 * Reopen when this check is possible. Verify which block fields are reloaded after the in-place pointer fixups.
 */
typedef unsigned int Word;

typedef struct {
    Word unused[3];
    Word data;
} ModelChunk;

typedef struct {
    Word kind;
    Word count;
    Word pad_08[3];
    Word chunks;
    Word optional[6];
    Word pad_30[2];
    Word data;
} ModelSections;

typedef struct {
    Word version;
    Word kind;
    Word pad_08;
    Word vertices;
    Word pad_10;
    Word indices;
    Word pad_18;
    Word sections;
    Word entries[6];
} Model;

int func_12B9A0(Model *model, void *context)
{
    Word base = (Word)model;
    ModelSections *sections;
    Word *entries;
    Word *optional;
    Word i;

    if (model->version != 0x10001 || model->sections == 0 ||
        model->vertices == 0 || model->indices == 0)
        return 0;
    entries = (Word *)(base + 0x20);
    if (entries == 0)
        return 0;

    sections = (ModelSections *)(base + model->sections);
    if (model->kind == 0x10000001) {
        if (sections->kind != 2)
            return 0;
        model->sections = (Word)sections;
        return sections->kind == 2;
    }
    if (model->kind != 0x10000007)
        return 0;

    sections->data += base;
    sections->chunks += base;
    for (i = 0; i < sections->count; ++i)
        ((ModelChunk *)sections->chunks)[i].data += base;

    optional = sections->optional;
    for (i = 0; i < 6; ++i, ++optional, ++entries) {
        *optional = *optional ? base + *optional : 0;
        if (*entries) {
            *entries += base;
            ((Word *)*entries)[3] += base;
            if (((Word *)*entries)[4])
                ((Word *)*entries)[4] += base;
            if (((Word *)*entries)[5])
                ((Word *)*entries)[5] += base;
            ((Word *)*entries)[2] += base;
        }
    }
    model->vertices += base;
    model->indices += base;
    return 1;
}
