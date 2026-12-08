static __inline__ int NotificationLimitPassed(unsigned int count, unsigned int limit)
{
    return count > limit;
}
