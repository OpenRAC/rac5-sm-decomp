/* LEVEL_10:0x035EF0 -- placement copy of LEVEL_01_037540.c: lazily loads a set of cached assets and darkens the scale of four more. */
typedef struct A {
    char pad[0x14];
    float scale;
} A;

extern A *D_001FD5FC;
extern A *D_001FD600;
extern A *D_001FD604;
extern A *D_001FD60C;
extern A *D_001FD610;
extern A *D_001FD614;
extern A *D_001FD618;
extern A *D_001FD620[3];
extern A *D_001FD62C;

extern struct GDE_Sound *func_127EC8(unsigned hash);

void func_035EF0(void)
{
    if (!D_001FD5FC)
        {
            struct GDE_Sound *resolved_sound = func_127EC8(0x1298E61B);
            D_001FD5FC = (A *)resolved_sound;
        }
    if (!D_001FD600)
        {
            struct GDE_Sound *resolved_sound = func_127EC8(0xF4F95945);
            D_001FD600 = (A *)resolved_sound;
        }
    if (!D_001FD604)
        {
            struct GDE_Sound *resolved_sound = func_127EC8(0x090979AC);
            D_001FD604 = (A *)resolved_sound;
        }
    if (!D_001FD60C)
        {
            struct GDE_Sound *resolved_sound = func_127EC8(0xF5F63C3D);
            D_001FD60C = (A *)resolved_sound;
        }
    if (!D_001FD610)
        {
            struct GDE_Sound *resolved_sound = func_127EC8(0x5B9C5FD5);
            D_001FD610 = (A *)resolved_sound;
        }
    if (!D_001FD614)
        {
            struct GDE_Sound *resolved_sound = func_127EC8(0x4DABDBB6);
            D_001FD614 = (A *)resolved_sound;
        }
    if (!D_001FD618)
        {
            struct GDE_Sound *resolved_sound = func_127EC8(0xB84BF700);
            D_001FD618 = (A *)resolved_sound;
        }
    {
        struct GDE_Sound *resolved_sound = func_127EC8(0xC8DA3575);
        D_001FD620[0] = (A *)resolved_sound;
    }
    if (D_001FD620[0])
        D_001FD620[0]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_127EC8(0x23ED8E76);
        D_001FD620[1] = (A *)resolved_sound;
    }
    if (D_001FD620[1])
        D_001FD620[1]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_127EC8(0xCC2FE548);
        D_001FD620[2] = (A *)resolved_sound;
    }
    if (D_001FD620[2])
        D_001FD620[2]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_127EC8(0x8569B635);
        D_001FD62C = (A *)resolved_sound;
    }
    if (D_001FD62C)
        D_001FD62C->scale *= 0.7f;
}
