// PS4_ControllerDlg.cpp : файл реализации
//

#include "stdafx.h"
#include "PS4_Controller.h"
#include "PS4_ControllerDlg.h"
#include "afxdialogex.h"
#include "libusb.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// диалоговое окно CPS4_ControllerDlg



CPS4_ControllerDlg::CPS4_ControllerDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CPS4_ControllerDlg::IDD, pParent)
	, battery(0)
	, gyrX(_T(""))
	, gyrY(_T(""))
	, gyrZ(_T(""))
	, accelX(_T(""))
	, accelY(_T(""))
	, accelZ(_T(""))
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CPS4_ControllerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, battery);
	DDX_Control(pDX, IDC_PROGRESS1, hammer1);
	DDX_Control(pDX, IDC_PROGRESS2, hammer2);
	DDX_Text(pDX, IDC_STATIC1, gyrX);
	DDX_Text(pDX, IDC_STATIC2, gyrY);
	DDX_Text(pDX, IDC_STATIC3, gyrZ);
	DDX_Text(pDX, IDC_STATIC4, accelX);
	DDX_Text(pDX, IDC_STATIC5, accelY);
	DDX_Text(pDX, IDC_STATIC6, accelZ);
}

BEGIN_MESSAGE_MAP(CPS4_ControllerDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON1, &CPS4_ControllerDlg::OnBnClickedButton1)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// обработчики сообщений CPS4_ControllerDlg

BOOL CPS4_ControllerDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Задает значок для этого диалогового окна.  Среда делает это автоматически,
	//  если главное окно приложения не является диалоговым
	SetIcon(m_hIcon, TRUE);			// Крупный значок
	SetIcon(m_hIcon, FALSE);		// Мелкий значок

	st1.Create(GetDlgItem(IDC_STICK1)->GetSafeHwnd());
	st2.Create(GetDlgItem(IDC_STICK2)->GetSafeHwnd());
	dpad.Create(GetDlgItem(IDC_DPAD)->GetSafeHwnd());
	tpad.Create(GetDlgItem(IDC_TPAD)->GetSafeHwnd());

	return TRUE;  // возврат значения TRUE, если фокус не передан элементу управления
}

// При добавлении кнопки свертывания в диалоговое окно нужно воспользоваться приведенным ниже кодом,
//  чтобы нарисовать значок.  Для приложений MFC, использующих модель документов или представлений,
//  это автоматически выполняется рабочей областью.

void CPS4_ControllerDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // контекст устройства для рисования

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Выравнивание значка по центру клиентского прямоугольника
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Нарисуйте значок
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// Система вызывает эту функцию для получения отображения курсора при перемещении
//  свернутого окна.
HCURSOR CPS4_ControllerDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


DWORD WINAPI MyProc(PVOID pv)
{
	CPS4_ControllerDlg* p = (CPS4_ControllerDlg*)pv;
	p->Update_F();
	return 0;
}

void CPS4_ControllerDlg::Update_F()
{
	ctrl.Connect();
	connect = true;
	while (1)
	{
		ctrl.Update();
	}
}

void CPS4_ControllerDlg::DrawImage(int id, CString path)
{
	CStatic* picturebox = (CStatic*)(GetDlgItem(id));
	CRect rect;
	picturebox->GetClientRect(rect);
	CClientDC dc(picturebox);
	CImage image;
	image.Load(path);
	CBitmap m_bitmap;
	m_bitmap.Attach(image.Detach());
	CDC memoryDC;
	memoryDC.CreateCompatibleDC(&dc);
	memoryDC.SelectObject(m_bitmap);
	BITMAP bmp;
	m_bitmap.GetBitmap(&bmp);
	dc.SetStretchBltMode(COLORONCOLOR);
	dc.StretchBlt(rect.left, rect.top, rect.Width(), rect.Height(), &memoryDC, 0, 0, bmp.bmWidth, bmp.bmHeight, SRCCOPY);
}


// КНОПОЧКА СТАРТA
void CPS4_ControllerDlg::OnBnClickedButton1()
{

	UpdateData(TRUE);
	if (!is_connect)
	{
		if (hThread == NULL)
		{
			hThread = CreateThread(NULL, 0, MyProc, this, 0, &dwThread);
		}
		is_connect = true;
	}
	SetTimer(1, 100, NULL);
}


void CPS4_ControllerDlg::Figures(int button, int dpadState = -1)
{
	switch (button)
	{

		/*case 0:
		{
			DrawImage(IDC_UP, L"up.png");
			break;
		}*/
	case 0:
	{

		switch (dpadState)
		{
		case (int)N:
		{
			dpad.DrawDpad(0, -255, -255, 255, 255, -255);
			break;
		}
		case NE:
		{
			dpad.DrawDpad(255, -255, -255, 255, 255, -255);
			break;
		}
		case E:
		{
			dpad.DrawDpad(255, 0, -255, 255, 255, -255);
			break;
		}
		case SE:
		{
			dpad.DrawDpad(255, 255, -255, 255, 255, -255);
			break;
		}
		case S:
		{
			dpad.DrawDpad(0, 255, -255, 255, 255, -255);
			break;

		case SW:
		{
			dpad.DrawDpad(-255, 255, -255, 255, 255, -255);
			break;
		}
		case W:
		{
			dpad.DrawDpad(-255, 0, -255, 255, 255, -255);
			break;
		}
		case NW:
		{
			dpad.DrawDpad(-255, -255, -255, 255, 255, -255);
			break;
		}
		}
		}
	}
	case 1:
	{
		//DrawImage(IDC_DOWN, L"down.png");
		break;
	}
	case 2:
	{
		//DrawImage(IDC_LEFT, L"left.png");
		break;
	}
	case 3:
	{
		//DrawImage(IDC_RIGHT, L"right.png");
		break;
	}

	case 4:
	{
		DrawImage(IDC_CROSS, L"cross.png");
		break;
	}
	case 5:
	{
		DrawImage(IDC_TRIANGLE, L"triangle.png");
		break;
	}
	case 6:
	{
		DrawImage(IDC_SQUARE, L"rectangle.png");
		break;
	}
	case 7:
	{
		DrawImage(IDC_CIRCLE, L"circle.png");
		break;
	}
	case 8:
	{
		DrawImage(IDC_STICK1, L"L3.png");
		break;
	}
	case 9:
	{
		DrawImage(IDC_STICK2, L"R3.png");
		break;
	}
	case 10:
	{
		DrawImage(IDC_L1, L"L1.png");
		break;
	}
	case 11:
	{
		DrawImage(IDC_R1, L"R1.png");
		break;
	}
	case 12:
	{
		DrawImage(IDC_SHARE, L"share.png");
		break;
	}
	case 13:
	{
		DrawImage(IDC_OPTIONS, L"options.png");
		break;
	}
	case 14:
	{
		DrawImage(IDC_TPAD, L"touchpad.png");
		break;
	}
	}
}


void CPS4_ControllerDlg::OnTimer(UINT_PTR nIDEvent)
{
	battery = ctrl.GetState().battery_Level * 100. / 255;
	UpdateData(FALSE);

	DrawImage(IDC_L1, L"фон.png");
	DrawImage(IDC_R1, L"фон.png");

	DrawImage(IDC_DPAD, L"фон.png");

	DrawImage(IDC_CROSS, L"фон.png");
	DrawImage(IDC_SQUARE, L"фон.png");
	DrawImage(IDC_TRIANGLE, L"фон.png");
	DrawImage(IDC_CIRCLE, L"фон.png");

	DrawImage(IDC_SHARE, L"фон.png");
	DrawImage(IDC_OPTIONS, L"фон.png");
	//DrawImage(IDC_TPAD, L"фон.png");

	DrawImage(IDC_STICK1, L"фон.png");
	DrawImage(IDC_STICK2, L"фон.png");


	int button = -1;
	int dpadstate = -1;
	/*if (ctrl.GetState().up) button = 0;
	if (ctrl.GetState().down) button = 1;
	if (ctrl.GetState().left) button = 2;
	if (ctrl.GetState().right) button = 3;*/
	if ((ctrl.GetState().dpad == 0) || (ctrl.GetState().dpad == 1) || (ctrl.GetState().dpad == 2) || (ctrl.GetState().dpad == 3) || (ctrl.GetState().dpad == 4) || (ctrl.GetState().dpad == 5) || (ctrl.GetState().dpad == 6) || (ctrl.GetState().dpad == 7))
	{
		button = 0;
		dpadstate = ctrl.GetState().dpad;
	}

	if (ctrl.GetState().cross) button = 4;
	if (ctrl.GetState().triangle) button = 5;
	if (ctrl.GetState().square) button = 6;
	if (ctrl.GetState().circle) button = 7;

	if (ctrl.GetState().left_stick_click) button = 8;

	if (ctrl.GetState().right_stick_click)button = 9;

	if (ctrl.GetState().L1)
		button = 10;
	if (ctrl.GetState().R1)button = 11;

	if (ctrl.GetState().share)button = 12;
	if (ctrl.GetState().options)button = 13;

	if (ctrl.GetState().tpad_click) button = 14;

	Figures(button, dpadstate);

	hammer1.SetRange(0, 100);
	hammer2.SetRange(0, 100);
	/*if (ctrl.GetState().L2)*/ hammer1.SetPos(ctrl.GetState().L2 * 100 / 255);
	/*if (ctrl.GetState().R2)*/ hammer2.SetPos(ctrl.GetState().R2 * 100 / 255);

	int st1_x = ctrl.GetState().left_stick_axis_x;
	int st1_y = ctrl.GetState().left_stick_axis_y;
	if (st1_x != 0 && st1_y != 0 && ctrl.GetState().left_stick_click == false) st1.DrawPoint(st1_x, st1_y, 0, 255, 255, 0);

	int st2_x = ctrl.GetState().right_stick_axis_x;
	int st2_y = ctrl.GetState().right_stick_axis_y;
	if (st2_x != 0 && st2_y != 0 && ctrl.GetState().right_stick_click == false)st2.DrawPoint(st2_x, st2_y, 0, 255, 255, 0);

	CString str;
	str.Format(_T("%d"), ctrl.GetState().GyroX);
	gyrX = str;

	str.Format(_T("%d"), ctrl.GetState().GyroY);
	gyrY = str;

	str.Format(_T("%d"), ctrl.GetState().GyroZ);
	gyrZ = str;

	str.Format(_T("%d"), ctrl.GetState().AccelX);
	accelX = str;

	str.Format(_T("%d"), ctrl.GetState().AccelY);
	accelY = str;

	str.Format(_T("%d"), ctrl.GetState().AccelZ);
	accelZ = str;

	UpdateData(FALSE);

	int F = ctrl.GetState().T_PAD;
	int F1 = ctrl.GetState().T_PAD1;
	int F2 = ctrl.GetState().T_PAD2;

	//if (ctrl.GetState().T_PAD1 == 0) MessageBox(L"Finger 1 is down");
	//if (ctrl.GetState().T_PAD2 == 0) MessageBox(L"Finger 2 is down");
	int x1 = ctrl.GetState().x;
	int y1 = ctrl.GetState().y;
	int x2 = ctrl.GetState().xx;
	int y2 = ctrl.GetState().yy;

	if ((ctrl.GetState().T_PAD1 == 0) && ((ctrl.GetState().T_PAD2 == 0)))
	{
		//DrawImage(IDC_TPAD, L"фон.png");
		//tpad.Draw2Points(x1, y1, x2, y2, 0, 2048, 1024, 0, true);
		//tpad.Draw2Points(x2, y2, x1, y1, 0, 2048, 1024, 0, true);
		tpad.Draw2Points(x1, y1, x2, y2, 0, 2048, 1024, 0, false);
	}
	else if ((ctrl.GetState().T_PAD1 == 0) || ((ctrl.GetState().T_PAD2 == 0)))	tpad.Draw2Points(x1, y1, x2, y2, 0, 2048, 1024, 0, true);


	CDialogEx::OnTimer(nIDEvent);
}


