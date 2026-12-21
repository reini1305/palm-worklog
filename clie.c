#include "clie.h"
#include "globals.h"
#include "resources.h"

static Err SetScreenModeToHR()
{
    Err error = errNone;
    // load the Sony high-resolution library
    if ((error = SysLibFind(sonySysLibNameHR, &gHRRefNr))){
        if (error == sysErrLibNotFound) {
            /* couldn't find lib */
            error = SysLibLoad( sonySysFileTHRLib, sonySysFileCHRLib, &gHRRefNr );
        }
    }

    // set the screen mode to high-resolution
    if (error == errNone)
    {
        if ((error = HROpen(gHRRefNr)) == errNone)
        {
            UInt32 w = hrWidth,
                   h = hrHeight;
            if ((error = HRWinScreenMode(gHRRefNr, winScreenModeSet, &w, &h, NULL, NULL))
                != errNone)
            {
                HRClose(gHRRefNr);
            }
        }
    }

    if (error != errNone)
    {
        gHRRefNr = sysInvalidRefNum;
    }

    return error;
}

void EnableSilk()
{
    Err error = errNone;
    SetScreenModeToHR();
    if ((error = SysLibFind(sonySysLibNameSilk, &gSilkRefNr))){
        if (error == sysErrLibNotFound) {
            /* couldn't find lib */
            error = SysLibLoad( 'libr', sonySysFileCSilkLib, &gSilkRefNr );
        }
    }
    if (!error ) {
        if(SilkLibOpen(gSilkRefNr)==errNone) {
            UInt16 cardNo;
            LocalID dbID;
            SilkLibEnableResize(gSilkRefNr);
            if (   (error = SysCurAppDatabase(&cardNo, &dbID)) != errNone
                || (error = SysNotifyRegister(cardNo, dbID, sysNotifyDisplayChangeEvent, NULL,
                                              sysNotifyNormalPriority, NULL))
                   != errNone)
            {
                SilkLibOpen(gSilkRefNr);
            }
        }
    }
}

void HandleDisplayChange(SysNotifyParamType* notifyParamsP)
{
    FormType *frm;
    frm = FrmGetActiveForm();
    FrmUpdateForm(FrmGetFormId(frm), frmRedrawUpdateCode);
}

void ClieStretchForm(FormType *frm, Coord dy)
{
    UInt16 i, n = FrmGetNumberOfObjects(frm);
    RectangleType r;
    r.topLeft.x = 0;
    r.topLeft.y = 0;
    WinGetDisplayExtent(&r.extent.x, &r.extent.y);

    if (r.extent.y <= 160) {
        return;
    }

    for (i = 0; i < n; i++) {
        FormObjectKind k = FrmGetObjectType(frm, i);
        if (k == frmTitleObj || k == frmGraffitiStateObj) continue;
        FrmGetObjectBounds(frm, i, &r);
        if (r.topLeft.y >= 144)              /* bottom bar: move */
            r.topLeft.y += dy;
        else if (r.extent.y >= 100)          /* gadget/table: stretch */
            r.extent.y += dy;
        else continue;
        FrmSetObjectBounds(frm, i, &r);
    }
}