// CDialog.h
#ifndef CDIALOG_H
#define CDIALOG_H

#include "UI/IDialogInterface.h"
#include "UI/CControlItem/CControlItem.h"
#include <map>

class CDialog : public IDialogInterface
{
public:

    CDialog();
    virtual ~CDialog() override;
    virtual bool Create( CreateParams i_CreateParams );
    virtual void Destroy() override;
    virtual bool MessageProc( MSG* i_pMsg ) override;
    virtual bool TimerProc( int i_iTimerId ) override;
    virtual void Show( bool i_bShow ) override;
    virtual bool IsVisible() const override;
    virtual void Enable( bool i_bEnable ) override;
    virtual bool IsEnabled() const override;


protected:
    virtual INT_PTR DlgProc( UINT i_uMsg, WPARAM i_wParam, LPARAM i_lParam );

    HWND                        m_hDlg = nullptr;
    std::map<int, CControlItem> m_mapcControlItems;

private:
    virtual INT_PTR OnClose() final;
    INT_PTR DefDlgProc( HWND i_hDlg, UINT i_uMsg, WPARAM i_wParam, LPARAM i_lParam );
    static INT_PTR CALLBACK RootDlgProc( HWND i_hDlg, UINT i_uMsg, WPARAM i_wParam, LPARAM i_lParam );
    static BOOL CALLBACK EnumChildProc( HWND i_hChild, LPARAM i_lParam );
};

#endif // CDIALOG_H