// CControlItem.h

#ifndef CCONTROLITEM_H
#define CCONTROLITEM_H

#include <Windows.h>
#include "Utility/CommonGeometryTypes.h"

class CControlItem
{
public:
    static CControlItem Make( HWND i_hParent = nullptr, HWND i_hControl = nullptr );

    CControlItem( HWND i_hBaseWnd = nullptr, HWND i_hControl = nullptr );

    HWND GetHandle() const;
    UINT GetControlID() const;

    BOOL MoveBy( const PointL& i_ptOffset );
    BOOL ResizeBy( const SizeL& i_szDiff );

    PointL GetPos();
    PointL GetDefaultPos();
    BOOL   SetPos( const PointL& i_ptNew );
    BOOL   SetX( const LONG i_lX );
    BOOL   SetY( const LONG i_lY );

    SizeL GetSize();
    SizeL GetDefaultSize();
    BOOL  SetSize( const SizeL& i_szNew );
    BOOL  SetWidth( const LONG i_lNewWidth );
    BOOL  SetHeight( const LONG i_lNewHeight );

    RectL GetRect();
    RectL GetDefaultRect();
    BOOL  SetRect( const RectL& i_rtNew );

    bool IsEnabled();
    bool SetEnable( bool i_bEnable );
    bool SetEnableIfNot( bool i_bEnable );

    bool IsVisible();
    bool SetVisible( bool i_bVisible );

    void SetToDefault();

protected:
    struct ControlInfo
    {
        RectL rtItem;             ///< コントロールの矩形情報（左上と右下の座標）
        bool  bVisible = false;   ///< コントロールが表示されているかどうか
        bool  bEnabled = false;   ///< コントロールが有効かどうか
    };
    HWND m_hControl       = nullptr;    ///< コントロールのウィンドウハンドル
    UINT m_uControlID     = 0;          ///< コントロールのID（GetDlgCtrlIDで取得可能）
    ControlInfo m_Info    = {};         ///< コントロールの情報（矩形、表示状態、有効状態）
    ControlInfo m_Default = {};         ///< コントロールのデフォルト矩形（初期値）
};

#endif // CCONTROLITEM_H