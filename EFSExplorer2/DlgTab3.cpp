// DlgTab3.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "DlgTab3.h"
#include "afxdialogex.h"

#include "Resource.h"

#include "ProtocolSetDlg.h"
// CDlgTab3 대화 상자입니다.
// TAB1 대화 상자입니다.

#define NUM_BUTTON_TAB	18

IMPLEMENT_DYNAMIC(CDlgTab3, CDialogEx)

CDlgTab3::CDlgTab3(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_DIALOG_TAB3, pParent)
{

}

CDlgTab3::~CDlgTab3()
{
}

void CDlgTab3::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlgTab3, CDialogEx)
	ON_BN_CLICKED(IDC_CUSTOM211, &CDlgTab3::OnBnClickedCustom211)
	ON_BN_CLICKED(IDC_CUSTOM212, &CDlgTab3::OnBnClickedCustom212)
	ON_BN_CLICKED(IDC_CUSTOM221, &CDlgTab3::OnBnClickedCustom221)
	ON_BN_CLICKED(IDC_CUSTOM222, &CDlgTab3::OnBnClickedCustom222)
	ON_BN_CLICKED(IDC_CUSTOM231, &CDlgTab3::OnBnClickedCustom231)
	ON_BN_CLICKED(IDC_CUSTOM232, &CDlgTab3::OnBnClickedCustom232)
	ON_BN_CLICKED(IDC_CUSTOM241, &CDlgTab3::OnBnClickedCustom241)
	ON_BN_CLICKED(IDC_CUSTOM242, &CDlgTab3::OnBnClickedCustom242)
	ON_BN_CLICKED(IDC_CUSTOM251, &CDlgTab3::OnBnClickedCustom251)
	ON_BN_CLICKED(IDC_CUSTOM252, &CDlgTab3::OnBnClickedCustom252)
	ON_BN_CLICKED(IDC_CUSTOM261, &CDlgTab3::OnBnClickedCustom261)
	ON_BN_CLICKED(IDC_CUSTOM262, &CDlgTab3::OnBnClickedCustom262)
	ON_BN_CLICKED(IDC_CUSTOM271, &CDlgTab3::OnBnClickedCustom271)
	ON_BN_CLICKED(IDC_CUSTOM272, &CDlgTab3::OnBnClickedCustom272)
	ON_BN_CLICKED(IDC_CUSTOM281, &CDlgTab3::OnBnClickedCustom281)
	ON_BN_CLICKED(IDC_CUSTOM282, &CDlgTab3::OnBnClickedCustom282)
	ON_BN_CLICKED(IDC_CUSTOM291, &CDlgTab3::OnBnClickedCustom291)
	ON_BN_CLICKED(IDC_CUSTOM292, &CDlgTab3::OnBnClickedCustom292)
	ON_BN_CLICKED(IDC_CUSTOM201, &CDlgTab3::OnBnClickedCustom201)
	ON_BN_CLICKED(IDC_CUSTOM202, &CDlgTab3::OnBnClickedCustom202)
END_MESSAGE_MAP()


// CDlgTab3 메시지 처리기입니다.



void CDlgTab3::OnBnClickedCustom201()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM201_BUTTON);
}


void CDlgTab3::OnBnClickedCustom202()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM202_BUTTON);
}


void CDlgTab3::OnBnClickedCustom211()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM211_BUTTON);
}

void CDlgTab3::OnBnClickedCustom212()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM212_BUTTON);
}


void CDlgTab3::OnBnClickedCustom221()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM221_BUTTON);
}


void CDlgTab3::OnBnClickedCustom222()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM222_BUTTON);
}


void CDlgTab3::OnBnClickedCustom231()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM231_BUTTON);
}


void CDlgTab3::OnBnClickedCustom232()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM232_BUTTON);
}


void CDlgTab3::OnBnClickedCustom241()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM241_BUTTON);
}


void CDlgTab3::OnBnClickedCustom242()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM242_BUTTON);
}


void CDlgTab3::OnBnClickedCustom251()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM251_BUTTON);
}


void CDlgTab3::OnBnClickedCustom252()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM252_BUTTON);
}


void CDlgTab3::OnBnClickedCustom261()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM261_BUTTON);
}


void CDlgTab3::OnBnClickedCustom262()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM262_BUTTON);
}


void CDlgTab3::OnBnClickedCustom271()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM271_BUTTON);
}


void CDlgTab3::OnBnClickedCustom272()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM272_BUTTON);
}


void CDlgTab3::OnBnClickedCustom281()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM281_BUTTON);
}


void CDlgTab3::OnBnClickedCustom282()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM282_BUTTON);
}


void CDlgTab3::OnBnClickedCustom291()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM291_BUTTON);
}


void CDlgTab3::OnBnClickedCustom292()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM292_BUTTON);
}


