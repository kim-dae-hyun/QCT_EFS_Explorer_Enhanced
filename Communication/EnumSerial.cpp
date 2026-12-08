/************************************************************************* 
* Serial port enumeration routines
*
* The EnumSerialPort function will populate an array of SSerInfo structs,
* each of which contains information about one serial port present in
* the system. Note that this code must be linked with setupapi.lib,
* which is included with the Win32 SDK.
*
* by Zach Gorman <gormanjz@hotmail.com>
*
* Copyright (c) 2002 Archetype Auction Software, Inc. All rights reserved.
*
* Redistribution and use in source and binary forms, with or without
* modification, are permitted provided that the following condition is
* met: Redistributions of source code must retain the above copyright
* notice, this condition and the following disclaimer.
*
* THIS SOFTWARE IS PROVIDED "AS IS" AND ANY EXPRESSED OR IMPLIED
* WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
* OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
* DISCLAIMED. IN NO EVENT SHALL ARCHETYPE AUCTION SOFTWARE OR ITS
* AFFILIATES BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
* EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
* PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
* PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
* LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
* NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
* SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
************************************************************************/

// For MFC
#include "stdafx.h"

#pragma comment(lib, "Setupapi.lib")


// The next 3 includes are needed for serial port enumeration
#include <objbase.h>
#include <initguid.h>
#include <Setupapi.h>

#include "EnumSerial.h"

// The following define is from ntddser.h in the DDK. It is also
// needed for serial port enumeration.
#ifndef GUID_CLASS_COMPORT
DEFINE_GUID(GUID_CLASS_COMPORT, 0x86e0d1e0L, 0x8089, 0x11d0, 0x9c, 0xe4, \
			0x08, 0x00, 0x3e, 0x30, 0x1f, 0x73);
#endif

/* MCCI ¥ìa¢ÒoAI©öo GUID, kys, 2003.02.06 */
#ifndef GUID_MCCI_DIAG_PORT
DEFINE_GUID(GUID_MCCI_DIAG_PORT, 0xd17617d3, 0x4abd, 0x474c, 0x89, 0xbf, \
			0x45, 0x5f, 0x14, 0x80, 0x5f, 0x43);
#endif

//---------------------------------------------------------------
// Helpers for enumerating the available serial ports.
// These throw a CString on failure, describing the nature of
// the error that occurred.

void EnumPortsWdm(CArray<SSerInfo,SSerInfo&> &asi);
void EnumPortsWNt4(CArray<SSerInfo,SSerInfo&> &asi);
void EnumPortsW9x(CArray<SSerInfo,SSerInfo&> &asi);
void SearchPnpKeyW9x(HKEY hkPnp, BOOL bUsbDevice, CArray<SSerInfo,SSerInfo&> &asi);
void SearchPnpKeyW9x_ConVerterDriver(HKEY hkPnp, BOOL bUsbDevice, CArray<SSerInfo,SSerInfo&> &asi);  // +hoya235 03-06-10


//---------------------------------------------------------------
// Routine for enumerating the available serial ports.
// Throws a CString on failure, describing the error that
// occurred. If bIgnoreBusyPorts is TRUE, ports that can't
// be opened for read/write access are not included.

void EnumSerialPorts(CArray<SSerInfo,SSerInfo&> &asi, BOOL bIgnoreBusyPorts)
{
	// Clear the output array
	asi.RemoveAll();
	EnumPortsWdm(asi);


	for (int ii=0; ii<asi.GetSize(); ii++)
	{
		SSerInfo& rsi = asi[ii];    

		// +hoya235 03-06-11
		if((rsi.strFriendlyName==_T("LG"))||
			(rsi.strFriendlyName==_T("LG CDMA USB Modem (VCOMM)"))||
			(rsi.strFriendlyName.Find(_T("LG CDMA USB Modem"))!=-1))
				asi.RemoveAt(ii);
		// -hoya235 03-06-11

		if (bIgnoreBusyPorts) {
			// Only display ports that can be opened for read/write
			HANDLE hCom = CreateFile(rsi.strDevPath,
				GENERIC_READ | GENERIC_WRITE,
				0,    /* comm devices must be opened w/exclusive-access */
				NULL, /* no security attrs */
				OPEN_EXISTING, /* comm devices must use OPEN_EXISTING */
				0,    /* not overlapped I/O */
				NULL  /* hTemplate must be NULL for comm devices */
				);
			if (hCom == INVALID_HANDLE_VALUE) {
				// It can't be opened; remove it.
				asi.RemoveAt(ii);
				ii--;               
				continue;
			}
			else {
				// It can be opened! Close it and add it to the list
				::CloseHandle(hCom);
			}
		}

		// Come up with a name for the device.
		// If there is no friendly name, use the port name.
		if (rsi.strFriendlyName.IsEmpty())
			rsi.strFriendlyName = rsi.strPortName;

		// If there is no description, try to make one up from
		// the friendly name.
		if (rsi.strPortDesc.IsEmpty()) {
			// If the port name is of the form "ACME Port (COM3)"
			// then strip off the " (COM3)"
			rsi.strPortDesc = rsi.strFriendlyName;
			int startdex = rsi.strPortDesc.Find(_T("("));
			int enddex = rsi.strPortDesc.Find(_T(")"));
			if (startdex > 0 && enddex == 
				(rsi.strPortDesc.GetLength()-1))
				rsi.strPortDesc = rsi.strPortDesc.Left(startdex);
		}
	}
}

// Helpers for EnumSerialPorts

void EnumPortsWdm(CArray<SSerInfo,SSerInfo&> &asi)
{
	CString strErr;
	// Create a device information set that will be the container for 
	// the device interfaces.
	GUID *guidDev = (GUID*) &GUID_CLASS_COMPORT;

	HDEVINFO hDevInfo = INVALID_HANDLE_VALUE;
	SP_DEVICE_INTERFACE_DETAIL_DATA *pDetData = NULL;

	try {
		hDevInfo = SetupDiGetClassDevs( guidDev,
			NULL,
			NULL,
			DIGCF_PRESENT | DIGCF_DEVICEINTERFACE
			);

		if(hDevInfo == INVALID_HANDLE_VALUE) 
		{
			strErr.Format(_T("SetupDiGetClassDevs failed. (err=%lx)"),
				GetLastError());
			throw strErr;
		}

		// Enumerate the serial ports
		BOOL bOk = TRUE;
		SP_DEVICE_INTERFACE_DATA ifcData;
		DWORD dwDetDataSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA) + 256;
		pDetData = (SP_DEVICE_INTERFACE_DETAIL_DATA*) new char[dwDetDataSize];
		// This is required, according to the documentation. Yes,
		// it's weird.
		ifcData.cbSize = sizeof(SP_DEVICE_INTERFACE_DATA);
		pDetData->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA);
		for (DWORD ii=0; bOk; ii++) {
			bOk = SetupDiEnumDeviceInterfaces(hDevInfo,
				NULL, guidDev, ii, &ifcData);
			if (bOk) {
				// Got a device. Get the details.
				SP_DEVINFO_DATA devdata = {sizeof(SP_DEVINFO_DATA)};
				bOk = SetupDiGetDeviceInterfaceDetail(hDevInfo,
					&ifcData, pDetData, dwDetDataSize, NULL, &devdata);
				if (bOk) {
					CString strDevPath(pDetData->DevicePath);
					// Got a path to the device. Try to get some more info.
					TCHAR fname[256];
					TCHAR desc[256];
					BOOL bSuccess = SetupDiGetDeviceRegistryProperty(
						hDevInfo, &devdata, SPDRP_FRIENDLYNAME, NULL,
						(PBYTE)fname, sizeof(fname), NULL);
					bSuccess = bSuccess && SetupDiGetDeviceRegistryProperty(
						hDevInfo, &devdata, SPDRP_DEVICEDESC, NULL,
						(PBYTE)desc, sizeof(desc), NULL);
					BOOL bUsbDevice = FALSE;
					TCHAR locinfo[256];
					if (SetupDiGetDeviceRegistryProperty(
						hDevInfo, &devdata, SPDRP_LOCATION_INFORMATION, NULL,
						(PBYTE)locinfo, sizeof(locinfo), NULL))
					{
						// Just check the first three characters to determine
						// if the port is connected to the USB bus. This isn't
						// an infallible method; it would be better to use the
						// BUS GUID. Currently, Windows doesn't let you query
						// that though (SPDRP_BUSTYPEGUID seems to exist in
						// documentation only).
						bUsbDevice = (_tcscmp(locinfo, _T("USB"))==0);
					}
					if (bSuccess) {
						// Add an entry to the array
						SSerInfo si;
						si.strDevPath = strDevPath;
						si.strFriendlyName = fname;
						si.strPortDesc = desc;
						si.bUsbDevice = bUsbDevice;
						asi.Add(si);
					}

				}
				else {
					strErr.Format(_T("SetupDiGetDeviceInterfaceDetail failed. (err=%lx)"),
						GetLastError());
					throw strErr;
				}
			}
			else {
				DWORD err = GetLastError();
				if (err != ERROR_NO_MORE_ITEMS) {
					strErr.Format(_T("SetupDiEnumDeviceInterfaces failed. (err=%lx)"), err);
					throw strErr;
				}
			}
		}
	}
	catch (CString strCatchErr) {
		strErr = strCatchErr;
	}

	if (pDetData != NULL)
		delete [] (char*)pDetData;
	if (hDevInfo != INVALID_HANDLE_VALUE)
		SetupDiDestroyDeviceInfoList(hDevInfo);

	if (!strErr.IsEmpty())
		throw strErr;
}

void EnumPortsWNt4(CArray<SSerInfo,SSerInfo&> &asi)
{
	// NT4's driver model is totally different, and not that
	// many people use NT4 anymore. Just try all the COM ports
	// between 1 and 16
	SSerInfo si;
	for (int ii=1; ii<=16; ii++) {
		CString strPort;
		strPort.Format(_T("COM%d"),ii);
		si.strDevPath = CString("\\\\.\\") + strPort;
		si.strPortName = strPort;
		asi.Add(si);
	}
}

void EnumPortsW9x(CArray<SSerInfo,SSerInfo&> &asi)
{
	// Look at all keys in HKLM\Enum, searching for subkeys named
	// *PNP0500 and *PNP0501. Within these subkeys, search for
	// sub-subkeys containing value entries with the name "PORTNAME"
	// Search all subkeys of HKLM\Enum\USBPORTS for PORTNAME entries.

	// First, open HKLM\Enum
	HKEY hkEnum			= NULL;
	HKEY hkSubEnum		= NULL;
	HKEY hkSubSubEnum	= NULL;

	try {
		if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, _T("Enum"), 0, KEY_READ, &hkEnum) != ERROR_SUCCESS)
			throw CString("Could not read from HKLM\\Enum");

		// Enumerate the subkeys of HKLM\Enum
		TCHAR acSubEnum[128];
		DWORD dwSubEnumIndex= 0;
		DWORD dwSize		= sizeof(acSubEnum);

		while (RegEnumKeyEx(hkEnum, dwSubEnumIndex++, acSubEnum, &dwSize, NULL, NULL, NULL, NULL) == ERROR_SUCCESS)
		{
			HKEY hkSubEnum = NULL;

			if (RegOpenKeyEx(hkEnum, acSubEnum, 0, KEY_READ, &hkSubEnum) != ERROR_SUCCESS)
				throw CString("Could not read from HKLM\\Enum\\")+acSubEnum;

			// Enumerate the subkeys of HKLM\Enum\*\, looking for keys
			// named *PNP0500 and *PNP0501 (or anything in USBPORTS)
			BOOL bUsbDevice = (_tcscmp(acSubEnum, _T("USBPORTS"))==0);
			BOOL bMCCIDevice= (_tcscmp(acSubEnum, _T("LGATCR"))==0);
			BOOL bLGSIDevice= (_tcscmp(acSubEnum, _T("USB"))==0);
			TCHAR acSubSubEnum[128];
			dwSize = sizeof(acSubSubEnum);  // set the buffer size
			DWORD dwSubSubEnumIndex = 0;

			while (RegEnumKeyEx(hkSubEnum, dwSubSubEnumIndex++, acSubSubEnum,
				&dwSize, NULL, NULL, NULL, NULL) == ERROR_SUCCESS)
			{
				BOOL bMatch = (_tcscmp(acSubSubEnum,_T("*PNP0500"))==0 || _tcscmp(acSubSubEnum,_T("*PNP0501"))==0 || bUsbDevice);

				if (bMatch) {
					HKEY hkSubSubEnum = NULL;

					if (RegOpenKeyEx(hkSubEnum, acSubSubEnum, 0, KEY_READ, &hkSubSubEnum) != ERROR_SUCCESS)
						throw CString("Could not read from HKLM\\Enum\\") + acSubEnum + "\\" + acSubSubEnum;

					SearchPnpKeyW9x(hkSubSubEnum, bUsbDevice, asi);

					RegCloseKey(hkSubSubEnum);
					hkSubSubEnum = NULL;
				}

				if (bMCCIDevice) {				// MCCI Driver
					HKEY hkSubSubEnum = NULL;

					if (RegOpenKeyEx(hkSubEnum, acSubSubEnum, 0, KEY_READ, &hkSubSubEnum) != ERROR_SUCCESS)
						throw CString("Could not read from HKLM\\Enum\\") + acSubEnum + "\\" + acSubSubEnum;

					SearchPnpKeyW9x(hkSubSubEnum, bUsbDevice, asi);

					RegCloseKey(hkSubSubEnum);
					hkSubSubEnum = NULL;
				}

				if (bLGSIDevice) {				// LGSI Driver
					BOOL bMatch = (_tcscmp(acSubSubEnum,_T("LGDIAG"))==0);

					if (bMatch) {
						HKEY hkSubSubEnum = NULL;

						if (RegOpenKeyEx(hkSubEnum, acSubSubEnum, 0, KEY_READ, &hkSubSubEnum) != ERROR_SUCCESS)
							throw CString("Could not read from HKLM\\Enum\\") + acSubEnum + "\\" + acSubSubEnum;

						SearchPnpKeyW9x(hkSubSubEnum, bUsbDevice, asi);

						RegCloseKey(hkSubSubEnum);
						hkSubSubEnum = NULL;
					}
					else
					{
						// +hoya235 03-06-10
						TCHAR *pFind = NULL;
						pFind = _tcsstr(acSubSubEnum, _T("VID_0403&PID_60"));
						if (pFind != NULL) bMatch = TRUE;

						if(bMatch)
						{
							HKEY hkSubSubEnum = NULL;
	
							if (RegOpenKeyEx(hkSubEnum, acSubSubEnum, 0, KEY_READ, &hkSubSubEnum) != ERROR_SUCCESS)
								throw CString("Could not read from HKLM\\Enum\\") + acSubEnum + "\\" + acSubSubEnum;

							SearchPnpKeyW9x_ConVerterDriver(hkSubSubEnum, bUsbDevice, asi);

							RegCloseKey(hkSubSubEnum);
							hkSubSubEnum = NULL;
						}
						// -hoya235 03-06-10
						
					}
					
				}

				dwSize = sizeof(acSubSubEnum);  // restore the buffer size
			}

			RegCloseKey(hkSubEnum);
			hkSubEnum = NULL;
			dwSize = sizeof(acSubEnum); // restore the buffer size
		}
	}
	catch (CString strError) {
		if (hkEnum != NULL)
			RegCloseKey(hkEnum);
		if (hkSubEnum != NULL)
			RegCloseKey(hkSubEnum);
		if (hkSubSubEnum != NULL)
			RegCloseKey(hkSubSubEnum);
		throw strError;
	}

	RegCloseKey(hkEnum);
}

void SearchPnpKeyW9x(HKEY hkPnp, BOOL bUsbDevice,
					 CArray<SSerInfo,SSerInfo&> &asi)
{
	// Enumerate the subkeys of the given PNP key, looking for values with
	// the name "PORTNAME"
	// First, open HKLM\Enum
	HKEY hkSubPnp = NULL;

	try {
		// Enumerate the subkeys of HKLM\Enum\*\PNP050[01]
		TCHAR acSubPnp[128];
		DWORD dwSubPnpIndex = 0;
		DWORD dwSize		= sizeof(acSubPnp);
		while (RegEnumKeyEx(hkPnp, dwSubPnpIndex++, acSubPnp, &dwSize, NULL, NULL, NULL, NULL) == ERROR_SUCCESS)
		{
			HKEY hkSubPnp = NULL;

			if (RegOpenKeyEx(hkPnp, acSubPnp, 0, KEY_READ, &hkSubPnp) != ERROR_SUCCESS)
				throw CString("Could not read from HKLM\\Enum\\...\\") + acSubPnp;

			// Look for the PORTNAME value
			char acValue[128];
			dwSize = sizeof(acValue);

			if (RegQueryValueEx(hkSubPnp, _T("PORTNAME"), NULL, NULL, (BYTE*)acValue, &dwSize) == ERROR_SUCCESS)
			{
				CString strPortName(acValue);

				// Got the portname value. Look for a friendly name.
				CString strFriendlyName;
				dwSize = sizeof(acValue);

				if (RegQueryValueEx(hkSubPnp, _T("FRIENDLYNAME"), NULL, NULL, (BYTE*)acValue, &dwSize) == ERROR_SUCCESS)
					strFriendlyName = acValue;
// +s kys, 2003.03.04
				if (strFriendlyName.IsEmpty()) {
					if (RegQueryValueEx(hkSubPnp, _T("DeviceDesc"), NULL, NULL, (BYTE*)acValue, &dwSize) == ERROR_SUCCESS)
					strFriendlyName = acValue;
				}
// +e, kys, 2003.03.04

				// Prepare an entry for the output array.
				SSerInfo si;
				si.strDevPath		= CString("\\\\.\\") + strPortName;
				si.strPortName		= strPortName;
				si.strFriendlyName	= strFriendlyName;
				si.bUsbDevice		= bUsbDevice;

				// Overwrite duplicates.
				BOOL bDup = FALSE;
				for (int ii=0; ii<asi.GetSize() && !bDup; ii++)
				{
					if (asi[ii].strPortName == strPortName) {
						bDup = TRUE;
						asi[ii] = si;
					}
				}
				if (!bDup) {
					// Add an entry to the array
					asi.Add(si);
				}
			}

			RegCloseKey(hkSubPnp);
			hkSubPnp = NULL;
			dwSize = sizeof(acSubPnp);  // restore the buffer size
		}
	}
	catch (CString strError) {
		if (hkSubPnp != NULL)
			RegCloseKey(hkSubPnp);
		throw strError;
	}
}

void SearchPnpKeyW9x_ConVerterDriver(HKEY hkPnp, BOOL bUsbDevice, CArray<SSerInfo,SSerInfo&> &asi)
{
	// Enumerate the subkeys of the given PNP key, looking for values with
	// the name "PORTNAME"
	// First, open HKLM\Enum
	HKEY hkSubPnp = NULL;

	try {
		// Enumerate the subkeys of HKLM\Enum\*\PNP050[01]
		TCHAR acSubPnp[128];
		DWORD dwSubPnpIndex = 0;
		DWORD dwSize		= sizeof(acSubPnp);
		while (RegEnumKeyEx(hkPnp, dwSubPnpIndex++, acSubPnp, &dwSize, NULL, NULL, NULL, NULL) == ERROR_SUCCESS)
		{
			HKEY hkSubPnp = NULL;

			if (RegOpenKeyEx(hkPnp, acSubPnp, 0, KEY_READ, &hkSubPnp) != ERROR_SUCCESS)
				throw CString("Could not read from HKLM\\Enum\\...\\") + acSubPnp;

			// Look for the PORTNAME value
			char acValue[128];
			dwSize = sizeof(acValue);

			if (RegQueryValueEx(hkSubPnp, _T("DeviceDesc"), NULL, NULL, (BYTE*)acValue, &dwSize) == ERROR_SUCCESS)
			{
				CString s = acValue;
				// Prepare an entry for the output array.
				SSerInfo si;
				si.strDevPath		= CString("\\\\.\\");
				si.strPortName		= _T("USB_SERIAL");		 // +hoya235 03-06-11
				si.strFriendlyName	= s + _T("(COM)");
				si.bUsbDevice		= bUsbDevice;

				asi.Add(si);
				}
//			}
			RegCloseKey(hkSubPnp);
			hkSubPnp = NULL;
			dwSize = sizeof(acSubPnp);  // restore the buffer size
		}
	}
	catch (CString strError) {
		if (hkSubPnp != NULL)
			RegCloseKey(hkSubPnp);
		throw strError;
	}
}

/*
void SearchPnpKeyW9x_ConVerterDriver(HKEY hkPnp, BOOL bUsbDevice, CArray<SSerInfo,SSerInfo&> &asi)
{
	// Enumerate the subkeys of the given PNP key, looking for values with
	// the name "PORTNAME"
	// First, open HKLM\Enum
	HKEY hkSubPnp = NULL;

	try {
		// Enumerate the subkeys of HKLM\Enum\*\PNP050[01]
		char acSubPnp[128];
		DWORD dwSubPnpIndex = 0;
		DWORD dwSize		= sizeof(acSubPnp);
		while (RegEnumKeyEx(hkPnp, dwSubPnpIndex++, acSubPnp, &dwSize, NULL, NULL, NULL, NULL) == ERROR_SUCCESS)
		{
			HKEY hkSubPnp = NULL;

			if (RegOpenKeyEx(hkPnp, acSubPnp, 0, KEY_READ, &hkSubPnp) != ERROR_SUCCESS)
				throw CString("Could not read from HKLM\\Enum\\...\\") + acSubPnp;

			// Look for the PORTNAME value
			char acValue[128];
			dwSize = sizeof(acValue);

			if (RegQueryValueEx(hkSubPnp, "Serial", NULL, NULL, (BYTE*)acValue, &dwSize) == ERROR_SUCCESS)
			{
				CString strPortName;
				strPortName.Format("COM%d", acValue[0]);

				// Got the portname value. Look for a friendly name.
				CString strFriendlyName;
				dwSize = sizeof(acValue);

				if (RegQueryValueEx(hkSubPnp, "FRIENDLYNAME", NULL, NULL, (BYTE*)acValue, &dwSize) == ERROR_SUCCESS)
					strFriendlyName = acValue;
// +s kys, 2003.03.04
				if (strFriendlyName.IsEmpty()) {
					if (RegQueryValueEx(hkSubPnp, "DeviceDesc", NULL, NULL, (BYTE*)acValue, &dwSize) == ERROR_SUCCESS)
					strFriendlyName = acValue;
				}
// +e, kys, 2003.03.04

				// Prepare an entry for the output array.
				SSerInfo si;
				si.strDevPath		= CString("\\\\.\\") + strPortName;
				si.strPortName		= strPortName;
				si.strFriendlyName	= strFriendlyName + "(COM)";
				si.bUsbDevice		= bUsbDevice;

				// Overwrite duplicates.
				BOOL bDup = FALSE;
				for (int ii=0; ii<asi.GetSize() && !bDup; ii++)
				{
					if (asi[ii].strPortName == strPortName) {
						bDup = TRUE;
						asi[ii] = si;
					}
				}
				if (!bDup) {
					// Add an entry to the array
					asi.Add(si);
				}
//			}
			RegCloseKey(hkSubPnp);
			hkSubPnp = NULL;
			dwSize = sizeof(acSubPnp);  // restore the buffer size
		}
	}
	catch (CString strError) {
		if (hkSubPnp != NULL)
			RegCloseKey(hkSubPnp);
		throw strError;
	}
}
*/



#define VSERIAL_PORT_KEY _T("System\\CurrentControlSet\\Enum\\USB\\VID_1004&PID_fe01&Mi_01")
#define HWMAP_SERIAL_KEY _T("HARDWARE\\DEVICEMAP\\SERIALCOMM")

#define MAX_VALUE_NAME	256
#define MAX_KEY_LENGTH	256


BOOL VerifyVirtualSerialPort(TCHAR *pPortName)
{
	DWORD retCode;
	HKEY hKey;
	TCHAR achValue[MAX_VALUE_NAME] = _T("");
	DWORD cchValue = MAX_VALUE_NAME;

	TCHAR abData[MAX_VALUE_NAME] = _T("");
	DWORD dwData = MAX_VALUE_NAME;
	DWORD dwType = 0;

	int idx = 0;

	if ((retCode = RegOpenKeyEx(HKEY_LOCAL_MACHINE, HWMAP_SERIAL_KEY, 0, KEY_READ, &hKey)) != ERROR_SUCCESS)
	{
		return FALSE;
	}
	while ((ERROR_SUCCESS == retCode) || (ERROR_MORE_DATA == retCode))
	{
		memset(achValue, 0, MAX_VALUE_NAME);
		memset(abData, 0, MAX_VALUE_NAME);
		cchValue = dwData = MAX_VALUE_NAME;

		retCode = RegEnumValue(hKey,idx, achValue, &cchValue, NULL, &dwType, (LPBYTE)abData, &dwData);
		if ((ERROR_SUCCESS == retCode) || (ERROR_MORE_DATA == retCode))
		{
			if (! _tcsnicmp(achValue, _T("\\Device\\SKTVsp"), 14))
			{
				RegCloseKey(hKey);
				if (!_tcscmp(pPortName, abData))
					return TRUE;
				else
					return FALSE;
			}
			else
			{
				idx++;
			}
		}
	}
	RegCloseKey(hKey);
	return FALSE;
}

//	SSerInfo	: DevPath(\\\\.\\COMX), PortName(COMX), FriendlyName("SK USB...), PortDesc
BOOL GetVirtualSerialPort(SSerInfo &si)
{
	DWORD retCode;
	HKEY hKey = NULL;
	HKEY hSubKey = NULL;
	int idx = 0;
	TCHAR achKey[MAX_KEY_LENGTH] = _T(""); // buffer for subkey name
	TCHAR achClass[MAX_PATH] = _T(""); // buffer for class name

	TCHAR achValue1[MAX_VALUE_NAME] = _T("");
	TCHAR achValue2[MAX_VALUE_NAME] = _T("");
	TCHAR achValue3[MAX_VALUE_NAME] = _T("");
	DWORD cchValue1 = MAX_VALUE_NAME;
	DWORD cchValue2 = MAX_VALUE_NAME;
	DWORD cchValue3 = MAX_VALUE_NAME;

	DWORD cbName = MAX_VALUE_NAME; // size of name string
	FILETIME ftLastWriteTime; // last write time

	//	Open "HKEY_LOCAL_MACHINE\System\CurrentControlSet\Enum\\USB\VID_1004&PID_fe01&Mi_01"
	if( (retCode = RegOpenKeyEx(HKEY_LOCAL_MACHINE, VSERIAL_PORT_KEY, 0, KEY_READ, &hKey )) != ERROR_SUCCESS )
	{
	//	CString strMessage;
	//	strMessage.Format("%d", retCode);
		return FALSE;
	}

	while (ERROR_SUCCESS == retCode)
	{

		retCode = RegEnumKeyEx(hKey, idx, achKey, &cbName, NULL, NULL, NULL, &ftLastWriteTime);

		if (ERROR_SUCCESS == retCode)
		{
			_tcscpy_s(achClass, MAX_PATH, VSERIAL_PORT_KEY);
			_tcscat_s(achClass, _T("\\"));
			_tcscat_s(achClass, achKey);

			//	Read DeviceDesc, FriendlyName 

			if ((retCode = RegOpenKeyEx(HKEY_LOCAL_MACHINE, achClass, 0, KEY_READ, &hSubKey)) == ERROR_SUCCESS)
			{

				RegQueryValueEx(hSubKey, _T("DeviceDesc"), NULL, NULL, (BYTE*)achValue1, &cchValue1);
				RegQueryValueEx(hSubKey, _T("FriendlyName"), NULL, NULL, (BYTE*)achValue2, &cchValue2);
				RegCloseKey(hSubKey);
			}

			//	Read PortName. Set DevicePath, and Verify Port Number.
			_tcscat_s(achClass, _T("\\Device Parameters"));

			if ((retCode = RegOpenKeyEx(HKEY_LOCAL_MACHINE, achClass, 0, KEY_READ, &hSubKey)) == ERROR_SUCCESS)
			{
				retCode = RegQueryValueEx(hSubKey, _T("PortName"), NULL, NULL, (BYTE*)achValue3, &cchValue3);

				if (! _tcsnicmp(achValue3, _T("COM"), 3))		//	verify
				{

					if(TRUE == VerifyVirtualSerialPort(achValue3))
					{
						si.bUsbDevice = true;
						si.strPortDesc.Format(_T("%s"), achValue1);
						si.strFriendlyName.Format(_T("%s"), achValue2);
						si.strPortName.Format(_T("%s"), achValue3);
						si.strDevPath.Format(_T("\\\\.\\%s"), achValue3);
						RegCloseKey(hSubKey);
						RegCloseKey(hKey);
						return TRUE;
					}
					else
					{
						idx++;
						RegCloseKey(hSubKey);
						continue;
					}
				}
			}
		}
	}
	RegCloseKey(hKey);
	return FALSE;
}
