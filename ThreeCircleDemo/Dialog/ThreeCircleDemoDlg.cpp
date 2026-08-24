#include "Dialog/ThreeCircleDemoDlg.h"

#include "Drawing/CircleDrawing.h"
#include "Geometry/CircleGeometry.h"

#include <algorithm>
#include <chrono>
#include <cwchar>
#include <cwctype>
#include <system_error>

BEGIN_MESSAGE_MAP(CThreeCircleDemoDlg, CDialogEx)
    ON_WM_PAINT()
    ON_WM_LBUTTONDOWN()
    ON_WM_MOUSEMOVE()
    ON_WM_LBUTTONUP()
    ON_WM_DESTROY()
    ON_BN_CLICKED(IDC_RESET_BUTTON, &CThreeCircleDemoDlg::OnReset)
    ON_BN_CLICKED(IDC_RANDOM_MOVE_BUTTON, &CThreeCircleDemoDlg::OnRandomMove)
    ON_EN_CHANGE(IDC_EDIT_POINT_RADIUS, &CThreeCircleDemoDlg::OnSettingsChanged)
    ON_EN_CHANGE(IDC_EDIT_OUTLINE_THICKNESS, &CThreeCircleDemoDlg::OnSettingsChanged)
    ON_MESSAGE(RANDOM_MOVE_TICK_MESSAGE, &CThreeCircleDemoDlg::OnRandomMoveTick)
END_MESSAGE_MAP()

CThreeCircleDemoDlg::CThreeCircleDemoDlg(CWnd* parent)
    : CDialogEx(IDD_THREECIRCLEDEMO_DIALOG, parent),
      m_randomEngine(std::random_device{}()) {}

CThreeCircleDemoDlg::~CThreeCircleDemoDlg() {
    stopRandomWorker();
}

void CThreeCircleDemoDlg::DoDataExchange(CDataExchange* dataExchange) {
    CDialogEx::DoDataExchange(dataExchange);
}

BOOL CThreeCircleDemoDlg::OnInitDialog() {
    CDialogEx::OnInitDialog();

    CWnd* placeholder = GetDlgItem(IDC_DRAW_AREA);
    if (placeholder != nullptr) {
        placeholder->GetWindowRect(&m_canvasRect);
        ScreenToClient(&m_canvasRect);
        placeholder->ShowWindow(SW_HIDE);
    }

    SetDlgItemText(IDC_EDIT_POINT_RADIUS, L"10");
    SetDlgItemText(IDC_EDIT_OUTLINE_THICKNESS, L"2");
    m_initialized = true;
    applySettings(false);
    updateCoordinateLabels();
    updateStatusText();
    return TRUE;
}

void CThreeCircleDemoDlg::OnPaint() {
    CPaintDC deviceContext(this);
    if (m_canvasRect.IsRectEmpty()) {
        return;
    }

    deviceContext.FillSolidRect(m_canvasRect, RGB(255, 255, 255));
    deviceContext.FillSolidRect(m_canvasRect.left, m_canvasRect.top, m_canvasRect.Width(), 1, RGB(0, 0, 0));
    deviceContext.FillSolidRect(m_canvasRect.left, m_canvasRect.bottom - 1, m_canvasRect.Width(), 1, RGB(0, 0, 0));
    deviceContext.FillSolidRect(m_canvasRect.left, m_canvasRect.top, 1, m_canvasRect.Height(), RGB(0, 0, 0));
    deviceContext.FillSolidRect(m_canvasRect.right - 1, m_canvasRect.top, 1, m_canvasRect.Height(), RGB(0, 0, 0));

    if (m_model.hasThreePoints()) {
        Circumcircle circle;
        if (calculateCircumcircle(m_model.points(), circle)) {
            drawCircleOutline(
                deviceContext,
                m_canvasRect,
                circle.centerX,
                circle.centerY,
                circle.radius,
                m_model.outlineThickness(),
                RGB(0, 0, 0));
        }
    }

    for (std::size_t index = 0; index < m_model.pointCount(); ++index) {
        drawFilledPoint(
            deviceContext,
            m_canvasRect,
            m_model.point(index),
            m_model.pointRadius(),
            RGB(0, 0, 0));
    }
}

void CThreeCircleDemoDlg::OnLButtonDown(UINT flags, CPoint point) {
    if (!isInsideCanvas(point)) {
        CDialogEx::OnLButtonDown(flags, point);
        return;
    }
    if (!applySettings(true)) {
        return;
    }

    const CirclePoint canvasPoint = toCanvasPoint(point);
    if (!m_model.hasThreePoints()) {
        m_model.addPoint(canvasPoint);
        updateCoordinateLabels();
        updateStatusText();
        invalidateCanvas();
        return;
    }

    m_draggedPoint = m_model.hitTest(canvasPoint);
    if (m_draggedPoint >= 0) {
        SetCapture();
    }
}

void CThreeCircleDemoDlg::OnMouseMove(UINT flags, CPoint point) {
    if (m_draggedPoint >= 0 && (flags & MK_LBUTTON) != 0U) {
        const CirclePoint canvasPoint = clampToCanvas(toCanvasPoint(point));
        m_model.setPoint(static_cast<std::size_t>(m_draggedPoint), canvasPoint);
        updateCoordinateLabels();
        updateStatusText();
        invalidateCanvas();
        return;
    }
    CDialogEx::OnMouseMove(flags, point);
}

void CThreeCircleDemoDlg::OnLButtonUp(UINT flags, CPoint point) {
    if (m_draggedPoint >= 0) {
        m_draggedPoint = -1;
        if (GetCapture() == this) {
            ReleaseCapture();
        }
    }
    CDialogEx::OnLButtonUp(flags, point);
}

void CThreeCircleDemoDlg::OnDestroy() {
    m_closing = true;
    stopRandomWorker();
    CDialogEx::OnDestroy();
}

void CThreeCircleDemoDlg::OnReset() {
    stopRandomWorker();
    if (GetCapture() == this) {
        ReleaseCapture();
    }
    m_draggedPoint = -1;
    m_model.reset();
    updateCoordinateLabels();
    updateStatusText();
    invalidateCanvas();
}

void CThreeCircleDemoDlg::OnRandomMove() {
    if (!m_model.hasThreePoints()) {
        AfxMessageBox(L"먼저 세 점을 입력해 주세요.", MB_ICONINFORMATION);
        return;
    }
    if (!applySettings(true)) {
        return;
    }
    startRandomWorker();
}

void CThreeCircleDemoDlg::OnSettingsChanged() {
    if (!m_initialized) {
        return;
    }
    if (applySettings(false)) {
        updateStatusText();
        invalidateCanvas();
    }
}

LRESULT CThreeCircleDemoDlg::OnRandomMoveTick(WPARAM generation, LPARAM) {
    if (m_closing || m_stopRequested.load() ||
        static_cast<unsigned long>(generation) != m_generation.load()) {
        return 0;
    }

    movePointsRandomly();
    updateCoordinateLabels();
    updateStatusText();
    invalidateCanvas();
    return 0;
}

bool CThreeCircleDemoDlg::applySettings(bool showError) {
    int pointRadius = 0;
    int outlineThickness = 0;
    if (!readPositiveInteger(
            IDC_EDIT_POINT_RADIUS, 1, 50, pointRadius, showError) ||
        !readPositiveInteger(
            IDC_EDIT_OUTLINE_THICKNESS, 1, 20, outlineThickness, showError)) {
        return false;
    }

    m_model.setPointRadius(pointRadius);
    m_model.setOutlineThickness(outlineThickness);
    return true;
}

bool CThreeCircleDemoDlg::readPositiveInteger(
    int controlId,
    int minimum,
    int maximum,
    int& value,
    bool showError) const {
    CString text;
    GetDlgItemText(controlId, text);

    const wchar_t* begin = text.GetString();
    wchar_t* end = nullptr;
    const long parsed = std::wcstol(begin, &end, 10);
    while (end != nullptr && std::iswspace(*end) != 0) {
        ++end;
    }

    const bool valid = begin != end && end != nullptr && *end == L'\0' &&
        parsed >= minimum && parsed <= maximum;
    if (!valid) {
        if (showError) {
            CString message;
            message.Format(L"%d부터 %d 사이의 정수를 입력해 주세요.", minimum, maximum);
            AfxMessageBox(message, MB_ICONWARNING);
        }
        return false;
    }

    value = static_cast<int>(parsed);
    return true;
}

bool CThreeCircleDemoDlg::isInsideCanvas(const CPoint& point) const noexcept {
    return m_canvasRect.PtInRect(point) != FALSE;
}

CirclePoint CThreeCircleDemoDlg::toCanvasPoint(const CPoint& point) const noexcept {
    CirclePoint result;
    result.x = point.x - m_canvasRect.left;
    result.y = point.y - m_canvasRect.top;
    return result;
}

CirclePoint CThreeCircleDemoDlg::clampToCanvas(const CirclePoint& point) const noexcept {
    CirclePoint result;
    result.x = std::max(0, std::min(point.x, m_canvasRect.Width() - 1));
    result.y = std::max(0, std::min(point.y, m_canvasRect.Height() - 1));
    return result;
}

void CThreeCircleDemoDlg::updateCoordinateLabels() {
    const int coordinateIds[CircleModel::POINT_COUNT] = {
        IDC_POINT1_COORDINATE,
        IDC_POINT2_COORDINATE,
        IDC_POINT3_COORDINATE
    };

    for (std::size_t index = 0; index < CircleModel::POINT_COUNT; ++index) {
        CString text = L"-";
        if (index < m_model.pointCount()) {
            const CirclePoint& point = m_model.point(index);
            text.Format(L"(%d, %d)", point.x, point.y);
        }
        SetDlgItemText(coordinateIds[index], text);
    }
}

void CThreeCircleDemoDlg::updateStatusText() {
    CString status;
    if (!m_model.hasThreePoints()) {
        status.Format(
            L"그리기 영역을 클릭해 세 점을 입력하세요. (%zu/3)",
            m_model.pointCount());
    }
    else {
        Circumcircle circle;
        if (calculateCircumcircle(m_model.points(), circle)) {
            status.Format(
                L"중심: (%.1f, %.1f)\r\n반지름: %.1f",
                circle.centerX,
                circle.centerY,
                circle.radius);
        }
        else {
            status = L"세 점이 일직선이어서 외접원을 계산할 수 없습니다.";
        }
    }
    SetDlgItemText(IDC_STATUS_TEXT, status);
}

void CThreeCircleDemoDlg::invalidateCanvas() {
    if (!m_canvasRect.IsRectEmpty()) {
        InvalidateRect(&m_canvasRect, FALSE);
    }
}

void CThreeCircleDemoDlg::movePointsRandomly() {
    const int margin = m_model.pointRadius();
    const int minimumX = std::min(margin, std::max(0, m_canvasRect.Width() - 1));
    const int maximumX = std::max(minimumX, m_canvasRect.Width() - 1 - margin);
    const int minimumY = std::min(margin, std::max(0, m_canvasRect.Height() - 1));
    const int maximumY = std::max(minimumY, m_canvasRect.Height() - 1 - margin);

    std::uniform_int_distribution<int> xDistribution(minimumX, maximumX);
    std::uniform_int_distribution<int> yDistribution(minimumY, maximumY);
    Circumcircle circle;
    for (int attempt = 0; attempt < 100; ++attempt) {
        for (std::size_t index = 0; index < CircleModel::POINT_COUNT; ++index) {
            CirclePoint point;
            point.x = xDistribution(m_randomEngine);
            point.y = yDistribution(m_randomEngine);
            m_model.setPoint(index, point);
        }
        if (calculateCircumcircle(m_model.points(), circle)) {
            return;
        }
    }

    m_model.setPoint(0, CirclePoint{minimumX, minimumY});
    m_model.setPoint(1, CirclePoint{maximumX, minimumY});
    m_model.setPoint(2, CirclePoint{minimumX, maximumY});
}

void CThreeCircleDemoDlg::startRandomWorker() {
    stopRandomWorker();
    m_stopRequested.store(false);
    const unsigned long generation = m_generation.fetch_add(1) + 1;

    try {
        m_randomThread = std::thread(
            &CThreeCircleDemoDlg::randomMoveWorker,
            this,
            GetSafeHwnd(),
            generation);
    }
    catch (const std::system_error& error) {
        m_stopRequested.store(true);
        CString message;
        message.Format(L"작업 스레드를 시작하지 못했습니다.\r\n%S", error.what());
        AfxMessageBox(message, MB_ICONERROR);
    }
}

void CThreeCircleDemoDlg::stopRandomWorker() noexcept {
    m_generation.fetch_add(1);
    m_stopRequested.store(true);
    m_waitCondition.notify_all();
    if (m_randomThread.joinable()) {
        m_randomThread.join();
    }
}

void CThreeCircleDemoDlg::randomMoveWorker(
    HWND windowHandle,
    unsigned long generation) noexcept {
    try {
        for (int iteration = 0; iteration < 10; ++iteration) {
            std::unique_lock<std::mutex> lock(m_waitMutex);
            m_waitCondition.wait_for(lock, std::chrono::milliseconds(500));
            if (m_stopRequested.load()) {
                return;
            }
            lock.unlock();

            if (!::IsWindow(windowHandle) ||
                !::PostMessage(
                    windowHandle,
                    RANDOM_MOVE_TICK_MESSAGE,
                    static_cast<WPARAM>(generation),
                    0)) {
                return;
            }
        }
    }
    catch (...) {
        return;
    }
}
