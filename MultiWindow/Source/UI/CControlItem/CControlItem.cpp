// CControlItem.cpp

#include "CControlItem.h"

CControlItem CControlItem::Make( HWND i_hParent, HWND i_hControl )
{
    return CControlItem( i_hParent, i_hControl );
}

CControlItem::CControlItem( HWND i_hBaseWnd, HWND i_hControl )
    : m_hControl( i_hControl )
{
    if( m_hControl )
    {
        m_uControlID = static_cast< UINT >( GetDlgCtrlID( m_hControl ) );
        RectL rtItem;
        GetWindowRect( m_hControl, (LPRECT) &m_Info.rtItem );
        MapWindowPoints( nullptr, i_hBaseWnd, reinterpret_cast< POINT* >( &m_Info.rtItem ), 2 );
        m_Info.rtItem = rtItem;
        m_Info.bVisible = IsWindowVisible( m_hControl ) ? true : false;
        m_Info.bEnabled = IsWindowEnabled( m_hControl ) ? true : false;
        m_Default = m_Info;
    }
}

HWND CControlItem::GetHandle() const
{
    return m_hControl;
}

UINT CControlItem::GetControlID() const
{
    return m_uControlID;
}

BOOL CControlItem::MoveBy( const PointL& i_ptOffset )
{
    m_Info.rtItem.MoveBy( i_ptOffset );
    return SetWindowPos( m_hControl, HWND_TOP,
                         m_Info.rtItem.left, m_Info.rtItem.top, 0, 0,
                         SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOZORDER );
}

BOOL CControlItem::ResizeBy( const SizeL& i_szDiff )
{
    m_Info.rtItem.ResizeBy( i_szDiff );
    return SetWindowPos( m_hControl, HWND_TOP,
                         0, 0, m_Info.rtItem.GetSize().w, m_Info.rtItem.GetSize().h,
                         SWP_NOMOVE | SWP_NOACTIVATE | SWP_NOZORDER );
}

PointL CControlItem::GetPos()
{
    return m_Info.rtItem.GetPos();
}

PointL CControlItem::GetDefaultPos()
{
    return m_Default.rtItem.GetPos();
}

BOOL CControlItem::SetPos( const PointL& i_ptNew )
{
    m_Info.rtItem.SetPos( i_ptNew );
    return SetWindowPos( m_hControl, HWND_TOP,
                         m_Info.rtItem.left, m_Info.rtItem.top, 0, 0,
                         SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOZORDER );
}

BOOL CControlItem::SetX( const LONG i_lX )
{
    m_Info.rtItem.SetPos( { i_lX, m_Info.rtItem.top } );
    return SetWindowPos( m_hControl, HWND_TOP,
                         m_Info.rtItem.left, m_Info.rtItem.top, 0, 0,
                         SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOZORDER );
}

BOOL CControlItem::SetY( const LONG i_lY )
{
    m_Info.rtItem.SetPos( { m_Info.rtItem.left, i_lY } );
    return SetWindowPos( m_hControl, HWND_TOP,
                         m_Info.rtItem.left, m_Info.rtItem.top, 0, 0,
                         SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOZORDER );
}

SizeL CControlItem::GetSize()
{
    return m_Info.rtItem.GetSize();
}

SizeL CControlItem::GetDefaultSize()
{
    return m_Default.rtItem.GetSize();
}

BOOL CControlItem::SetSize( const SizeL& i_szNew )
{
    m_Info.rtItem.SetSize( i_szNew );
    return SetWindowPos( m_hControl, HWND_TOP,
                         0, 0, m_Info.rtItem.GetSize().w, m_Info.rtItem.GetSize().h,
                         SWP_NOMOVE | SWP_NOACTIVATE | SWP_NOZORDER );
}

BOOL CControlItem::SetWidth( const LONG i_lNewWidth )
{
    m_Info.rtItem.SetSize( { i_lNewWidth, m_Info.rtItem.GetSize().h } );
    return SetWindowPos( m_hControl, HWND_TOP,
                         0, 0, m_Info.rtItem.GetSize().w, m_Info.rtItem.GetSize().h,
                         SWP_NOMOVE | SWP_NOACTIVATE | SWP_NOZORDER );
}

BOOL CControlItem::SetHeight( const LONG i_lNewHeight )
{
    m_Info.rtItem.SetSize( { m_Info.rtItem.GetSize().w, i_lNewHeight } );
    return SetWindowPos( m_hControl, HWND_TOP,
                         0, 0, m_Info.rtItem.GetSize().w, m_Info.rtItem.GetSize().h,
                         SWP_NOMOVE | SWP_NOACTIVATE | SWP_NOZORDER );
}

RectL CControlItem::GetRect()
{
    return m_Info.rtItem;
}

RectL CControlItem::GetDefaultRect()
{
    return m_Default.rtItem;
}

BOOL CControlItem::SetRect( const RectL& i_rtNew )
{
    m_Info.rtItem = i_rtNew;
    return SetWindowPos( m_hControl, HWND_TOP,
                         m_Info.rtItem.left, m_Info.rtItem.top,
                         m_Info.rtItem.GetSize().w, m_Info.rtItem.GetSize().h,
                         SWP_NOACTIVATE | SWP_NOZORDER );
}

bool CControlItem::IsEnabled()
{
    return m_Info.bEnabled;
}

bool CControlItem::SetEnable( bool i_bEnable )
{
    m_Info.bEnabled = i_bEnable;
    return static_cast<bool>( EnableWindow( m_hControl, i_bEnable ? TRUE : FALSE ) );
}

bool CControlItem::SetEnableIfNot( bool i_bEnable )
{
    if( m_Info.bEnabled != i_bEnable )  return this->SetEnable( i_bEnable );
    return i_bEnable;
}

bool CControlItem::IsVisible()
{
    return m_Info.bVisible;
}

bool CControlItem::SetVisible( bool i_bVisible )
{
    m_Info.bVisible = i_bVisible;
    return static_cast<bool>( ShowWindow( m_hControl, i_bVisible ? SW_SHOW : SW_HIDE ) );
}

void CControlItem::SetToDefault()
{
    m_Info = m_Default;
    SetWindowPos( m_hControl, HWND_TOP,
                  m_Info.rtItem.left, m_Info.rtItem.top,
                  m_Info.rtItem.GetSize().w, m_Info.rtItem.GetSize().h,
                  SWP_NOACTIVATE | SWP_NOZORDER );
    EnableWindow( m_hControl, m_Info.bEnabled ? TRUE : FALSE );
    ShowWindow( m_hControl, m_Info.bVisible ? SW_SHOW : SW_HIDE );
}
