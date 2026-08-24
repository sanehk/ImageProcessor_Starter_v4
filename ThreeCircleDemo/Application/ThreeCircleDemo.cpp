#include "Application/ThreeCircleDemo.h"

#include "Dialog/ThreeCircleDemoDlg.h"

CThreeCircleDemoApp theApp;

BOOL CThreeCircleDemoApp::InitInstance() {
    CWinApp::InitInstance();
    AfxEnableControlContainer();

    CThreeCircleDemoDlg dialog;
    m_pMainWnd = &dialog;
    dialog.DoModal();
    return FALSE;
}

int CThreeCircleDemoApp::ExitInstance() {
    CWinApp::ExitInstance();
    return 0;
}
