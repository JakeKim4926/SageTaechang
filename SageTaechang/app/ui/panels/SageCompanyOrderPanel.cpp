#include "pch.h"
#include "app/ui/panels/SageCompanyOrderPanel.h"
#include "app/ui/dialogs/SageMessageBoxDlg.h"
#include "app/ui/drawing/SageUiResources.h"
#include "app/infra/db/SageDBMgr.h"
#include "SageDefine.h"
#include <uxtheme.h>

BEGIN_MESSAGE_MAP(SageCompanyOrderPanel, CWnd)
	ON_WM_CREATE()
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(ID_COORDER_ADD_BTN, &SageCompanyOrderPanel::OnAdd)
	ON_BN_CLICKED(ID_COORDER_SAVE_BTN, &SageCompanyOrderPanel::OnSave)
	ON_BN_CLICKED(ID_COORDER_DELETE_BTN, &SageCompanyOrderPanel::OnDelete)
	ON_BN_CLICKED(ID_COORDER_CANCEL_BTN, &SageCompanyOrderPanel::OnCancel)
	ON_BN_CLICKED(ID_COORDER_SEARCH_BTN, &SageCompanyOrderPanel::OnSearch)
	ON_BN_CLICKED(ID_COORDER_MOVE_UP_BTN, &SageCompanyOrderPanel::OnMoveUp)
	ON_BN_CLICKED(ID_COORDER_MOVE_DOWN_BTN, &SageCompanyOrderPanel::OnMoveDown)
	ON_BN_DOUBLECLICKED(ID_COORDER_MOVE_UP_BTN, &SageCompanyOrderPanel::OnMoveUp)
	ON_BN_DOUBLECLICKED(ID_COORDER_MOVE_DOWN_BTN, &SageCompanyOrderPanel::OnMoveDown)
	ON_NOTIFY(LVN_ITEMCHANGED, ID_COORDER_LIST, &SageCompanyOrderPanel::OnListSelChanged)
	ON_NOTIFY(LVN_BEGINDRAG, ID_COORDER_LIST, &SageCompanyOrderPanel::OnListBeginDrag)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_CAPTURECHANGED()
	ON_WM_TIMER()
END_MESSAGE_MAP()

SageCompanyOrderPanel::SageCompanyOrderPanel()
	: m_rectListCard(0, 0, 0, 0)
	, m_rectEditCard(0, 0, 0, 0)
	, m_nDividerTop(0)
	, m_nPanelState(SAGE_CO_PANEL_IDLE)
	, m_nSelectedOrderId(0)
	, m_bRebuildingList(FALSE)
	, m_nDragItem(SAGE_LIST_NO_ITEM)
	, m_nDropItem(SAGE_LIST_NO_ITEM) {
}

BOOL SageCompanyOrderPanel::Create(CWnd* pParent, UINT nId) {
	CRect rectEmpty(0, 0, 0, 0);
	return CWnd::CreateEx(0, AfxRegisterWndClass(0), NULL, WS_CHILD | WS_CLIPCHILDREN, rectEmpty, pParent, nId);
}

int SageCompanyOrderPanel::OnCreate(LPCREATESTRUCT lpCreateStruct) {
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	CreateControls();
	ApplyControlFonts();
	ApplyLabelRoles();
	return 0;
}

BOOL SageCompanyOrderPanel::PreTranslateMessage(MSG* pMsg) {
	if (pMsg != NULL && pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN &&
		m_wndSearch.IsEditMessage(pMsg)) {
		OnSearch();
		return TRUE;
	}
	if (pMsg != NULL && pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_TAB) {
		if (pMsg->hwnd == m_wndOrderEdit.GetSafeHwnd()) {
			m_wndCompanyEdit.SetFocus();
			return TRUE;
		}
		if (pMsg->hwnd == m_wndCompanyEdit.GetSafeHwnd()) {
			m_wndOrderEdit.SetFocus();
			return TRUE;
		}
	}
	return CWnd::PreTranslateMessage(pMsg);
}

void SageCompanyOrderPanel::CreateControls() {
	CRect r(0, 0, 0, 0);
	m_wndCrudSection.Create(SAGE_UI_CO_CRUD_SECTION, WS_CHILD | WS_VISIBLE | SS_OWNERDRAW, r, this, ID_COORDER_CRUD_SECTION);
	m_wndListSection.Create(SAGE_UI_CO_LIST_SECTION, WS_CHILD | WS_VISIBLE | SS_OWNERDRAW, r, this, ID_COORDER_LIST_SECTION);
	m_wndAddBtn.Create(SAGE_UI_CO_ADD_BTN, WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, r, this, ID_COORDER_ADD_BTN);
	m_wndAddBtn.SetVariant(SAGE_BUTTON_PRIMARY);
	m_wndAddBtn.SetIcon(SAGE_BUTTON_ICON_ADD);
	m_wndSaveBtn.Create(SAGE_UI_CO_SAVE_BTN, WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, r, this, ID_COORDER_SAVE_BTN);
	m_wndSaveBtn.SetVariant(SAGE_BUTTON_PRIMARY);
	m_wndDeleteBtn.Create(SAGE_UI_CO_DELETE_BTN, WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, r, this, ID_COORDER_DELETE_BTN);
	m_wndDeleteBtn.SetVariant(SAGE_BUTTON_DANGER);
	m_wndCancelBtn.Create(SAGE_UI_CO_CANCEL_BTN, WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, r, this, ID_COORDER_CANCEL_BTN);
	m_wndMoveUpBtn.Create(L"", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, r, this, ID_COORDER_MOVE_UP_BTN);
	m_wndMoveUpBtn.SetIcon(SAGE_BUTTON_ICON_MOVE_UP);
	m_wndMoveUpBtn.SetTooltip(SAGE_UI_TIP_MOVE_UP);
	m_wndMoveDownBtn.Create(L"", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, r, this, ID_COORDER_MOVE_DOWN_BTN);
	m_wndMoveDownBtn.SetIcon(SAGE_BUTTON_ICON_MOVE_DOWN);
	m_wndMoveDownBtn.SetTooltip(SAGE_UI_TIP_MOVE_DOWN);
	m_wndSearch.CreateBox(this, ID_COORDER_SEARCH_BOX, ID_COORDER_SEARCH_EDIT);
	m_wndSearch.SetCommand(ID_COORDER_SEARCH_BTN);
	m_wndSearch.SetPlaceholder(SAGE_UI_CO_SEARCH_PLACEHOLDER);
	m_wndSearch.SetMaxLength(SAGE_CO_COMPANY_NAME_MAX);
	m_wndOrderLabel.Create(SAGE_UI_CO_ORDER_LABEL, WS_CHILD | WS_VISIBLE | SS_LEFT | SS_CENTERIMAGE, r, this);
	m_wndOrderEdit.Create(WS_CHILD | WS_VISIBLE | ES_MULTILINE | ES_NUMBER | ES_RIGHT, r, this, ID_COORDER_ORDER_EDIT);
	m_wndOrderEdit.LimitText(SAGE_CO_ORDER_TEXT_MAX);
	m_wndNameLabel.Create(SAGE_UI_CO_NAME_LABEL, WS_CHILD | WS_VISIBLE | SS_LEFT | SS_CENTERIMAGE, r, this);
	m_wndCompanyEdit.Create(WS_CHILD | WS_VISIBLE | ES_MULTILINE | ES_AUTOHSCROLL, r, this, ID_COORDER_COMPANY_EDIT);
	m_wndCompanyEdit.LimitText(SAGE_CO_COMPANY_NAME_MAX);
	m_wndGuide.Create(SAGE_UI_CO_GUIDE, WS_CHILD | WS_VISIBLE | SS_LEFT, r, this);
	m_wndList.Create(WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SHOWSELALWAYS | LVS_SINGLESEL, r, this, ID_COORDER_LIST);
	m_wndList.SetAlternateRowColor(TRUE);
	m_wndList.SetFirstColumnAlign(SAGE_LIST_FIRST_COLUMN_CENTER);
	m_wndList.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
	m_wndList.SetRowSeparator(TRUE);
	m_wndList.InsertColumn(0, SAGE_UI_CO_COL_ORDER, LVCFMT_CENTER, SAGE_CO_ORDER_COL_WIDTH);
	m_wndList.InsertColumn(1, SAGE_UI_CO_COL_COMPANY, LVCFMT_CENTER, SAGE_CO_ORDER_COL_WIDTH);

	CHeaderCtrl* pHeader = m_wndList.GetHeaderCtrl();
	if (pHeader == NULL)
		return;
	m_wndListHeader.SubclassWindow(pHeader->GetSafeHwnd());
	SetWindowTheme(m_wndListHeader.GetSafeHwnd(), L"", L"");
}

void SageCompanyOrderPanel::ApplyControlFonts() {
	m_wndCrudSection.SetFont(SageUiResources::GetFont(SAGE_FONT_HEADER));
	m_wndListSection.SetFont(SageUiResources::GetFont(SAGE_FONT_HEADER));
	m_wndAddBtn.SetFont(SageUiResources::GetFont(SAGE_FONT_CONTENT));
	m_wndSaveBtn.SetFont(SageUiResources::GetFont(SAGE_FONT_CONTENT));
	m_wndDeleteBtn.SetFont(SageUiResources::GetFont(SAGE_FONT_CONTENT));
	m_wndCancelBtn.SetFont(SageUiResources::GetFont(SAGE_FONT_CONTENT));
	m_wndOrderEdit.SetFont(SageUiResources::GetFont(SAGE_FONT_CONTENT));
	m_wndCompanyEdit.SetFont(SageUiResources::GetFont(SAGE_FONT_CONTENT));
	m_wndList.SetFont(SageUiResources::GetFont(SAGE_FONT_LIST));
	if (::IsWindow(m_wndListHeader.GetSafeHwnd()))
		m_wndListHeader.SetFont(SageUiResources::GetFont(SAGE_FONT_LIST));
}

void SageCompanyOrderPanel::ApplyLabelRoles() {
	m_wndOrderLabel.SetTextColorRole(SAGE_TEXT_MUTED);
	m_wndOrderLabel.SetBackgroundRole(SAGE_BG_PANEL);
	m_wndOrderLabel.SetFontRole(SAGE_FONT_CONTENT);

	m_wndNameLabel.SetTextColorRole(SAGE_TEXT_MUTED);
	m_wndNameLabel.SetBackgroundRole(SAGE_BG_PANEL);
	m_wndNameLabel.SetFontRole(SAGE_FONT_CONTENT);

	m_wndGuide.SetTextColorRole(SAGE_TEXT_SECONDARY);
	m_wndGuide.SetBackgroundRole(SAGE_BG_PANEL);
	m_wndGuide.SetFontRole(SAGE_FONT_CAPTION);
}

void SageCompanyOrderPanel::ApplyOrderEditTextRect() {
	CRect rcFmt;
	m_wndOrderEdit.GetClientRect(&rcFmt);
	rcFmt.DeflateRect(SAGE_EDIT_TEXT_LEFT_PAD, 0);
	rcFmt.top += SAGE_EDIT_TEXT_TOP_PAD;
	m_wndOrderEdit.SendMessage(EM_SETRECT, 0, reinterpret_cast<LPARAM>(&rcFmt));
}

void SageCompanyOrderPanel::ApplyEditTextRect(CEdit& wndEdit, int nLeftPad) {
	CRect rcFmt;
	wndEdit.GetClientRect(&rcFmt);
	rcFmt.top += SAGE_EDIT_TEXT_TOP_PAD;
	rcFmt.left += nLeftPad;
	rcFmt.right = SAGE_EDIT_FORMAT_MAX_WIDTH;
	wndEdit.SendMessage(EM_SETRECT, 0, reinterpret_cast<LPARAM>(&rcFmt));
}

void SageCompanyOrderPanel::Layout(const CRect& rectPanel) {
	MoveWindow(rectPanel);
	if (!::IsWindow(m_wndList.GetSafeHwnd()))
		return;

	CRect rectClient;
	GetClientRect(&rectClient);
	if (rectClient.IsRectEmpty())
		return;

	int nListCardWidth = rectClient.Width() - SAGE_CO_CARD_GAP - SAGE_CO_EDIT_CARD_WIDTH;
	if (nListCardWidth > SAGE_CO_LIST_CARD_WIDTH)
		nListCardWidth = SAGE_CO_LIST_CARD_WIDTH;
	int nEditCardLeft = nListCardWidth + SAGE_CO_CARD_GAP;

	CRect rectListCard(0, 0, nListCardWidth, rectClient.Height());
	LayoutListCard(rectListCard);

	int nEditCardBottom = LayoutEditCard(nEditCardLeft, SAGE_CO_EDIT_CARD_WIDTH);
	SetCardRects(rectListCard,
		CRect(nEditCardLeft, 0, nEditCardLeft + SAGE_CO_EDIT_CARD_WIDTH, nEditCardBottom));
}

int SageCompanyOrderPanel::GetCardContentTop(int nCardTop) const {
	return nCardTop + SAGE_BORDER_THICKNESS + SAGE_CARD_HEADER_HEIGHT;
}

void SageCompanyOrderPanel::LayoutCardHeader(CSageSectionLabel& wndSection, int nLeft, int nTop, int nWidth) {
	wndSection.MoveWindow(
		nLeft + SAGE_BORDER_THICKNESS,
		nTop + SAGE_BORDER_THICKNESS,
		nWidth - SAGE_BORDER_THICKNESS * 2,
		SAGE_CARD_HEADER_HEIGHT);
}

void SageCompanyOrderPanel::LayoutListCard(const CRect& rectCard) {
	LayoutCardHeader(m_wndListSection, rectCard.left, rectCard.top, rectCard.Width());

	int nRowTop = GetCardContentTop(rectCard.top);
	int nSearchTop = nRowTop + (SAGE_CO_SEARCH_ROW_HEIGHT - SAGE_EDIT_HEIGHT) / 2;
	int nContentLeft = rectCard.left + SAGE_CARD_PADDING;
	int nContentRight = rectCard.right - SAGE_CARD_PADDING;

	int nAddBtnLeft = nContentRight - SAGE_CO_ADD_BTN_WIDTH;
	m_wndAddBtn.MoveWindow(nAddBtnLeft, nSearchTop, SAGE_CO_ADD_BTN_WIDTH, SAGE_BUTTON_HEIGHT);

	m_wndSearch.MoveWindow(
		nContentLeft, nSearchTop,
		nAddBtnLeft - SAGE_ACTION_GAP - nContentLeft, SAGE_EDIT_HEIGHT);

	int nListTop = nRowTop + SAGE_CO_SEARCH_ROW_HEIGHT;
	int nListHeight = rectCard.bottom - nListTop - SAGE_EDIT_BORDER_WIDTH;
	if (nListHeight < SAGE_RESULT_MIN_HEIGHT)
		nListHeight = SAGE_RESULT_MIN_HEIGHT;
	m_wndList.MoveWindow(
		rectCard.left + SAGE_EDIT_BORDER_WIDTH,
		nListTop,
		rectCard.Width() - SAGE_EDIT_BORDER_WIDTH * 2,
		nListHeight);
	UpdateListColumns();
}

int SageCompanyOrderPanel::LayoutEditCard(int nLeft, int nWidth) {
	LayoutCardHeader(m_wndCrudSection, nLeft, 0, nWidth);

	int nContentLeft = nLeft + SAGE_CARD_PADDING;
	int nContentRight = nLeft + nWidth - SAGE_CARD_PADDING;
	int nTop = GetCardContentTop(0) + SAGE_CARD_PADDING;

	m_wndOrderLabel.MoveWindow(
		nContentLeft, nTop, SAGE_CO_FORM_LABEL_WIDTH, SAGE_EDIT_HEIGHT);
	m_wndOrderEdit.MoveWindow(
		nContentLeft + SAGE_CO_FORM_LABEL_WIDTH + SAGE_CARD_ROW_GAP, nTop,
		SAGE_CO_ORDER_EDIT_WIDTH, SAGE_EDIT_HEIGHT);
	ApplyOrderEditTextRect();

	int nMoveLeft = nContentLeft + SAGE_CO_FORM_LABEL_WIDTH + SAGE_CARD_ROW_GAP
		+ SAGE_CO_ORDER_EDIT_WIDTH + SAGE_ACTION_GAP;
	m_wndMoveUpBtn.MoveWindow(nMoveLeft, nTop, SAGE_ICON_BUTTON_SIZE, SAGE_ICON_BUTTON_SIZE);
	m_wndMoveDownBtn.MoveWindow(
		nMoveLeft + SAGE_ICON_BUTTON_SIZE + SAGE_ACTION_GAP, nTop,
		SAGE_ICON_BUTTON_SIZE, SAGE_ICON_BUTTON_SIZE);

	nTop += SAGE_EDIT_HEIGHT + SAGE_CARD_ROW_GAP;
	m_wndNameLabel.MoveWindow(
		nContentLeft, nTop, SAGE_CO_FORM_LABEL_WIDTH, SAGE_EDIT_HEIGHT);
	int nNameEditLeft = nContentLeft + SAGE_CO_FORM_LABEL_WIDTH + SAGE_CARD_ROW_GAP;
	m_wndCompanyEdit.MoveWindow(
		nNameEditLeft, nTop, nContentRight - nNameEditLeft, SAGE_EDIT_HEIGHT);
	ApplyEditTextRect(m_wndCompanyEdit, SAGE_CO_NAME_TEXT_LEFT_PAD);

	nTop += SAGE_EDIT_HEIGHT + SAGE_CARD_ROW_GAP;
	m_nDividerTop = nTop;
	nTop += SAGE_CO_DIVIDER_HEIGHT + SAGE_CARD_ROW_GAP;
	int nHalfWidth = (nContentRight - nContentLeft - SAGE_ACTION_GAP) / 2;
	m_wndSaveBtn.MoveWindow(nContentLeft, nTop, nHalfWidth, SAGE_BUTTON_HEIGHT);
	m_wndCancelBtn.MoveWindow(
		nContentLeft + nHalfWidth + SAGE_ACTION_GAP, nTop, nHalfWidth, SAGE_BUTTON_HEIGHT);

	nTop += SAGE_BUTTON_HEIGHT + SAGE_CARD_ROW_GAP;
	m_wndDeleteBtn.MoveWindow(nContentLeft, nTop, nContentRight - nContentLeft, SAGE_BUTTON_HEIGHT);

	nTop += SAGE_BUTTON_HEIGHT + SAGE_CARD_ROW_GAP;
	m_wndGuide.MoveWindow(nContentLeft, nTop, nContentRight - nContentLeft, SAGE_CO_GUIDE_HEIGHT);
	return nTop + SAGE_CO_GUIDE_HEIGHT + SAGE_CARD_PADDING + SAGE_BORDER_THICKNESS;
}

void SageCompanyOrderPanel::SetCardRects(const CRect& rectList, const CRect& rectEdit) {
	if (m_rectListCard == rectList && m_rectEditCard == rectEdit)
		return;

	CRect rectStale;
	rectStale.UnionRect(m_rectListCard, m_rectEditCard);
	rectStale.UnionRect(rectStale, rectList);
	rectStale.UnionRect(rectStale, rectEdit);
	m_rectListCard = rectList;
	m_rectEditCard = rectEdit;
	if (rectStale.IsRectEmpty())
		return;

	rectStale.InflateRect(SAGE_CARD_REPAINT_MARGIN, SAGE_CARD_REPAINT_MARGIN);
	InvalidateRect(rectStale, TRUE);
}

BOOL SageCompanyOrderPanel::OnEraseBkgnd(CDC* pDC) {
	CRect rectClient;
	GetClientRect(&rectClient);
	pDC->FillSolidRect(rectClient, SAGE_COLOR_APP_BACKGROUND);

	CBrush brushCard(SAGE_COLOR_BORDER);
	if (!m_rectListCard.IsRectEmpty()) {
		pDC->FillSolidRect(m_rectListCard, SAGE_COLOR_PANEL);
		pDC->FrameRect(m_rectListCard, &brushCard);
	}
	if (!m_rectEditCard.IsRectEmpty()) {
		pDC->FillSolidRect(m_rectEditCard, SAGE_COLOR_PANEL);
		pDC->FrameRect(m_rectEditCard, &brushCard);
		pDC->FillSolidRect(
			m_rectEditCard.left + SAGE_CARD_PADDING,
			m_nDividerTop,
			m_rectEditCard.Width() - SAGE_CARD_PADDING * 2,
			SAGE_CO_DIVIDER_HEIGHT,
			SAGE_COLOR_LIST_GRID);
	}
	DrawEditBorder(pDC, m_wndOrderEdit);
	DrawEditBorder(pDC, m_wndCompanyEdit);
	return TRUE;
}

void SageCompanyOrderPanel::DrawEditBorder(CDC* pDC, CWnd& wnd) {
	if (!::IsWindow(wnd.GetSafeHwnd()) || !wnd.IsWindowVisible())
		return;
	CRect rect;
	wnd.GetWindowRect(&rect);
	ScreenToClient(&rect);
	rect.InflateRect(SAGE_EDIT_BORDER_WIDTH, SAGE_EDIT_BORDER_WIDTH);
	pDC->FillSolidRect(rect.left, rect.top, rect.Width(), SAGE_EDIT_BORDER_WIDTH, SAGE_COLOR_BORDER);
	pDC->FillSolidRect(rect.left, rect.bottom - SAGE_EDIT_BORDER_WIDTH, rect.Width(), SAGE_EDIT_BORDER_WIDTH, SAGE_COLOR_BORDER);
	pDC->FillSolidRect(rect.left, rect.top, SAGE_EDIT_BORDER_WIDTH, rect.Height(), SAGE_COLOR_BORDER);
	pDC->FillSolidRect(rect.right - SAGE_EDIT_BORDER_WIDTH, rect.top, SAGE_EDIT_BORDER_WIDTH, rect.Height(), SAGE_COLOR_BORDER);
}

HBRUSH SageCompanyOrderPanel::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
	HBRUSH hBrush = CWnd::OnCtlColor(pDC, pWnd, nCtlColor);
	if (pWnd->IsKindOf(RUNTIME_CLASS(CSageLabel)))
		return hBrush;
	pDC->SetTextColor(SAGE_COLOR_TEXT);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->SetBkColor(SAGE_COLOR_APP_BACKGROUND);
		return SageUiResources::GetBrush(SAGE_BG_APP);
	}
	if (nCtlColor == CTLCOLOR_EDIT || nCtlColor == CTLCOLOR_LISTBOX) {
		pDC->SetBkColor(SAGE_COLOR_PANEL);
		return SageUiResources::GetBrush(SAGE_BG_PANEL);
	}
	return hBrush;
}

void SageCompanyOrderPanel::UpdateListColumns() {
	if (!::IsWindow(m_wndList.GetSafeHwnd()))
		return;

	CRect rectList;
	m_wndList.GetClientRect(&rectList);
	m_wndList.SetColumnWidth(0, SAGE_CO_ORDER_COL_WIDTH);
	m_wndList.SetColumnWidth(1, max(0, rectList.Width() - SAGE_CO_ORDER_COL_WIDTH));
}

void SageCompanyOrderPanel::UpdatePanelState() {
	BOOL bAdding = (m_nPanelState == SAGE_CO_PANEL_ADD) ? TRUE : FALSE;
	BOOL bHasSelection = (m_nSelectedOrderId > 0) ? TRUE : FALSE;

	m_wndAddBtn.EnableWindow(!bAdding ? TRUE : FALSE);
	m_wndSaveBtn.EnableWindow((bAdding || bHasSelection) ? TRUE : FALSE);
	m_wndDeleteBtn.EnableWindow((!bAdding && bHasSelection) ? TRUE : FALSE);
	m_wndCancelBtn.EnableWindow((bAdding || bHasSelection) ? TRUE : FALSE);
	m_wndOrderEdit.EnableWindow((bAdding || bHasSelection) ? TRUE : FALSE);
	m_wndCompanyEdit.EnableWindow((bAdding || bHasSelection) ? TRUE : FALSE);
	m_wndSearch.EnableWindow(!bAdding ? TRUE : FALSE);

	int nSelectedIndex = FindSelectedIndex();
	BOOL bCanMove = (!bAdding && nSelectedIndex != SAGE_LIST_NO_ITEM) ? TRUE : FALSE;
	m_wndMoveUpBtn.EnableWindow((bCanMove && nSelectedIndex > 0) ? TRUE : FALSE);
	m_wndMoveDownBtn.EnableWindow(
		(bCanMove && nSelectedIndex < m_arrOrders.GetSize() - 1) ? TRUE : FALSE);

	CString strCount;
	strCount.Format(SAGE_UI_CO_COUNT_FORMAT, static_cast<int>(m_arrOrders.GetSize()));
	m_wndListSection.SetHintText(strCount);
}

void SageCompanyOrderPanel::FillEditFromSelection() {
	SageReceivableCompanyOrderDto dto;
	if (m_nSelectedOrderId > 0 && FindSelectedDto(dto)) {
		CString strOrder;
		strOrder.Format(SAGE_UI_CO_ORDER_FORMAT, dto.nSortOrder);
		m_wndOrderEdit.SetWindowTextW(strOrder);
		m_wndCompanyEdit.SetWindowTextW(dto.strCompanyName);
		return;
	}
	m_wndOrderEdit.SetWindowTextW(CString());
	m_wndCompanyEdit.SetWindowTextW(CString());
}

BOOL SageCompanyOrderPanel::FindSelectedDto(SageReceivableCompanyOrderDto& outDto) const {
	return FindOrderDto(m_nSelectedOrderId, outDto);
}

BOOL SageCompanyOrderPanel::FindOrderDto(int nOrderId, SageReceivableCompanyOrderDto& outDto) const {
	for (int i = 0; i < m_arrOrders.GetSize(); ++i) {
		if (m_arrOrders[i].nOrderId == nOrderId) {
			outDto = m_arrOrders[i];
			return TRUE;
		}
	}
	return FALSE;
}

void SageCompanyOrderPanel::RefreshList() {
	if (!::IsWindow(m_wndList.GetSafeHwnd()))
		return;

	CString strError;
	if (sageDBMgr.GetReceivableCompanyOrderService()->LoadAllCompanyOrders(m_arrOrders, strError) == FALSE) {
		ShowSageMessageBox(strError, MB_ICONERROR);
		return;
	}

	int nTopIndex = m_wndList.GetTopIndex();
	m_bRebuildingList = TRUE;
	m_wndList.SetRedraw(FALSE);
	m_wndList.DeleteAllItems();
	CString strFilterLower = m_strSearchKeyword;
	strFilterLower.MakeLower();
	for (int i = 0; i < m_arrOrders.GetSize(); ++i) {
		const SageReceivableCompanyOrderDto& dto = m_arrOrders[i];
		if (!strFilterLower.IsEmpty()) {
			CString strNameLower = dto.strCompanyName;
			strNameLower.MakeLower();
			if (strNameLower.Find(strFilterLower) < 0)
				continue;
		}
		int nItem = m_wndList.InsertItem(m_wndList.GetItemCount(), L"");
		CString strOrder;
		strOrder.Format(SAGE_UI_CO_ORDER_FORMAT, dto.nSortOrder);
		m_wndList.SetItemText(nItem, 0, strOrder);
		m_wndList.SetItemText(nItem, 1, dto.strCompanyName);
		m_wndList.SetItemData(nItem, static_cast<DWORD_PTR>(dto.nOrderId));
	}
	if (m_wndList.GetItemCount() > 0) {
		m_wndList.EnsureVisible(m_wndList.GetItemCount() - 1, FALSE);
		m_wndList.EnsureVisible(min(nTopIndex, m_wndList.GetItemCount() - 1), FALSE);
	}
	BOOL bSelectionRestored = FALSE;
	if (m_nSelectedOrderId > 0) {
		for (int i = 0; i < m_wndList.GetItemCount(); ++i) {
			if (static_cast<int>(m_wndList.GetItemData(i)) != m_nSelectedOrderId)
				continue;
			m_wndList.SetItemState(i, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
			m_wndList.EnsureVisible(i, FALSE);
			bSelectionRestored = TRUE;
			break;
		}
	}
	m_bRebuildingList = FALSE;
	if (bSelectionRestored && m_nPanelState == SAGE_CO_PANEL_IDLE)
		FillEditFromSelection();
	UpdatePanelState();
	Invalidate(FALSE);
	m_wndList.SetRedraw(TRUE);
	m_wndList.Invalidate();
}

void SageCompanyOrderPanel::OnAdd() {
	m_nPanelState = SAGE_CO_PANEL_ADD;
	m_nSelectedOrderId = 0;
	m_wndList.SetItemState(SAGE_LIST_NO_ITEM, 0, LVIS_SELECTED);
	m_wndOrderEdit.SetWindowTextW(CString());
	m_wndCompanyEdit.SetWindowTextW(CString());
	UpdatePanelState();
	m_wndCompanyEdit.SetFocus();
	Invalidate(FALSE);
}

void SageCompanyOrderPanel::AddCompanyOrder(const CString& strCompanyName, const CString& strOrder) {
	int nSortOrder = SAGE_CO_ORDER_FIRST;
	CString strOrderStr = strOrder;
	strOrderStr.Trim();
	if (strOrderStr.IsEmpty()) {
		for (int i = 0; i < m_arrOrders.GetSize(); ++i) {
			if (m_arrOrders[i].nSortOrder >= nSortOrder)
				nSortOrder = m_arrOrders[i].nSortOrder + 1;
		}
	} else {
		nSortOrder = _wtoi(strOrderStr);
	}

	SageReceivableCompanyOrderDto dto;
	dto.strCompanyName = strCompanyName;
	dto.nSortOrder = nSortOrder;
	int nNewOrderId = 0;
	CString strError;
	if (sageDBMgr.GetReceivableCompanyOrderService()->AddCompanyOrder(dto, nNewOrderId, strError) == FALSE) {
		ShowSageMessageBox(strError, MB_ICONERROR);
		return;
	}

	m_nPanelState = SAGE_CO_PANEL_IDLE;
	m_nSelectedOrderId = nNewOrderId;
	m_wndList.SetItemState(SAGE_LIST_NO_ITEM, 0, LVIS_SELECTED);
	RefreshList();
}

void SageCompanyOrderPanel::OnSave() {
	CString strCompanyName;
	CString strOrderStr;
	m_wndCompanyEdit.GetWindowTextW(strCompanyName);
	m_wndOrderEdit.GetWindowTextW(strOrderStr);
	strCompanyName.Trim();
	if (strCompanyName.IsEmpty()) {
		ShowSageMessageBox(SAGE_UI_CO_COMPANY_REQUIRED, MB_ICONWARNING);
		m_wndCompanyEdit.SetFocus();
		return;
	}

	if (m_nPanelState == SAGE_CO_PANEL_ADD) {
		AddCompanyOrder(strCompanyName, strOrderStr);
		return;
	}

	if (m_nSelectedOrderId <= 0) {
		ShowSageMessageBox(SAGE_UI_CO_SELECT_REQUIRED, MB_ICONWARNING);
		return;
	}

	SageReceivableCompanyOrderDto dto;
	if (!FindSelectedDto(dto))
		return;

	int nOldSortOrder = dto.nSortOrder;
	dto.strCompanyName = strCompanyName;
	strOrderStr.Trim();
	if (!strOrderStr.IsEmpty())
		dto.nSortOrder = _wtoi(strOrderStr);

	CString strError;
	if (sageDBMgr.GetReceivableCompanyOrderService()->ChangeCompanyOrder(dto, nOldSortOrder, strError) == FALSE) {
		ShowSageMessageBox(strError, MB_ICONERROR);
		return;
	}
	m_nPanelState = SAGE_CO_PANEL_IDLE;
	RefreshList();
}

void SageCompanyOrderPanel::OnDelete() {
	if (m_nSelectedOrderId <= 0) {
		ShowSageMessageBox(SAGE_UI_CO_SELECT_REQUIRED, MB_ICONWARNING);
		return;
	}

	SageReceivableCompanyOrderDto dto;
	FindSelectedDto(dto);

	CString strConfirm;
	strConfirm.Format(SAGE_UI_CO_DELETE_CONFIRM_FMT, dto.strCompanyName.GetString());
	if (ShowSageMessageBox(strConfirm, MB_YESNO | MB_ICONWARNING) != IDYES)
		return;

	CString strError;
	if (sageDBMgr.GetReceivableCompanyOrderService()->RemoveCompanyOrder(m_nSelectedOrderId, strError) == FALSE) {
		ShowSageMessageBox(strError, MB_ICONERROR);
		return;
	}
	m_nSelectedOrderId = 0;
	m_wndOrderEdit.SetWindowTextW(CString());
	m_wndCompanyEdit.SetWindowTextW(CString());
	RefreshList();
}

void SageCompanyOrderPanel::OnCancel() {
	if (m_nPanelState == SAGE_CO_PANEL_ADD) {
		m_nPanelState = SAGE_CO_PANEL_IDLE;
		FillEditFromSelection();
		UpdatePanelState();
		Invalidate(FALSE);
		return;
	}

	m_nSelectedOrderId = 0;
	m_wndList.SetItemState(SAGE_LIST_NO_ITEM, 0, LVIS_SELECTED);
	FillEditFromSelection();
	UpdatePanelState();
	Invalidate(FALSE);
}

int SageCompanyOrderPanel::FindSelectedIndex() const {
	for (int i = 0; i < m_arrOrders.GetSize(); ++i) {
		if (m_arrOrders[i].nOrderId == m_nSelectedOrderId)
			return i;
	}
	return SAGE_LIST_NO_ITEM;
}

void SageCompanyOrderPanel::MoveSelected(int nOffset) {
	int nIndex = FindSelectedIndex();
	if (nIndex == SAGE_LIST_NO_ITEM)
		return;

	int nTargetIndex = nIndex + nOffset;
	if (nTargetIndex < 0 || nTargetIndex >= m_arrOrders.GetSize())
		return;

	CString strError;
	if (sageDBMgr.GetReceivableCompanyOrderService()->SwapCompanyOrder(
		m_arrOrders[nIndex], m_arrOrders[nTargetIndex], strError) == FALSE) {
		ShowSageMessageBox(strError, MB_ICONERROR);
		return;
	}
	RefreshList();
	FillEditFromSelection();
}

void SageCompanyOrderPanel::OnMoveUp() {
	MoveSelected(-1);
}

void SageCompanyOrderPanel::OnMoveDown() {
	MoveSelected(1);
}

void SageCompanyOrderPanel::OnSearch() {
	m_strSearchKeyword = m_wndSearch.GetKeyword();
	m_strSearchKeyword.Trim();
	m_nSelectedOrderId = 0;
	m_wndOrderEdit.SetWindowTextW(CString());
	m_wndCompanyEdit.SetWindowTextW(CString());
	if (m_wndList.GetItemCount() > 0)
		m_wndList.EnsureVisible(0, FALSE);
	RefreshList();
}

void SageCompanyOrderPanel::OnListSelChanged(NMHDR* pNMHDR, LRESULT* pResult) {
	UNREFERENCED_PARAMETER(pNMHDR);
	*pResult = 0;
	if (m_bRebuildingList)
		return;

	int nSel = m_wndList.GetNextItem(SAGE_LIST_NO_ITEM, LVNI_SELECTED);
	m_nSelectedOrderId = (nSel >= 0) ? static_cast<int>(m_wndList.GetItemData(nSel)) : 0;
	if (m_nPanelState != SAGE_CO_PANEL_IDLE) {
		UpdatePanelState();
		return;
	}

	FillEditFromSelection();
	Invalidate(FALSE);
	UpdatePanelState();
}

void SageCompanyOrderPanel::OnListBeginDrag(NMHDR* pNMHDR, LRESULT* pResult) {
	NMLISTVIEW* pNM = reinterpret_cast<NMLISTVIEW*>(pNMHDR);
	*pResult = 0;
	if (m_nPanelState != SAGE_CO_PANEL_IDLE || pNM->iItem < 0)
		return;

	m_nDragItem = pNM->iItem;
	m_nDropItem = SAGE_LIST_NO_ITEM;
	SetCapture();
	SetTimer(ID_COORDER_DRAG_SCROLL_TIMER, SAGE_CO_DRAG_SCROLL_TIMER_MS, NULL);
}

void SageCompanyOrderPanel::OnMouseMove(UINT nFlags, CPoint point) {
	if (m_nDragItem != SAGE_LIST_NO_ITEM)
		UpdateDragTarget();
	CWnd::OnMouseMove(nFlags, point);
}

void SageCompanyOrderPanel::OnTimer(UINT_PTR nIDEvent) {
	if (nIDEvent == ID_COORDER_DRAG_SCROLL_TIMER && m_nDragItem != SAGE_LIST_NO_ITEM) {
		ScrollListDuringDrag();
		UpdateDragTarget();
		return;
	}
	CWnd::OnTimer(nIDEvent);
}

void SageCompanyOrderPanel::OnLButtonUp(UINT nFlags, CPoint point) {
	if (m_nDragItem == SAGE_LIST_NO_ITEM) {
		CWnd::OnLButtonUp(nFlags, point);
		return;
	}

	int nSourceItem = m_nDragItem;
	int nTargetItem = m_nDropItem;
	EndDrag();
	MoveItemToListPosition(nSourceItem, nTargetItem);
}

void SageCompanyOrderPanel::OnCaptureChanged(CWnd* pWnd) {
	if (m_nDragItem != SAGE_LIST_NO_ITEM)
		EndDrag();
	CWnd::OnCaptureChanged(pWnd);
}

CPoint SageCompanyOrderPanel::GetCursorInList() const {
	CPoint pt;
	::GetCursorPos(&pt);
	m_wndList.ScreenToClient(&pt);
	return pt;
}

void SageCompanyOrderPanel::ScrollListDuringDrag() {
	int nCount = m_wndList.GetItemCount();
	int nTopIndex = m_wndList.GetTopIndex();
	CRect rcTopRow;
	if (nCount <= 0 || !m_wndList.GetItemRect(nTopIndex, rcTopRow, LVIR_BOUNDS))
		return;

	CRect rcClient;
	m_wndList.GetClientRect(&rcClient);
	CPoint pt = GetCursorInList();
	if (pt.y < rcTopRow.top && nTopIndex > 0) {
		m_wndList.EnsureVisible(nTopIndex - 1, FALSE);
		return;
	}
	int nNextIndex = nTopIndex + m_wndList.GetCountPerPage();
	if (pt.y >= rcClient.bottom && nNextIndex < nCount)
		m_wndList.EnsureVisible(nNextIndex, FALSE);
}

void SageCompanyOrderPanel::UpdateDragTarget() {
	int nCount = m_wndList.GetItemCount();
	int nTopIndex = m_wndList.GetTopIndex();
	CRect rcTopRow;
	if (nCount <= 0 || !m_wndList.GetItemRect(nTopIndex, rcTopRow, LVIR_BOUNDS))
		return;

	CPoint pt = GetCursorInList();
	pt.x = rcTopRow.CenterPoint().x;
	int nTarget = m_wndList.HitTest(pt);
	if (nTarget == SAGE_LIST_NO_ITEM) {
		if (pt.y < rcTopRow.top)
			nTarget = nTopIndex;
		else
			nTarget = min(nTopIndex + m_wndList.GetCountPerPage(), nCount) - 1;
	}

	m_nDropItem = nTarget;
	if (nTarget == m_nDragItem)
		m_wndList.SetDropLine(SAGE_LIST_NO_ITEM, FALSE);
	else
		m_wndList.SetDropLine(nTarget, nTarget > m_nDragItem ? TRUE : FALSE);
}

void SageCompanyOrderPanel::EndDrag() {
	m_nDragItem = SAGE_LIST_NO_ITEM;
	m_nDropItem = SAGE_LIST_NO_ITEM;
	KillTimer(ID_COORDER_DRAG_SCROLL_TIMER);
	m_wndList.SetDropLine(SAGE_LIST_NO_ITEM, FALSE);
	if (GetCapture() == this)
		ReleaseCapture();
}

void SageCompanyOrderPanel::MoveItemToListPosition(int nSourceItem, int nTargetItem) {
	if (nTargetItem == SAGE_LIST_NO_ITEM || nTargetItem == nSourceItem)
		return;

	SageReceivableCompanyOrderDto dto;
	SageReceivableCompanyOrderDto dtoTarget;
	if (!FindOrderDto(static_cast<int>(m_wndList.GetItemData(nSourceItem)), dto) ||
		!FindOrderDto(static_cast<int>(m_wndList.GetItemData(nTargetItem)), dtoTarget))
		return;

	int nOldSortOrder = dto.nSortOrder;
	dto.nSortOrder = dtoTarget.nSortOrder;
	CString strError;
	if (sageDBMgr.GetReceivableCompanyOrderService()->ChangeCompanyOrder(dto, nOldSortOrder, strError) == FALSE) {
		ShowSageMessageBox(strError, MB_ICONERROR);
		return;
	}
	m_nSelectedOrderId = dto.nOrderId;
	RefreshList();
}
