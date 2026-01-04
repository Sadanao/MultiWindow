#ifndef CMAINDIALOG_H
#define CMAINDIALOG_H
#include "UI/IDialogInterface.h"
#include <map>

class CGuiManager
{
private:
    std::map<int, IDialogInterface*> m_mapDialogs;
};

#endif // CMAINDIALOG_H
