
// ServerAppDlg.h: 헤더 파일
//

#pragma once

#include <ws2tcpip.h>

#define WM_UPDATE_RECV_MSG (WM_USER + 1)

// CServerAppDlg 대화 상자
class CServerAppDlg : public CDialogEx
{
// 생성입니다.
public:
	CServerAppDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SERVERAPP_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnBnClickedRadio(UINT id);
	DECLARE_MESSAGE_MAP()

public:

	// Variable

	BOOL m_bIsServer;
	BOOL m_bIsStart;

	INT m_iSelectValue;
	INT m_iPort;

	CEdit m_ctrlMsgBox;

//	CString m_strIP;

	SOCKET m_hListenSocket;
	SOCKET m_hDataSocket;

	// Function

	void AddMsg(CString msg);
	void ReceiveMsg();

	static UINT CreateServer(LPVOID pParam);
	static UINT CreateClient(LPVOID pParam);

	afx_msg void OnBnClickedButtonStart();
	afx_msg LRESULT OnUpdateMsgBox(WPARAM wParam, LPARAM lParam);
	CString m_strIP;
	afx_msg void OnBnClickedButtonSend();
	CString m_strSendMsg;
};
