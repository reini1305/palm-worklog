/*
 * Sony CLIE SDK (sdk/sony) for prc-tools. Include after <PalmOS.h>.
 * Pulls in only the parts WorkLog uses (system features/chars/notify,
 * HR and Silk libraries) plus assembler values for their trap numbers.
 */
#ifndef CLIE_H
#define CLIE_H

#include <PalmOS.h>
#include <SonyTypes.h>
#include <SonySystemPublic.h>
#include <SonyHRLib.h>
#include <SonySilkLib.h>
#include "sonytraps.h"

void EnableSilk();
void HandleDisplayChange(SysNotifyParamType* notifyParamsP);
void ClieStretchForm(FormType *frm, Coord dy);
#endif
