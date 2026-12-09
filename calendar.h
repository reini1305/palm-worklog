#ifndef CALENDAR_H
#define CALENDAR_H

#include <PalmOS.h>

void OpenCalendar(void);
void CloseCalendar(void);
void LoadCalendar(UInt16 day);
Char *CalText(void *rec);
Int16 CalStart(void *rec);
Boolean CalCategoryName(UInt16 cat, Char *name);
void InvalidateCalendar(void);

#endif //CALENDAR_H
