#include "CMainDialog.h"

bool CMainDialog::Create()
{
    IDialogInterface::CreateParams l_CreateParams = {
        .hInstance    = GetModuleHandle( NULL ),
        .hParent      = nullptr,
        .lpwsTemplate = L"MainDlg",
        .bShow = true
    };
    return this->Create( l_CreateParams );
}

INT_PTR CMainDialog::OnDestroy()
{
    PostQuitMessage( 0 );
    return TRUE;
}

INT_PTR CMainDialog::DlgProc( UINT i_uMsg, WPARAM i_wParam, LPARAM i_lParam )
{
    switch( i_uMsg )
    {
        case WM_DESTROY: return this->OnDestroy();
    }
    return FALSE;
}
