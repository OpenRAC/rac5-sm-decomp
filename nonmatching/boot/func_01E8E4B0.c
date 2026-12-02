typedef unsigned int GdeAddress;

typedef struct {
    GdeAddress words[3];
    GdeAddress offset;
} GdeArrayItem;

typedef struct {
    GdeAddress reserved[2];
    GdeAddress field08, field0c, field10, field14;
} GdeSection;

typedef struct {
    unsigned int format;
    unsigned int item_count;
    unsigned int fields[3];
    GdeAddress items;
    GdeAddress section_offsets[6];
    unsigned int fields30[2];
    GdeAddress field38;
} GdeFixups;

typedef struct {
    unsigned int version;
    unsigned int format;
    unsigned int field08;
    GdeAddress field0c;
    unsigned int field10;
    GdeAddress field14;
    unsigned int field18;
    GdeAddress fixups;
    GdeAddress sections[6];
} GdeHeader;

/* Rebase the stored 32-bit offsets in a skin GDE header. */
int func_01E8E4B0(GdeHeader *header)
{
    GdeAddress base = (GdeAddress)header;
    GdeAddress *sections;
    GdeAddress *offsets;
    GdeFixups *fixups;
    unsigned int i;

    if (header->version != 0x10001 || header->fixups == 0 ||
        header->field0c == 0 || header->field14 == 0)
        return 0;
    sections = (GdeAddress *)(base + 0x20);
    if (sections == 0)
        return 0;

    fixups = (GdeFixups *)(base + header->fixups);
    switch (header->format) {
    case 0x10000001:
        if (fixups->format != 2)
            return 0;
        break;
    case 0x10000007:
        if (fixups->format != 1)
            return 0;
        break;
    default:
        return 0;
    }
    header->fixups = (GdeAddress)fixups;
    offsets = fixups->section_offsets;
    fixups->field38 += base;
    fixups->items += base;
    for (i = 0; i < fixups->item_count; ++i)
        ((GdeArrayItem *)fixups->items)[i].offset += base;

    for (i = 0; i < 6; ++i, ++sections, ++offsets) {
        GdeAddress offset = *offsets;
        *offsets = offset == 0 ? 0 : base + offset;
        if (*sections != 0) {
            *sections += base;
            ((GdeSection *)*sections)->field0c += base;
            if (((GdeSection *)*sections)->field10 != 0)
                ((GdeSection *)*sections)->field10 += base;
            if (((GdeSection *)*sections)->field14 != 0)
                ((GdeSection *)*sections)->field14 += base;
            ((GdeSection *)*sections)->field08 += base;
        }
    }
    header->field0c += base;
    header->field14 += base;
    return 1;
}
