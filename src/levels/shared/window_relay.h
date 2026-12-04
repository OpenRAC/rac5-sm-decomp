/* Forward the menu text at the original default screen position. */
extern void WINDOW_LAYOUT(unsigned int mode, int x, int y, const char *text,
                          const char *first_option, const char *second_option);

static __inline__ void window_relay(int mode, const char *text,
                                    const char *first_option, const char *second_option)
{
    WINDOW_LAYOUT(mode, 239, 135, text, first_option, second_option);
}
