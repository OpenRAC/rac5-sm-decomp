static __inline__ int packet_value_or_zero(int value, int minimum)
{
    return value > minimum ? value : 0;
}
