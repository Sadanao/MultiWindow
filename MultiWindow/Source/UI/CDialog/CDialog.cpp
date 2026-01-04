// CDialog.cpp

#include "CDialog.h"
#include "UI/CResourceDialog/CResourceDialog.h"

CDialog::CDialog()
{
}

CDialog::~CDialog()
{
}

bool CDialog::Create( CreateParams i_CreateParams )
{
    if( !i_CreateParams.hInstance || !i_CreateParams.lpwsTemplate ) return false;

    if( m_hDlg ) this->Destroy();

    CResourceDialog l_ResDlg;
    if( !l_ResDlg.LoadResource( i_CreateParams.hInstance, i_CreateParams.lpwsTemplate ) )
    {
        return false;
    }
    l_ResDlg.PatchFromJsonFile( L"DialogResourceRep.json" );

    HGLOBAL l_hDlgTmp = l_ResDlg.CreateDlgTemplate();
    if( !l_hDlgTmp ) return false;
    //CreateDialogParam( i_CreateParams.hInstance,
    //                   i_CreateParams.lpwsTemplate,
    //                   i_CreateParams.hParent,
    //                   this->RootDlgProc,
    //                   reinterpret_cast<LPARAM>( this ) );

    CreateDialogIndirectParam( i_CreateParams.hInstance,
                               (LPCDLGTEMPLATE)l_hDlgTmp,                       
                               i_CreateParams.hParent,
                               this->RootDlgProc,
                               reinterpret_cast<LPARAM>( this ) );
    GlobalFree( l_hDlgTmp );
    if( !m_hDlg ) return false;
    this->Show( i_CreateParams.bShow );
    UpdateWindow( m_hDlg );
    return true;
}

void CDialog::Destroy()
{
    if( !m_hDlg )  return;

    DestroyWindow( m_hDlg );
    m_hDlg = nullptr;
}

bool CDialog::MessageProc( MSG* i_pMsg )
{
    if( !m_hDlg )  return false;

    if( IsDialogMessage( m_hDlg, i_pMsg ) ) return true;

    return false;
}

bool CDialog::TimerProc( int i_iTimerId )
{
    return false;
}

void CDialog::Show( bool i_bShow )
{
    if( !m_hDlg )  return;

    ShowWindow( m_hDlg, i_bShow ? SW_SHOW : SW_HIDE );
}

bool CDialog::IsVisible() const
{
    if( !m_hDlg )  return false;

    return IsWindowVisible( m_hDlg );
}

void CDialog::Enable( bool i_bEnable )
{
    if( !m_hDlg )  return;

    EnableWindow( m_hDlg, i_bEnable );
}

bool CDialog::IsEnabled() const
{
    if( !m_hDlg )  return false;

    return IsWindowEnabled( m_hDlg );
}

INT_PTR CDialog::DlgProc( UINT i_uMsg, WPARAM i_wParam, LPARAM i_lParam )
{
    return FALSE;
}

INT_PTR CDialog::OnClose()
{
    if( m_hDlg ) this->Destroy();

    return FALSE;
}

INT_PTR CDialog::DefDlgProc( HWND i_hDlg, UINT i_uMsg, WPARAM i_wParam, LPARAM i_lParam )
{
    if( WM_INITDIALOG == i_uMsg )
    {
        m_hDlg = i_hDlg;
        EnumChildWindows( m_hDlg, this->EnumChildProc, reinterpret_cast<LPARAM>( this ) );
    }

    INT_PTR l_Result = this->DlgProc( i_uMsg, i_wParam, i_lParam );

    if( WM_CLOSE == i_uMsg ) this->OnClose();
    else if( WM_DESTROY == i_uMsg )
    {
        m_hDlg = nullptr;
    }

    return l_Result;
}

INT_PTR CDialog::RootDlgProc( HWND i_hDlg, UINT i_uMsg, WPARAM i_wParam, LPARAM i_lParam )
{
    CDialog* l_pThis = nullptr;
    if( WM_INITDIALOG == i_uMsg )
    {
        l_pThis = reinterpret_cast<CDialog*>( i_lParam );
        SetWindowLongPtr( i_hDlg, GWLP_USERDATA, reinterpret_cast<LONG_PTR>( l_pThis ) );
    }
    else
    {
        l_pThis = reinterpret_cast<CDialog*>( GetWindowLongPtr( i_hDlg, GWLP_USERDATA ) );
    }
    if( l_pThis )
    {
        return l_pThis->DefDlgProc( i_hDlg, i_uMsg, i_wParam, i_lParam );
    }
    return FALSE;
}

BOOL CDialog::EnumChildProc( HWND i_hChild, LPARAM i_lParam )
{
    // CDialogのインスタンスを取得
    CDialog* l_pThis = reinterpret_cast<CDialog*>( i_lParam );
    if( !l_pThis || !IsWindow( i_hChild ) )  return FALSE;

    // 個コントロールをCControlItemとして生成
    CControlItem l_ControlItem = CControlItem::Make( l_pThis->m_hDlg, i_hChild );
    UINT l_uControlId = l_ControlItem.GetControlID();
    // コントロールIDが0の場合は登録しない(ID無しのスタティックコントロール等)
    if( 0 == l_uControlId )  return TRUE;
    // コントロールIDをキーにしてマップに登録
    l_pThis->m_mapcControlItems.emplace( l_uControlId, std::move( l_ControlItem ) );

    return TRUE; // 列挙継続
}
