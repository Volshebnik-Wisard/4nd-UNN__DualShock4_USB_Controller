// PS4_ControllerDlg.h : файл заголовка
//
#pragma once
#include "Drawer.h"
#include "DS4ControllerSource.h"

// диалоговое окно CPS4_ControllerDlg
class CPS4_ControllerDlg : public CDialogEx
{
	// Создание
public:
	CPS4_ControllerDlg(CWnd* pParent = NULL);	// стандартный конструктор

	// Данные диалогового окна
	enum { IDD = IDD_PS4_CONTROLLER_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// поддержка DDX/DDV


	// Реализация
protected:
	HICON m_hIcon;
	DWORD dwThread;
	HANDLE hThread;

	Drawer st1, st2, dpad, tpad;
	// Созданные функции схемы сообщений
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	void Update_F();
	void Figures(int figur, int);
	DS4Controller ctrl;
	bool connect = false;
	bool is_connect = false;
	afx_msg void OnBnClickedButton1();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	void DrawImage(int id, CString path);

	double battery;
	CProgressCtrl hammer1;
	CProgressCtrl hammer2;

	CString gyrX;
	CString gyrY;
	CString gyrZ;

	CString accelX;
	CString accelY;
	CString accelZ;
};
