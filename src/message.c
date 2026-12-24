#include "rogue.h"

void clearMessages(void);
void pushMessage(const char *fmt, ...);

void clearMessages(void)
{
    strcpy(message[2], "");
    strcpy(message[1], "");
    strcpy(message[0], "");
}

void pushMessage(const char *fmt, ...)
{
    strcpy(message[2], message[1]);
    strcpy(message[1], message[0]);
    va_list args;
    va_start(args, fmt);
    vsnprintf(message[0], sizeof(message[0]), fmt, args);
    va_end(args);
}