
#include "plugin_common.h"
#include <Common.h>
#include <string.h>
#include <stdarg.h>

void NotifyStatic(const char* IconUri, const char* text)
{
    OrbisNotificationRequest Buffer = {0};

    final_printf("Notify text:\n%s\n", text);

    Buffer.type = NotificationRequest;
    Buffer.unk3 = 0;
    Buffer.useIconImageUri = 1;
    Buffer.targetId = -1;

    strcpy(Buffer.message, text);
    strcpy(Buffer.iconUri, IconUri);

    sceKernelSendNotificationRequest(0, &Buffer, sizeof(Buffer), 0);
}

void Notify(const char* IconUri, const char *FMT, ...)
{
    OrbisNotificationRequest Buffer = {0};

    va_list args;
    va_start(args, FMT);
    vsnprintf(Buffer.message, sizeof(Buffer.message), FMT, args);
    va_end(args);

    final_printf("Notify message:\n%s\n", Buffer.message);

    Buffer.type = NotificationRequest;
    Buffer.unk3 = 0;
    Buffer.useIconImageUri = 1;
    Buffer.targetId = -1;

    strcpy(Buffer.iconUri, IconUri);

    sceKernelSendNotificationRequest(0, &Buffer, sizeof(Buffer), 0);
}
