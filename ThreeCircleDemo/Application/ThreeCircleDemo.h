#pragma once

#include "Application/framework.h"

class CThreeCircleDemoApp final : public CWinApp {
public:
    BOOL InitInstance() override;
    int ExitInstance() override;
};

extern CThreeCircleDemoApp theApp;
