#include "CAppSystem.h"

int CAppSystem::Run()
{
    m_MainDialog.Create();

    MSG l_Msg;
    while( GetMessage( &l_Msg, nullptr, 0, 0 ) )
    {
        if( !m_MainDialog.MessageProc( &l_Msg ) )
        {
            TranslateMessage( &l_Msg );
            DispatchMessage( &l_Msg );
        }
    }
    return 0;
}
