typedef struct {
    unsigned long long : 32;
    unsigned long long bit_32 : 1;
    unsigned long long bit_33 : 1;
    unsigned long long : 3;
    unsigned long long bit_37 : 1;
    unsigned long long bit_38 : 1;
    unsigned long long bit_39 : 1;
    unsigned long long : 4;
    unsigned long long bit_44 : 1;
    unsigned long long : 3;
    unsigned long long bit_48 : 1;
    unsigned long long : 5;
    unsigned long long bit_54 : 1;
    unsigned long long : 9;
} StateFlags;

typedef struct {
    unsigned long long : 4;
    unsigned long long bit_4 : 1;
    unsigned long long : 1;
    unsigned long long bit_6 : 1;
    unsigned long long : 57;
} AuxiliaryFlags;

typedef struct {
    unsigned char pad_000[0x100];
    short kind;
    unsigned char pad_102[0x960 - 0x102];
    StateFlags flags;
    AuxiliaryFlags auxiliary_flags;
    unsigned char pad_970[0x9A0 - 0x970];
    int state;
} Record;

extern void func_06AFC8(char *record);
extern void func_0413E8(char *record);

void func_041418(Record *record)
{
    switch (record->kind) {
    case 0:
        record->flags.bit_32 = 1;
        record->flags.bit_33 = 1;
        record->flags.bit_37 = 1;
        record->flags.bit_39 = 1;
        record->flags.bit_44 = 1;
        record->flags.bit_48 = 1;
        record->auxiliary_flags.bit_4 = 1;
        record->auxiliary_flags.bit_6 = 1;
        if (record->state != 1)
            func_06AFC8((char *)record);
        break;
    case 1:
        record->flags.bit_33 = 1;
        record->flags.bit_37 = 1;
        record->flags.bit_39 = 1;
        record->flags.bit_48 = 1;
        record->auxiliary_flags.bit_4 = 1;
        record->auxiliary_flags.bit_6 = 1;
        func_0413E8((char *)record);
        break;
    case 2:
    case 0x34:
        record->flags.bit_33 = 1;
        record->flags.bit_37 = 1;
        record->flags.bit_39 = 1;
        record->flags.bit_44 = 1;
        record->flags.bit_48 = 1;
        record->auxiliary_flags.bit_4 = 1;
        record->auxiliary_flags.bit_6 = 1;
        func_0413E8((char *)record);
        break;
    case 3:
    case 6:
    case 0x35:
    case 0x47:
        record->flags.bit_37 = 1;
        record->flags.bit_44 = 1;
        record->flags.bit_54 = 1;
        func_0413E8((char *)record);
        break;
    case 4:
    case 0x36:
    case 0x40:
        record->flags.bit_37 = 1;
        record->flags.bit_38 = 1;
        record->flags.bit_44 = 1;
        record->flags.bit_54 = 1;
        func_0413E8((char *)record);
        break;
    case 5:
        record->flags.bit_33 = 1;
        record->flags.bit_37 = 1;
        record->flags.bit_39 = 1;
        record->flags.bit_44 = 1;
        record->auxiliary_flags.bit_4 = 1;
        record->auxiliary_flags.bit_6 = 1;
        func_0413E8((char *)record);
        break;
    case 7:
    case 8:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x1D:
    case 0x3F:
        record->flags.bit_54 = 1;
        break;
    case 9:
    case 10:
    case 0xB:
    case 0x24:
        record->auxiliary_flags.bit_4 = 1;
        record->auxiliary_flags.bit_6 = 1;
        record->flags.bit_33 = 1;
        record->flags.bit_39 = 1;
        break;
    case 0xE:
        record->auxiliary_flags.bit_4 = 1;
        record->flags.bit_38 = 1;
        record->flags.bit_54 = 1;
        break;
    case 0xF:
        record->flags.bit_37 = 1;
        record->flags.bit_38 = 1;
        record->auxiliary_flags.bit_4 = 1;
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
        record->flags.bit_33 = 1;
        break;
    case 0x14:
        record->auxiliary_flags.bit_4 = 1;
        record->flags.bit_32 = 1;
        record->flags.bit_33 = 1;
        break;
    case 0x3E:
        record->flags.bit_37 = 1;
        func_0413E8((char *)record);
        /* Fall through to the common flags. */
    case 0x17:
    case 0x1E:
    case 0x38:
    case 0x45:
        record->auxiliary_flags.bit_4 = 1;
        record->auxiliary_flags.bit_6 = 1;
        record->flags.bit_32 = 1;
        record->flags.bit_33 = 1;
        record->flags.bit_39 = 1;
        record->flags.bit_44 = 1;
        break;
    case 0x21:
        record->auxiliary_flags.bit_6 = 1;
        break;
    case 0x32:
        record->flags.bit_33 = 0;
        break;
    case 0x3A:
        record->flags.bit_37 = 1;
        record->flags.bit_44 = 1;
        record->flags.bit_54 = 1;
        break;
    case 0x3D:
        record->flags.bit_32 = 0;
        record->flags.bit_33 = 1;
        record->flags.bit_39 = 1;
        record->flags.bit_44 = 1;
        break;
    case 0x48:
        record->auxiliary_flags.bit_4 = 1;
        record->auxiliary_flags.bit_6 = 1;
        record->flags.bit_44 = 0;
        record->flags.bit_32 = 1;
        record->flags.bit_33 = 1;
        record->flags.bit_39 = 1;
        break;
    default:
        break;
    }
}

/*
 * USA LEVEL_01.REL 0x041418 to 0x041984 exclusive.
 * Pinned GNU EE trial, -O2 -G0, with the SN linker.
 * 1176 of 1388 code bytes, 301 differing words, first at +0x18.
 * Packed switch table has 72 differing words, first at +0x4.
 * Review retail shared tails and migrate each existing caller binding before refining the case layout. The one-bit field widths already have a measured comparison.
 */
