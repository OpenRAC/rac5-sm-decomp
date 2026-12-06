typedef struct {
    unsigned char unknown00[0x40];
    unsigned int available;
} LinkedRecord;

typedef struct {
    unsigned char unknown00[0x54];
    unsigned int *offsets;
} Object;

extern unsigned int D_0021B094;

static __inline__ void checked(unsigned int *field)
{
    unsigned int offset = *field;
    if (offset != 0) {
        unsigned int address = D_0021B094 + offset;
        if (((LinkedRecord *)address)->available == 0)
            *field = 0;
        else
            *field = address;
    }
}

static __inline__ void unchecked(unsigned int *field)
{
    unsigned int offset = *field;
    if (offset != 0)
        *field = D_0021B094 + offset;
}

void func_1B7500(Object *o)
{
    unsigned int *fields = o->offsets;

    unchecked(&fields[5]);
    unchecked(&fields[4]);
    checked(&fields[6]);
    checked(&fields[7]);

    {
        unsigned int index = 0;
        do {
            ++index;
            checked(fields);
            ++fields;
        } while (index < 4);
    }
}
