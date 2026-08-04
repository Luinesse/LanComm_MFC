
// ServerAppDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "ServerApp.h"
#include "ServerAppDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CServerAppDlg 대화 상자



CServerAppDlg::CServerAppDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_SERVERAPP_DIALOG, pParent)
	, m_iSelectValue(0)
	, m_strIP(_T(""))
	, m_iPort(0)
	, m_strSendMsg(_T(""))
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CServerAppDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_RADIO_SERVER, m_iSelectValue);
	DDX_Control(pDX, IDC_EDIT_MSGVIEW, m_ctrlMsgBox);
	//  DDX_Text(pDX, IDC_EDIT_IP, m_strIP);
	//  DDX_Text(pDX, IDC_EDIT_PORT, m_strPort);
	DDX_Text(pDX, IDC_EDIT_PORT, m_iPort);
	DDX_Text(pDX, IDC_EDIT_IP, m_strIP);
	DDX_Text(pDX, IDC_EDIT_MSG, m_strSendMsg);
}

BEGIN_MESSAGE_MAP(CServerAppDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_CONTROL_RANGE(BN_CLICKED, IDC_RADIO_SERVER, IDC_RADIO_CLIENT, &CServerAppDlg::OnBnClickedRadio)
	ON_BN_CLICKED(IDC_BUTTON_START, &CServerAppDlg::OnBnClickedButtonStart)
	ON_MESSAGE(WM_UPDATE_RECV_MSG, &CServerAppDlg::OnUpdateMsgBox)
	ON_BN_CLICKED(IDC_BUTTON_SEND, &CServerAppDlg::OnBnClickedButtonSend)
END_MESSAGE_MAP()


// CServerAppDlg 메시지 처리기

BOOL CServerAppDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.

	// Initialize Radio Button
	m_bIsServer = TRUE;
	static_cast<CButton*>(GetDlgItem(IDC_RADIO_SERVER))->SetCheck(m_bIsServer);

	CString strMsg;
	strMsg.Format(_T("Selected Server\r\n"));
	AddMsg(strMsg);

	// Initialize Start Check
	m_bIsStart = FALSE;

	// Message Box Disable
	if (m_bIsStart == FALSE) {
		GetDlgItem(IDC_EDIT_MSG)->EnableWindow(FALSE);
	}

	// Initialize Socket
	WSADATA wsaData;
	WSAStartup(MAKEWORD(2, 2), &wsaData);

	m_hListenSocket = INVALID_SOCKET;
	m_hDataSocket = INVALID_SOCKET;

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CServerAppDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CServerAppDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CServerAppDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CServerAppDlg::OnBnClickedRadio(UINT id)
{
	CString strMsg;
	if (id == IDC_RADIO_SERVER) {
		m_bIsServer = TRUE;
		strMsg.Format(_T("Selected Server\r\n"));
		AddMsg(strMsg);
	}
	else {
		m_bIsServer = FALSE;
		strMsg.Format(_T("Selected Client\r\n"));
		AddMsg(strMsg);
	}

	m_iSelectValue = id;
}

void CServerAppDlg::AddMsg(CString msg)
{ 
	INT iLen = m_ctrlMsgBox.GetWindowTextLength();
	m_ctrlMsgBox.SetSel(iLen, iLen);
	m_ctrlMsgBox.ReplaceSel(msg);
}

void CServerAppDlg::ReceiveMsg()
{
	CHAR cBuffer[1024] = {};
	CString* pMsg;

	while (TRUE) {
		INT iLen = recv(m_hDataSocket, cBuffer, sizeof(cBuffer) - 1, 0);
		if (iLen > 0) {
			cBuffer[iLen] = '\r';
			cBuffer[iLen + 1] = '\n';
			cBuffer[iLen + 2] = '\0';

			CString* pMsg = new CString(cBuffer);
			::PostMessage(GetSafeHwnd(), WM_UPDATE_RECV_MSG, (WPARAM)pMsg, 0);
		}
		else {
			CString* pMsg = new CString(_T("Disconneted\r\n"));
			::PostMessage(GetSafeHwnd(), WM_UPDATE_RECV_MSG, (WPARAM)pMsg, 0);
			break;
		}
	}
}

UINT CServerAppDlg::CreateServer(LPVOID pParam)
{
	CServerAppDlg* dlgServer = static_cast<CServerAppDlg*>(pParam);

	if (dlgServer == nullptr) {
		return 0;
	}

	dlgServer->m_hListenSocket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);

	SOCKADDR_IN tAddr = {};
	tAddr.sin_family = AF_INET;
	tAddr.sin_port = htons(dlgServer->m_iPort);
	tAddr.sin_addr.s_addr = htonl(INADDR_ANY);

	bind(dlgServer->m_hListenSocket, (SOCKADDR*)&tAddr, sizeof(tAddr));
	listen(dlgServer->m_hListenSocket, SOMAXCONN);

	while (TRUE) {
		CString* pMsg = new CString(_T("Waiting for Clients\r\n"));
		::PostMessage(dlgServer->GetSafeHwnd(), WM_UPDATE_RECV_MSG, (WPARAM)pMsg, 0);

		SOCKADDR_IN tClntAddr = {};
		INT iClntsize = sizeof(tClntAddr);

		dlgServer->m_hDataSocket = accept(dlgServer->m_hListenSocket, (SOCKADDR*)&tClntAddr, &iClntsize);

		pMsg = new CString(_T("Successfully connected client\r\n"));
		::PostMessage(dlgServer->GetSafeHwnd(), WM_UPDATE_RECV_MSG, (WPARAM)pMsg, 0);

		dlgServer->ReceiveMsg();

		if (dlgServer->m_hDataSocket != INVALID_SOCKET) {
			closesocket(dlgServer->m_hDataSocket);
			dlgServer->m_hDataSocket = INVALID_SOCKET;
		}
	}

	return 0;
}

UINT CServerAppDlg::CreateClient(LPVOID pParam)
{
	CServerAppDlg* dlgClient = static_cast<CServerAppDlg*>(pParam);

	if (dlgClient == nullptr) {
		return 0;
	}

	while (TRUE) {
		dlgClient->m_hDataSocket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);

		SOCKADDR_IN tAddr = {};
		tAddr.sin_family = AF_INET;
		tAddr.sin_port = htons(dlgClient->m_iPort);

		CStringA strIPA(dlgClient->m_strIP);

		inet_pton(AF_INET, strIPA.GetString(), &tAddr.sin_addr);

		CString* pMsg = new CString(_T("Waiting\r\n"));
		::PostMessage(dlgClient->GetSafeHwnd(), WM_UPDATE_RECV_MSG, (WPARAM)pMsg, 0);

		if (connect(dlgClient->m_hDataSocket, (SOCKADDR*)&tAddr, sizeof(tAddr)) != SOCKET_ERROR) {
			CString* pMsg = new CString(_T("Successfully connected to server\r\n"));
			::PostMessage(dlgClient->GetSafeHwnd(), WM_UPDATE_RECV_MSG, (WPARAM)pMsg, 0);
			
			dlgClient->ReceiveMsg();
			if (dlgClient->m_hDataSocket != INVALID_SOCKET) {
				closesocket(dlgClient->m_hDataSocket);
				dlgClient->m_hDataSocket = INVALID_SOCKET;
			}
		}
		else {
			closesocket(dlgClient->m_hDataSocket);
			Sleep(1000);
		}
	}

	return 0;
}

void CServerAppDlg::OnBnClickedButtonStart()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	UpdateData(TRUE);

	if (m_bIsServer == TRUE) {
		AfxBeginThread(CreateServer, this);
	}
	else {
		AfxBeginThread(CreateClient, this);
	}

	GetDlgItem(IDC_BUTTON_START)->EnableWindow(FALSE);
	GetDlgItem(IDC_EDIT_MSG)->EnableWindow(TRUE);
}

LRESULT CServerAppDlg::OnUpdateMsgBox(WPARAM wParam, LPARAM lParam)
{
	CString* pStrMsg = (CString*)wParam;
	AddMsg(*pStrMsg);

	delete pStrMsg;

	return 0;
}

void CServerAppDlg::OnBnClickedButtonSend()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	UpdateData(TRUE);

	if (m_hDataSocket == INVALID_SOCKET)	return;
	if (m_strSendMsg.IsEmpty() == TRUE)	return;

	CString strMsg;
	strMsg.Format(_T("%s\r\n"), m_strSendMsg);
	CStringA strSendA(strMsg);

	send(m_hDataSocket, strSendA.GetString(), strSendA.GetLength(), 0);

	CString strLog;
	strLog.Format(_T("ME : %s\r\n"), m_strSendMsg);
	AddMsg(strLog);

	m_strSendMsg = _T("");
	UpdateData(FALSE);
}
