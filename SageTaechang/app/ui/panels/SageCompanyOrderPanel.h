#pragma once

#include "pch.h"
#include "app/core/receivable/SageReceivableCompanyOrderDto.h"
#include "app/ui/drawing/SageButton.h"
#include "app/ui/drawing/SageHeaderCtrl.h"
#include "app/ui/drawing/SageLabel.h"
#include "app/ui/drawing/SageListCtrl.h"
#include "app/ui/drawing/SageSectionLabel.h"
#include "app/ui/drawing/SageSearchBox.h"

class SageCompanyOrderPanel : public CWnd {
public:
    SageCompanyOrderPanel();

public:
    virtual BOOL PreTranslateMessage(MSG* pMsg);

public:
    BOOL Create(CWnd* pParent, UINT nId);
    void Layout(const CRect& rectPanel);
    void RefreshList();

protected:
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
    afx_msg void OnAdd();
    afx_msg void OnSave();
    afx_msg void OnDelete();
    afx_msg void OnCancel();
    afx_msg void OnSearch();
    afx_msg void OnMoveUp();
    afx_msg void OnMoveDown();
    afx_msg void OnListSelChanged(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnListBeginDrag(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnCaptureChanged(CWnd* pWnd);
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    DECLARE_MESSAGE_MAP()

private:
    void CreateControls();
    void ApplyControlFonts();
    void ApplyLabelRoles();
    void UpdateListColumns();
    void UpdatePanelState();
    void ApplyEditTextRect(CEdit& wndEdit, int nLeftPad);
    void ApplyOrderEditTextRect();
    void SetCardRects(const CRect& rectList, const CRect& rectEdit);
    void DrawEditBorder(CDC* pDC, CWnd& wnd);
    int  GetCardContentTop(int nCardTop) const;
    void LayoutCardHeader(CSageSectionLabel& wndSection, int nLeft, int nTop, int nWidth);
    void LayoutListCard(const CRect& rectCard);
    int  LayoutEditCard(int nLeft, int nWidth);
    void FillEditFromSelection();
    void AddCompanyOrder(const CString& strCompanyName, const CString& strOrder);
    void MoveSelected(int nOffset);
    int  FindSelectedIndex() const;
    BOOL FindSelectedDto(SageReceivableCompanyOrderDto& outDto) const;
    BOOL FindOrderDto(int nOrderId, SageReceivableCompanyOrderDto& outDto) const;
    CPoint GetCursorInList() const;
    void ScrollListDuringDrag();
    void UpdateDragTarget();
    void EndDrag();
    void MoveItemToListPosition(int nSourceItem, int nTargetItem);

private:
    CSageSectionLabel m_wndCrudSection;
    CSageSectionLabel m_wndListSection;
    CSageButton m_wndAddBtn;
    CSageButton m_wndSaveBtn;
    CSageButton m_wndDeleteBtn;
    CSageButton m_wndCancelBtn;
    CSageButton m_wndMoveUpBtn;
    CSageButton m_wndMoveDownBtn;
    CSageSearchBox m_wndSearch;
    CSageLabel m_wndOrderLabel;
    CEdit m_wndOrderEdit;
    CSageLabel m_wndNameLabel;
    CEdit m_wndCompanyEdit;
    CSageLabel m_wndGuide;
    CSageHeaderCtrl m_wndListHeader;
    CSageListCtrl m_wndList;

private:
    CRect m_rectListCard;
    CRect m_rectEditCard;
    int m_nDividerTop;
    int m_nPanelState;
    CString m_strSearchKeyword;
    int m_nSelectedOrderId;
    BOOL m_bRebuildingList;
    int m_nDragItem;
    int m_nDropItem;
    CArray<SageReceivableCompanyOrderDto, SageReceivableCompanyOrderDto&> m_arrOrders;
};
