/* Choose the draw color for the object class identifier. */
typedef struct {
    unsigned char pad00[0x24];
    unsigned int id;
} ClassRecord;

typedef struct {
    unsigned char pad00[0x40];
    ClassRecord *class_record;
} Obj;

unsigned int func_1D74E0(Obj *obj)
{
    switch (obj->class_record->id) {
    case 0x34BED4A8u:
        return 0xFF0000FFu;
    case 0x5A59F5CBu:
        return 0xFFFF0000u;
    case 0x89C48B8Cu:
        return 0xFFFF0080u;
    case 0x139B87ACu:
        return 0xFF00FF00u;
    case 0xC8E36C8Fu:
        return 0xFF90B4B4u;
    case 0xB00385E8u:
        return 0xFF00FFFFu;
    case 0x472C7FA9u:
        return 0xFFFFFFFFu;
    default:
        return 0xFFFFFFFFu;
    }
}
