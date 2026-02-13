#pragma once
#include <iostream>
#include <iomanip>
#include "libusb.h"
#include <string>

#define VID 0x054C
#define PID 0x05C4
#define BULK_EP_OUT     0x84
#define BULK_EP_IN      0x03

using namespace std;

/*        count = libusb_get_device_list(context, &list);
		assert(count > 0);

		for (size_t idx = 0; idx < count; ++idx) {
			libusb_device* device = list[idx];
			libusb_device_descriptor desc = { 0 };

			rc = libusb_get_device_descriptor(device, &desc);
			assert(rc == 0);

			if (desc.idVendor == 0x054c)
			{
				vendorDS4 = desc.idVendor;
				productDS4 = desc.idProduct;
			}

			printf("Vendor:Device = %04x:%04x\n", desc.idVendor, desc.idProduct);
		}*/

enum DPADState
{
	N,
	NE,
	E,
	SE,
	S,
	SW,
	W,
	NW
};

struct DS4State
{
	bool ps_button;
	int counter;
	bool tpad_click;

	bool up, down, left, right;
	bool cross, triangle, square, circle;

	int  battery_Level;

	int left_stick_axis_x;
	int left_stick_axis_y;
	int right_stick_axis_x;
	int right_stick_axis_y;

	bool left_stick_click;
	bool right_stick_click;

	bool L1;
	int L2;
	// int L2R2;
	// string Hammers;
	bool R1;
	int R2;


	int share;
	int options;


	int GyroX;
	int GyroY;
	int GyroZ;

	int AccelX;
	int AccelY;
	int AccelZ;

	int Typeface;
	int headphones;
	int bluetooth;

	int T_PAD;
	int T_PAD1 = 1;
	int T_PAD2 = 1;
	int Koord_finger1, Koord_finger2, Koord_finger3;
	int Koord_finger11, Koord_finger21, Koord_finger31;
	int xx = 0, yy = 0, x = 0, y = 0;

	const unsigned int lowMask1 = 0xF0;
	const unsigned int lowMask2 = 0x0F;



	DPADState dpad;


	//int rumble_l = 0,
	//    rumble_r = 0,
	//    r = 0,
	//    g = 0,
	//    b = 50,
	//    crc = 0,
	//    volume = 50,
	//    flash_bright = 150,
	//    flash_dark = 150;


};


class DS4Controller
{
public:
	~DS4Controller()
	{
		int r = 0;
		r = libusb_release_interface(handle, 0);
		if (r != 0)
		{
			AfxMessageBox(L"Something wrong in libusb_release_interface");
			return;
		}
		libusb_close(handle);
		libusb_exit(context);
	}

	void Connect()
	{
		int r = 0;

		r = libusb_init(&context);
		if (r < 0)
		{
			AfxMessageBox(L"Something wrong");
			return;
		}

		handle = libusb_open_device_with_vid_pid(context, VID, PID);
		if (handle == NULL)
		{
			AfxMessageBox(L"\nError in device opening!");
		}
		else
			AfxMessageBox(L"Device Opened!");


		if (libusb_kernel_driver_active(handle, 0) == 1)
		{
			AfxMessageBox(L"\nKernel Driver Active");
			if (libusb_detach_kernel_driver(handle, 0) == 0)
				AfxMessageBox(L"\nKernel Driver Detached!");
			else
			{
				AfxMessageBox(L"\nCouldn't detach kernel driver!\n");
			}
		}

		r = libusb_claim_interface(handle, 0);
		if (r < 0)
		{
			AfxMessageBox(L"\nCannot Claim Interface\n");
		}
		else
			AfxMessageBox(L"\nClaimed Interface\n");

	}

	void Update()
	{
		int r = 0;
		int received = 0;
		r = libusb_interrupt_transfer(handle, BULK_EP_OUT, data, 64, &received, 0);
		if (r != 0)
		{
			AfxMessageBox(L"Error libusb_bulk_transfer");
		}
		Parse();
		// make_ya_ne_znay_chto_yeto_za_data();
	}

	DS4State GetState()
	{
		return state;
	}
private:
	void Parse()
	{
		state.cross = data[5] & 0x20;
		state.triangle = data[5] & 0x80;
		state.square = data[5] & 0x10;
		state.circle = data[5] & 0x40;

		//state.right = data[5] & 0x;
	  //  state.left = data[5] & 0x4;
	   // state.down = data[5] & 0x05;
		//state.up = data[5] & 0x6;


		state.left_stick_axis_x = (int)data[1];
		state.left_stick_axis_y = (int)data[2];
		state.right_stick_axis_x = (int)data[3];
		state.right_stick_axis_y = (int)data[4];

		state.battery_Level = (int)data[12];

		state.L1 = (int)data[6] & 0x01;
		state.R1 = (int)data[6] & 0x02;


		// if (((int)data[8] == 0xFF)||((int)data[8]==0))//полностью нажатый курок
		 //{
		state.L2 = (int)data[8];
		// }
		// if (((int)data[9] == 0xFF)||((int)data[8] == 0))
		// {
		state.R2 = (int)data[9];
		// }



		state.left_stick_click = data[6] & 0x40;
		state.right_stick_click = data[6] & 0x80;

		state.share = (int)data[6] & 16;
		state.options = (int)data[6] & 32;

		state.dpad = (DPADState)(data[5] & 0xF);


		state.tpad_click = data[7] & 0x2;


		state.battery_Level = data[12];

		state.GyroX = data[14] << 8 | data[13];
		state.GyroY = data[16] << 8 | data[15];
		state.GyroZ = data[18] << 8 | data[17];


		state.AccelX = data[20] << 8 | data[19];
		state.AccelY = data[22] << 8 | data[21];
		state.AccelZ = data[24] << 8 | data[23];


		state.T_PAD1 = (int)data[35] & 0x80;
		state.T_PAD2 = (int)data[39] & 0x80;
		state.T_PAD = (int)data[34];


		state.Koord_finger1 = (int)data[40];
		state.Koord_finger2 = (int)data[41];
		state.Koord_finger3 = (int)data[42];

		int C1 = state.Koord_finger2 & state.lowMask1;
		int D1 = state.Koord_finger2 & state.lowMask2;

		state.xx = (D1 << 8) | state.Koord_finger1;
		//state.x = perfectTransformTPAD(state.x);
		state.yy = (state.Koord_finger3 << 4) | (C1 >> 4);
		//state.y = perfectTransformTPAD(state.y);

		state.Koord_finger11 = (int)data[36];
		state.Koord_finger21 = (int)data[37];
		state.Koord_finger31 = (int)data[38];

		int C2 = state.Koord_finger21 & state.lowMask1;
		int D2 = state.Koord_finger21 & state.lowMask2;

		state.x = (D2 << 8) | state.Koord_finger11;
		//state.xx = perfectTransformTPAD(state.xx);
		state.y = (state.Koord_finger31 << 4) | (C2 >> 4);
		//state.yy = perfectTransformTPAD(state.yy);
	}

	void make_ya_ne_znay_chto_yeto_za_data()
	{
		//Тип data
		ya_ne_znay_chto_yeto_za_data[0] = 0;
		//Код операции
		ya_ne_znay_chto_yeto_za_data[1] = 0;

		ya_ne_znay_chto_yeto_za_data[4] = 0;
		ya_ne_znay_chto_yeto_za_data[5] = 0;
		ya_ne_znay_chto_yeto_za_data[6] = 0;
		//Врум-врум.
		ya_ne_znay_chto_yeto_za_data[7] = 0;
		ya_ne_znay_chto_yeto_za_data[8] = 0;
		// R
		ya_ne_znay_chto_yeto_za_data[9] = 0;
		// G
		ya_ne_znay_chto_yeto_za_data[10] = 0;
		// B
		ya_ne_znay_chto_yeto_za_data[11] = 0;
		// volume
		ya_ne_znay_chto_yeto_za_data[25] = 0;

		/*	data = [0xf3,0x4,0x00]
		data.extend([rumble_l,rumble_r,r,g,b,flash_bright,flash_dark])
		data.extend([0]*8)
		data.extend([0x43,0x43,0x00,volume,0x85])
		*/
	}

	int perfectTransform(int in)
	{
		if (in > pow(2, 15))
		{
			return in - pow(2, 15);
		}
		else
		{
			return in + pow(2, 15);
		}
	}

	int perfectTransformTPAD(int in)
	{
		if (in > pow(2, 4))
		{
			return in - pow(2, 4);
		}
		else
		{
			return in + pow(2, 4);
		}
	}

	DS4State state;
	unsigned char data[64];
	unsigned char ya_ne_znay_chto_yeto_za_data[78];
	libusb_context* context = NULL;
	libusb_device_handle* handle = NULL;
};