/* Set the default four-float value for the ENGINE_alphasort translation unit. */
extern float D_01F791F8[4];

void func_1E86F30(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F791F8[0] = 0.0f;
        D_01F791F8[3] = 1.0f;
        D_01F791F8[2] = 0.0f;
        D_01F791F8[1] = 0.0f;
    }
}
