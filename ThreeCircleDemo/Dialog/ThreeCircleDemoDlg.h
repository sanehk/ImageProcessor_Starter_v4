#pragma once

#include "Application/framework.h"
#include "Model/CircleModel.h"
#include "Resources/resource.h"

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <random>
#include <thread>

class CThreeCircleDemoDlg final : public CDialogEx {
public:
    explicit CThreeCircleDemoDlg(CWnd* parent = nullptr);
    ~CThreeCircleDemoDlg() override;

    enum { IDD = IDD_THREECIRCLEDEMO_DIALOG };

protected:
    void DoDataExchange(CDataExchange* dataExchange) override;
    BOOL OnInitDialog() override;

    afx_msg void OnPaint();
    afx_msg void OnLButtonDown(UINT flags, CPoint point);
    afx_msg void OnMouseMove(UINT flags, CPoint point);
    afx_msg void OnLButtonUp(UINT flags, CPoint point);
    afx_msg void OnDestroy();
    afx_msg void OnReset();
    afx_msg void OnRandomMove();
    afx_msg void OnSettingsChanged();
    afx_msg LRESULT OnRandomMoveTick(WPARAM generation, LPARAM unused);

    DECLARE_MESSAGE_MAP()

private:
    static constexpr UINT RANDOM_MOVE_TICK_MESSAGE = WM_APP + 1;

    bool applySettings(bool showError);
    bool readPositiveInteger(
        int controlId,
        int minimum,
        int maximum,
        int& value,
        bool showError) const;
    bool isInsideCanvas(const CPoint& point) const noexcept;
    CirclePoint toCanvasPoint(const CPoint& point) const noexcept;
    CirclePoint clampToCanvas(const CirclePoint& point) const noexcept;

    void updateCoordinateLabels();
    void updateStatusText();
    void invalidateCanvas();
    void movePointsRandomly();

    void startRandomWorker();
    void stopRandomWorker() noexcept;
    void randomMoveWorker(HWND windowHandle, unsigned long generation) noexcept;

    CRect m_canvasRect;
    CircleModel m_model;
    int m_draggedPoint = -1;
    bool m_initialized = false;
    bool m_closing = false;

    std::thread m_randomThread;
    std::mutex m_waitMutex;
    std::condition_variable m_waitCondition;
    std::atomic<bool> m_stopRequested{false};
    std::atomic<unsigned long> m_generation{0};
    std::mt19937 m_randomEngine;
};
