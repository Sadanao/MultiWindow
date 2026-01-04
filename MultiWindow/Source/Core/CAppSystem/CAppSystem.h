#ifndef CSYSTEM_H
#define CSYSTEM_H
#include "UI/CMainDialog/CMainDialog.h"

class CAppSystem
{
public:
    int Run();

private:
    CMainDialog m_MainDialog;
};

#endif // CSYSTEM_H