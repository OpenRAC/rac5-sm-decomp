/* USA LEVEL_02.REL [0x18B890, 0x18B8CC).
 * Pinned GNU EE -O2 -G0 reproduces the 60-byte body. Declaring the sound
 * lookup result as an integer and converting it to a pointer produces
 * a 68-byte body with the first differing word at +0x04.
 * Reconcile func_130418 and its accepted callers with the sound-preset
 * pointer contract before running the complete USA level gate.
 */
typedef struct Cfg Cfg;
typedef struct GDE_Sound GDE_Sound;

extern void func_0F58F8(int index);
extern Cfg D_003ADC58;
extern void func_03ADC8(char *item);
extern GDE_Sound *func_130418(unsigned int signature);
extern GDE_Sound *D_0021CB10;

/* Set up the FloatingCamera resource, tuning data and sound preset. */
void func_18B890(void *record)
{
    func_0F58F8(1);
    func_03ADC8((char *)&D_003ADC58);
    D_0021CB10 = func_130418(0xD147682Bu);
}
