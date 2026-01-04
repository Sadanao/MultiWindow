#include <Windows.h>
#include "Core/CAppSystem/CAppSystem.h"
#include "UI/CResourceDialog/CResourceDialog.h"
#include <fstream>

int WINAPI wWinMain( _In_ HINSTANCE i_hInstance, _In_opt_ HINSTANCE i_hPrevInstance, _In_ LPWSTR i_lpwsCmdLine, _In_ int i_iShowCmd )
{
    // Avoid duplex execution
    HANDLE l_hMutex = CreateMutex( NULL, TRUE, L"App" );
    if( NULL == l_hMutex ) return 0;
    if( GetLastError() == ERROR_ALREADY_EXISTS )
    {
        HWND l_hExistWnd = FindWindow( NULL, L"Win" );
        ShowWindow( l_hExistWnd, SW_RESTORE );
        SetForegroundWindow( l_hExistWnd );
        return 0;
    }


    CResourceDialog l_cResDlg;
    if( !l_cResDlg.LoadResource( i_hInstance, L"MainDlg" ) )
    {
        CloseHandle( l_hMutex );
        return -1;
    }

    nlohmann::json l_jRoot;
    l_cResDlg.SaveResourceData( l_jRoot );

    std::ofstream l_ofs( "DialogResource.json" );
    l_ofs << l_jRoot.dump(2);

    CAppSystem l_cSystem;

    int l_iResult = l_cSystem.Run();

    CloseHandle( l_hMutex );
    return l_iResult;
}