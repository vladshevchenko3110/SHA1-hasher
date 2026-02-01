
// MFCApp1Dlg.h: файл заголовка
//

#pragma once
// Диалоговое окно CMFCApp1Dlg
class CMFCApp1Dlg : public CDialogEx
{
// Создание
public:
	CMFCApp1Dlg(CWnd* pParent = nullptr);	// стандартный конструктор

// Данные диалогового окна
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MFCAPP1_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// поддержка DDX/DDV

protected:
	CFont m_Font;
// Реализация
protected:
	HICON m_hIcon;
	CComboBox m_comboThreads;
	// Созданные функции схемы сообщений
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedButton2();
	
	afx_msg void OnCbnSelchangeCombo3();
	
	afx_msg void OnBnClickedButton3();

	
	afx_msg void UpdateControlsState();
	
	afx_msg void ProcessFile();
};

