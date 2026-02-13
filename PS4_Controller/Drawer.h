#pragma once
#include <afxwin.h>
#include <vector>

using namespace std;

class Drawer
{
	CRect frame;//прямоугольник области рисования
	CWnd* wnd;//указатель на объект окна, области рисования
	CDC* dc;//контекста рисования, привязанный к области рисования
	CDC memDC;//контекст рисования,привязанный к памяти
	CBitmap bmp;//память для контекста рисования memDC,
	//класс Bitmap позволяет работать с битами растрового изображения
	bool init;//флаг для отслеживания состояния инициализации класса 

	CPen subgrid_pen;//перо для рисования подсетки
	CPen grid_pen;//перо для рисования сетки
	CPen data_pen;//перо для рисования графика
	CFont font;//шрифт 

	int actual_top;
	int actual_bottom;
	int actual_left;
	int actual_right;

	vector<double> y;
	vector<double> x;
	double data_y_max, data_y_min, data_x_max, data_x_min;
public:
	void Create(HWND hWnd)
	{
		wnd = CWnd::FromHandle(hWnd);//получаем указатель на окно
		wnd->GetClientRect(frame);//извлечение прямоугольника(рабочей/клиентской области рисования) окна
		dc = wnd->GetDC();//контекст рисования в этом окне
		memDC.CreateCompatibleDC(dc);//создаем буфер-контекст(контекст устройства памяти)
		bmp.CreateCompatibleBitmap(dc, frame.Width(), frame.Height());//создаем растровое изображение(нужного размера) 
		memDC.SelectObject(&bmp);//выбираем растровое изображение(с нужным размером) для использования буфер-контекста

		subgrid_pen.CreatePen(PS_DOT, 1, RGB(200, 200, 200));//характеристика пера
		grid_pen.CreatePen(PS_SOLID, 1, RGB(0, 0, 0));//характеристика пера
		data_pen.CreatePen(PS_SOLID, 3, RGB(0, 0, 0));//характеристиа пера
		//шрифт
		font.CreateFontW(18, 0, 0, 0,
			FW_DONTCARE,
			FALSE,				// Курсив
			FALSE,				// Подчеркнутый
			FALSE,				// Перечеркнутый
			DEFAULT_CHARSET,	// Набор символов
			OUT_OUTLINE_PRECIS,	// Точность соответствия.	
			CLIP_DEFAULT_PRECIS,//  
			CLEARTYPE_QUALITY,	// Качество
			VARIABLE_PITCH,		//
			TEXT("Times New Roman")		//
		);

		init = true;
	}

	//метод рисования сетки и графика
	void Draw(vector<double>& data, double xMin, double xMax, double yMin, double yMax, vector<double>& keys = vector<double>())
	{
		if (!init) return;

		int padding = 22;//расст. от краев рамки
		int left_keys_padding = 20;//расст. для записи значений по вертикальной оси(слева)
		int bottom_keys_padding = 10;// расст.для записи значений по горизонтальной оси(снизу)
		int actual_width = frame.Width() - 2 * padding - left_keys_padding;//ширина графика
		int actual_height = frame.Height() - 2 * padding - bottom_keys_padding;//высота графика

		actual_top = padding;
		actual_bottom = actual_top + actual_height;
		actual_left = padding + left_keys_padding;
		actual_right = actual_left + actual_width;
		memDC.FillSolidRect(frame, RGB(255, 255, 255));//фон рамки-белый

		unsigned int grid_size = 10;//на сколько частей делим оси

		memDC.SelectObject(&subgrid_pen);//выбор пера для подсетки
		//рисуем подсетку
		for (double i = 0.5; i < grid_size; i += 1.0)
		{
			//вертикальные
			memDC.MoveTo(actual_left + i * actual_width / grid_size, actual_top);
			memDC.LineTo(actual_left + i * actual_width / grid_size, actual_bottom);
			//горизонтальные
			memDC.MoveTo(actual_left, actual_top + i * actual_height / grid_size);
			memDC.LineTo(actual_right, actual_top + i * actual_height / grid_size);
		}
		memDC.SelectObject(&grid_pen);//выбор пера для сетки
		//рисуем сетку
		for (double i = 0.0; i < grid_size + 1; i += 1.0)
		{
			//вертикальные
			memDC.MoveTo(actual_left + i * actual_width / grid_size, actual_top);//выбор точки
			memDC.LineTo(actual_left + i * actual_width / grid_size, actual_bottom);//линия до этой точки
			//горизонтальные
			memDC.MoveTo(actual_left, actual_top + i * actual_height / grid_size);
			memDC.LineTo(actual_right, actual_top + i * actual_height / grid_size);
		}


		if (data.empty()) return;
		if (keys.size() != data.size())
		{
			keys.resize(data.size());
			for (int i = 0; i < keys.size(); i++)
			{
				keys[i] = i;
			}
		}
		memDC.SelectObject(&data_pen);//выбор пера для графика
		data_y_max = (yMax), data_y_min = (yMin);
		data_x_max = (xMax), data_x_min = (xMin);
		//преобразование координат в экранные
		vector<double> y = convert_range(data, actual_top, actual_bottom, data_y_max, data_y_min);
		vector<double> x = convert_range(keys, actual_right, actual_left, data_x_max, data_x_min);
		//рисуем график
		memDC.MoveTo(x[0], y[0]);
		for (unsigned int i = 0; i < y.size(); i++)
		{
			memDC.LineTo(x[i], y[i]);
		}
		//подписываем значения по осям
		memDC.SelectObject(&font);
		memDC.SetTextColor(RGB(0, 0, 0));

		for (int i = 0; i < grid_size / 2 + 1; i++)
		{
			CString str;
			str.Format(L"%.1f", data_x_min + i * (data_x_max - data_x_min) / (grid_size / 2));
			memDC.TextOutW(actual_left + (double)i * actual_width / (grid_size / 2) - bottom_keys_padding, actual_bottom + bottom_keys_padding / 2, str);

			str.Format(L"%.1f", data_y_min + i * (data_y_max - data_y_min) / (grid_size / 2));
			memDC.TextOutW(actual_left - 1.5 * left_keys_padding, actual_bottom - (double)i * actual_height / (grid_size / 2) - bottom_keys_padding, str);
		}

		dc->BitBlt(0, 0, frame.Width(), frame.Height(), &memDC, 0, 0, SRCCOPY);//копируем изображение 
		//из памяти на поврхность рисования
	}

	//метод рисования сетки
	void DrawGrid(vector<double>& data, double xMin, double xMax, double yMin, double yMax, vector<double>& keys = vector<double>()) {
		if (!init) return;

		int padding = 22;
		int left_keys_padding = 20;
		int bottom_keys_padding = 10;

		int actual_width = frame.Width() - 2 * padding - left_keys_padding;
		int actual_height = frame.Height() - 2 * padding - bottom_keys_padding;

		actual_top = padding;
		actual_bottom = actual_top + actual_height;
		actual_left = padding + left_keys_padding;
		actual_right = actual_left + actual_width;

		memDC.FillSolidRect(frame, RGB(255, 255, 255));
		unsigned int grid_size = 10;

		memDC.SelectObject(&subgrid_pen);

		for (double i = 0.5; i < grid_size; i += 1.0)
		{
			memDC.MoveTo(actual_left + i * actual_width / grid_size, actual_top);
			memDC.LineTo(actual_left + i * actual_width / grid_size, actual_bottom);
			memDC.MoveTo(actual_left, actual_top + i * actual_height / grid_size);
			memDC.LineTo(actual_right, actual_top + i * actual_height / grid_size);
		}


		memDC.SelectObject(&grid_pen);

		for (double i = 0.0; i < grid_size + 1; i += 1.0)
		{
			memDC.MoveTo(actual_left + i * actual_width / grid_size, actual_top);
			memDC.LineTo(actual_left + i * actual_width / grid_size, actual_bottom);
			memDC.MoveTo(actual_left, actual_top + i * actual_height / grid_size);
			memDC.LineTo(actual_right, actual_top + i * actual_height / grid_size);
		}

		if (data.empty()) return;

		if (keys.size() != data.size())
		{
			keys.resize(data.size());
			for (int i = 0; i < keys.size(); i++)
			{
				keys[i] = i;
			}
		}
		double data_y_max(yMax), data_y_min(yMin);
		double data_x_max(xMax), data_x_min(xMin);

		y = convert_range(data, actual_top, actual_bottom, data_y_max, data_y_min);
		x = convert_range(keys, actual_right, actual_left, data_x_max, data_x_min);
		memDC.SelectObject(&font);
		memDC.SetTextColor(RGB(0, 0, 0));

		for (int i = 0; i < grid_size / 2 + 1; i++)
		{
			for (int i = 0; i < grid_size / 2 + 1; i++)
			{
				CString str;
				str.Format(L"%.1f", data_x_min + i * (data_x_max - data_x_min) / (grid_size / 2));
				memDC.TextOutW(actual_left + (double)i * actual_width / (grid_size / 2) - bottom_keys_padding, actual_bottom + bottom_keys_padding / 2, str);

				str.Format(L"%.1f", data_y_min + i * (data_y_max - data_y_min) / (grid_size / 2));
				memDC.TextOutW(actual_left - 1.5 * left_keys_padding, actual_bottom - (double)i * actual_height / (grid_size / 2) - bottom_keys_padding, str);
			}
		}

		dc->BitBlt(0, 0, frame.Width(), frame.Height(), &memDC, 0, 0, SRCCOPY);
	}

	//метод,отвечающий за постепенную отрисовку графика(эффект анимации)[каждый раз(number) следующую точку]
	void DrawAnimation(int number, int n, bool cylinder = false) {
		if (!init) return;

		memDC.SelectObject(&data_pen);//выбор пера для графика
		memDC.MoveTo(x[number], y[number]);
		memDC.LineTo(x[number + 1], y[number + 1]);
		CPen data_pen_drowDots(PS_SOLID, 2, RGB(0, 0, 0));
		int drowDots = 10;//для размера цилиндра на экране
		memDC.SelectObject(&data_pen_drowDots);
		dc->BitBlt(0, 0, frame.Width(), frame.Height(), &memDC, 0, 0, SRCCOPY);
		if (cylinder)
		{

			dc->MoveTo(actual_left - data_x_min * (actual_right - actual_left) / (data_x_max - data_x_min), actual_bottom - data_y_min * (actual_top - actual_bottom) / (data_y_max - data_y_min));
			dc->LineTo(x[number + 1], y[number + 1]);
			dc->Ellipse(x[number + 1] + drowDots, y[number + 1] + drowDots, x[number + 1] - drowDots, y[number + 1] - drowDots);
		}
		/*if (number >= n - 1) {
			memDC.FillSolidRect(frame, RGB(255, 255, 255));
			dc->BitBlt(0, 0, frame.Width(), frame.Height(), &memDC, 0, 0, SRCCOPY);
		}*/
	}
	void DrawPoint(int x, int y, int xmin, int xmax, int ymin, int ymax)
	{
		if (!init) return;
		vector<double>xx = { (double)x };
		vector<double>yy = { (double)y };
		yy = convert_range(yy, 0, frame.Height(), ymax, ymin);
		xx = convert_range(xx, frame.Width(), 0, xmax, xmin);
		x = xx[0];
		y = yy[0];
		memDC.FillSolidRect(frame, RGB(255, 255, 255));
		memDC.SelectObject(&data_pen);//выбор пера для графика
		memDC.Ellipse(x + 2, y + 2, x - 2, y - 2);
		dc->BitBlt(0, 0, frame.Width(), frame.Height(), &memDC, 0, 0, SRCCOPY);

	}
	void Draw2Points(int x1, int y1, int x2, int y2, int xmin, int xmax, int ymin, int ymax, bool drawone = true)
	{
		if (!init) return;

		vector<double>xx = { (double)x1,(double)x2 };
		vector<double>yy = { (double)y1 ,(double)y2 };
		yy = convert_range(yy, 0, frame.Height(), ymax, ymin);
		xx = convert_range(xx, frame.Width(), 0, xmax, xmin);
		x1 = xx[0];
		y1 = yy[0];
		x2 = xx[1];
		y2 = yy[1];

		memDC.FillSolidRect(frame, RGB(255, 255, 255));
		memDC.SelectObject(&data_pen);
		memDC.Ellipse(x1 + 2, y1 + 2, x1 - 2, y1 - 2);
		if (!drawone)
		{
			memDC.Ellipse(x2 + 2, y2 + 2, x2 - 2, y2 - 2);
		}

		dc->BitBlt(0, 0, frame.Width(), frame.Height(), &memDC, 0, 0, SRCCOPY);
	}

	void DrawDpad(int x, int y, int xmin, int xmax, int ymin, int ymax)
	{
		if (!init) return;
		vector<double>xx = { 0, (double)x };
		vector<double>yy = { 0,(double)y };
		yy = convert_range(yy, 0, frame.Height(), -255, 255);
		xx = convert_range(xx, frame.Width(), 0, 255, -255);
		int x0 = xx[0];
		int y0 = yy[0];
		x = xx[1];
		y = yy[1];
		memDC.FillSolidRect(frame, RGB(255, 255, 255));
		memDC.SelectObject(&data_pen);//выбор пера для графика
		memDC.MoveTo(x0, y0);
		memDC.LineTo(x, y);
		dc->BitBlt(0, 0, frame.Width(), frame.Height(), &memDC, 0, 0, SRCCOPY);
	}

	//преобразование координат в экранные
	vector<double> convert_range(vector <double>& data, double outmax, double outmin, double inmax, double inmin)
	{
		vector<double> output = data;
		double k = (outmax - outmin) / (inmax - inmin);
		for (auto& item : output)
		{
			item = (item - inmin) * k + outmin;
		}

		return output;
	}
};


