#ifndef CMAINDIALOG_H
#define CMAINDIALOG_H
#include "UI/CDialog/CDialog.h"

class CMainDialog : public CDialog
{
public:
    bool Create();

private:
    INT_PTR OnDestroy();
    virtual INT_PTR DlgProc( UINT i_uMsg, WPARAM i_wParam, LPARAM i_lParam ) override;

    using CDialog::CDialog;
    using CDialog::Create;
};

#endif // CMAINDIALOG_H
