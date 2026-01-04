// IDialogInterface.h

#ifndef IDIALOGINTERFACE_H
#define IDIALOGINTERFACE_H
#include <Windows.h>

class IDialogInterface
{
public:
    struct CreateParams
    {
        HINSTANCE hInstance    = GetModuleHandle( NULL );
        HWND      hParent      = nullptr;
        LPCWSTR   lpwsTemplate = nullptr;
        bool      bShow        = false;
    };

    virtual ~IDialogInterface() = default;
    virtual bool Create( CreateParams i_CreateParams ) = 0;
    virtual void Destroy() = 0;

    virtual bool MessageProc( MSG* i_pMsg )  = 0;
    virtual bool TimerProc( int i_iTimerId ) = 0;

    virtual void Show( bool i_bShow ) = 0;
    virtual bool IsVisible() const = 0;
    virtual void Enable( bool i_bEnable ) = 0;
    virtual bool IsEnabled() const = 0;
};

#endif // IDIALOGINTERFACE_H
