typedef struct {
    unsigned char pad_000[0x100];
    short kind;
    unsigned char pad_102[0x960 - 0x102];
    unsigned long long flags;
    unsigned long long auxiliary_flags;
    unsigned char pad_970[0x9A0 - 0x970];
    int state;
} Record;

extern void func_06AFC8(char *record);
extern void func_0413E8(char *record);

void func_041418(Record *record)
{
    switch (record->kind) {
    case 0:
        record->flags |= 0x110A300000000ULL;
        record->auxiliary_flags |= 0x50;
        if (record->state != 1)
            func_06AFC8((char *)record);
        break;
    case 1:
        record->flags |= 0x100A200000000ULL;
        record->auxiliary_flags |= 0x50;
        func_0413E8((char *)record);
        break;
    case 2:
    case 0x34:
        record->flags |= 0x110A200000000ULL;
        record->auxiliary_flags |= 0x50;
        func_0413E8((char *)record);
        break;
    case 3:
    case 6:
    case 0x35:
    case 0x47:
        record->flags |= 0x40102000000000ULL;
        func_0413E8((char *)record);
        break;
    case 4:
    case 0x36:
    case 0x40:
        record->flags |= 0x40106000000000ULL;
        func_0413E8((char *)record);
        break;
    case 5:
        record->flags |= 0x10A200000000ULL;
        record->auxiliary_flags |= 0x50;
        func_0413E8((char *)record);
        break;
    case 7:
    case 8:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x1D:
    case 0x3F:
        record->flags |= 0x40000000000000ULL;
        break;
    case 9:
    case 10:
    case 0xB:
    case 0x24:
        record->auxiliary_flags |= 0x50;
        record->flags |= 0x8200000000ULL;
        break;
    case 0xE:
        record->auxiliary_flags |= 0x10;
        record->flags |= 0x40004000000000ULL;
        break;
    case 0xF:
        record->flags |= 0x6000000000ULL;
        record->auxiliary_flags |= 0x10;
        func_0413E8((char *)record);
        break;
    case 0x13:
    case 0x16:
    case 0x26:
    case 0x2A:
    case 0x31:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x46:
        record->flags |= 0x200000000ULL;
        break;
    case 0x14:
        record->auxiliary_flags |= 0x10;
        record->flags |= 0x300000000ULL;
        break;
    case 0x3E:
        record->flags |= 0x2000000000ULL;
        func_0413E8((char *)record);
        /* Fall through to the common flags. */
    case 0x17:
    case 0x1E:
    case 0x38:
    case 0x45:
        record->auxiliary_flags |= 0x50;
        record->flags |= 0x108300000000ULL;
        break;
    case 0x21:
        record->auxiliary_flags |= 0x40;
        break;
    case 0x32:
        record->flags &= ~0x200000000ULL;
        break;
    case 0x3A:
        record->flags |= 0x40102000000000ULL;
        break;
    case 0x3D:
        record->flags = (record->flags & ~0x100000000ULL) | 0x108200000000ULL;
        break;
    case 0x48:
        record->auxiliary_flags |= 0x50;
        record->flags = (record->flags & ~0x100000000000ULL) | 0x8300000000ULL;
        break;
    default:
        break;
    }
}

/*
 * USA LEVEL_01.REL 0x041418 to 0x041984 exclusive.
 * Pinned GNU EE trial, -O2 -G0, with the SN linker.
 * 736 of 1388 code bytes, 332 differing words, first at +0x18.
 * Packed switch table has 72 differing words, first at +0x4.
 * Compare independent flag-field writes with the retail 64-bit mask construction before retrying the case layout.
 */
