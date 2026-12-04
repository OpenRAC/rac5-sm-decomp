/* LEVEL_01:0x037540 -- lazily loads a set of cached assets and darkens the scale of four more. */
typedef struct A {
    char pad[0x14];
    float scale;
} A;

extern A *D_001F45FC;
extern A *D_001F4600;
extern A *D_001F4604;
extern A *D_001F460C;
extern A *D_001F4610;
extern A *D_001F4614;
extern A *D_001F4618;
extern A *D_001F4620[3];
extern A *D_001F462C;

extern struct GDE_Sound *func_12A068(unsigned hash);

void func_037540(void)
{
    if (!D_001F45FC)
        {
            struct GDE_Sound *resolved_sound = func_12A068(0x1298E61B);
            D_001F45FC = (A *)resolved_sound;
        }
    if (!D_001F4600)
        {
            struct GDE_Sound *resolved_sound = func_12A068(0xF4F95945);
            D_001F4600 = (A *)resolved_sound;
        }
    if (!D_001F4604)
        {
            struct GDE_Sound *resolved_sound = func_12A068(0x090979AC);
            D_001F4604 = (A *)resolved_sound;
        }
    if (!D_001F460C)
        {
            struct GDE_Sound *resolved_sound = func_12A068(0xF5F63C3D);
            D_001F460C = (A *)resolved_sound;
        }
    if (!D_001F4610)
        {
            struct GDE_Sound *resolved_sound = func_12A068(0x5B9C5FD5);
            D_001F4610 = (A *)resolved_sound;
        }
    if (!D_001F4614)
        {
            struct GDE_Sound *resolved_sound = func_12A068(0x4DABDBB6);
            D_001F4614 = (A *)resolved_sound;
        }
    if (!D_001F4618)
        {
            struct GDE_Sound *resolved_sound = func_12A068(0xB84BF700);
            D_001F4618 = (A *)resolved_sound;
        }
    {
        struct GDE_Sound *resolved_sound = func_12A068(0xC8DA3575);
        D_001F4620[0] = (A *)resolved_sound;
    }
    if (D_001F4620[0])
        D_001F4620[0]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_12A068(0x23ED8E76);
        D_001F4620[1] = (A *)resolved_sound;
    }
    if (D_001F4620[1])
        D_001F4620[1]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_12A068(0xCC2FE548);
        D_001F4620[2] = (A *)resolved_sound;
    }
    if (D_001F4620[2])
        D_001F4620[2]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_12A068(0x8569B635);
        D_001F462C = (A *)resolved_sound;
    }
    if (D_001F462C)
        D_001F462C->scale *= 0.7f;
}
