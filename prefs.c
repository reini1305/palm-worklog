/*
 * Preferences dialog: full descriptions on/off and which calendar
 * categories to show in the day view. Changes apply on OK only.
 */

#include "prefs.h"
#include "constants.h"
#include "globals.h"
#include "helpers.h"
#include "resources.h"
#include "calendar.h"

#define catIndent   12

static UInt16 sCats;                                /* working copy */
static UInt16 sNumItems;
static UInt8  sItemCat[dmRecNumCategories];         /* list row -> category */
static Char   sNames[dmRecNumCategories][dmCategoryLength];

static UInt16 Bit(UInt16 cat)
{
    return (UInt16)1 << cat;
}

static void DrawCatItem(Int16 i, RectangleType *b, Char **unused)
{
    Char box = (sCats & Bit(sItemCat[i])) ? symbolCheckboxOn
                                          : symbolCheckboxOff;
    FontID old = FntSetFont(symbol11Font);

    WinDrawChars(&box, 1, b->topLeft.x, b->topLeft.y);
    FntSetFont(stdFont);
    WinDrawTruncChars(sNames[i], StrLen(sNames[i]),
                      b->topLeft.x + catIndent, b->topLeft.y,
                      b->extent.x - catIndent);
    FntSetFont(old);
}

static void PrefsFormInit(FormType *frm)
{
    ListType *lst = (ListType *)GetObj(frm, PrefsCatList);
    UInt16 c;

    sCats = gCalCategories;
    sNumItems = 0;
    for (c = 0; c < dmRecNumCategories; c++)
        if (CalCategoryName(c, sNames[sNumItems]))
            sItemCat[sNumItems++] = c;

    CtlSetValue((ControlType *)GetObj(frm, PrefsShowFull),
                gShowFullDescription);
    LstSetDrawFunction(lst, DrawCatItem);
    LstSetListChoices(lst, NULL, sNumItems);
    LstSetSelection(lst, noListSelection);
}

static void PrefsFormClose(void)
{
    FrmReturnToForm(0);
    FrmUpdateForm(DayForm, frmRedrawUpdateCode);
}

Boolean PrefsFormHandleEvent(EventType *e)
{
    FormType *frm = FrmGetActiveForm();

    switch (e->eType) {
    case frmOpenEvent:
        PrefsFormInit(frm);
        FrmDrawForm(frm);
        return true;

    case lstSelectEvent: {
        ListType *lst = e->data.lstSelect.pList;
        Int16 i = e->data.lstSelect.selection;
        if (i >= 0 && i < sNumItems) sCats ^= Bit(sItemCat[i]);
        LstSetSelection(lst, noListSelection);
        LstDrawList(lst);
        return true;
    }

    case ctlSelectEvent:
        switch (e->data.ctlSelect.controlID) {
        case PrefsOK:
            gShowFullDescription =
                CtlGetValue((ControlType *)GetObj(frm, PrefsShowFull)) != 0;
            /* Keep bits of unnamed categories, so events filed there by
               other apps don't silently disappear. */
            gCalCategories = sCats;
            InvalidateCalendar();
            PrefsFormClose();
            return true;
        case PrefsCancel:
            PrefsFormClose();
            return true;
        }
        break;

    default:
        break;
    }
    return false;
}
