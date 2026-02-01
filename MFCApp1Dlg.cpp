#include "pch.h"
#include "framework.h"
#include "MFCApp1.h"
#include "MFCApp1Dlg.h"
#include "afxdialogex.h"
#include <vector>
#include <cstdint>
#include <cstring>
#include <sstream>
#include <iomanip>
#ifdef _DEBUG
#define new DEBUG_NEW
#endif
#include <string>
#include <queue>

CString m_inputFile;
CString m_outputFile;
int m_selectedBufferSize = 128 * 1024;

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);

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

CMFCApp1Dlg::CMFCApp1Dlg(CWnd* pParent)
	: CDialogEx(IDD_MFCAPP1_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CMFCApp1Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO1, m_comboThreads);
}

BEGIN_MESSAGE_MAP(CMFCApp1Dlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON1, &CMFCApp1Dlg::OnBnClickedButton1)
	ON_BN_CLICKED(IDC_BUTTON2, &CMFCApp1Dlg::OnBnClickedButton2)
	ON_CBN_SELCHANGE(IDC_COMBO3, &CMFCApp1Dlg::OnCbnSelchangeCombo3)
	ON_BN_CLICKED(IDC_BUTTON3, &CMFCApp1Dlg::OnBnClickedButton3)
END_MESSAGE_MAP()

void CMFCApp1Dlg::UpdateControlsState()
{
	BOOL enable = (!m_inputFile.IsEmpty() && !m_outputFile.IsEmpty());

	GetDlgItem(IDC_COMBO3)->EnableWindow(enable);
	GetDlgItem(IDC_BUTTON1)->EnableWindow(enable);
	GetDlgItem(IDC_COMBO1)->EnableWindow(enable);
}

BOOL CMFCApp1Dlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	SetIcon(m_hIcon, TRUE);
	SetIcon(m_hIcon, FALSE);

	HDC hdc = ::GetDC(m_hWnd);
	int dpiY = GetDeviceCaps(hdc, LOGPIXELSY);
	::ReleaseDC(m_hWnd, hdc);

	int height = -MulDiv(10, dpiY, 72);

	m_Font.CreateFont(
		height,
		0, 0, 0,
		FW_NORMAL,
		FALSE, FALSE, 0,
		DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY,
		DEFAULT_PITCH | FF_SWISS,
		L"Segoe UI"
	);

	for (CWnd* wnd = GetWindow(GW_CHILD); wnd != nullptr; wnd = wnd->GetNextWindow())
	{
		wnd->SetFont(&m_Font);
	}

	SYSTEM_INFO sysInfo;
	GetSystemInfo(&sysInfo);

	int cpuCount = sysInfo.dwNumberOfProcessors;

	CString text;
	text.Format(_T("%d"), cpuCount);

	SetDlgItemText(IDC_STATIC7, text);
	CComboBox* pComboThreads = (CComboBox*)GetDlgItem(IDC_COMBO1);
	if (pComboThreads)
	{
		for (int i = 1; i <= cpuCount; ++i)
		{
			CString item;
			item.Format(_T("%d"), i);
			pComboThreads->AddString(item);
		}

		pComboThreads->SetCurSel(cpuCount - 1);
	}
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO3);
	if (pCombo)
	{
		int bufferSize = 4 * 1024;
		const int maxSize = 4 * 1024 * 1024;

		while (bufferSize <= maxSize)
		{
			CString text;

			if (bufferSize < 1024 * 1024)
				text.Format(_T("%d KB"), bufferSize / 1024);
			else
				text.Format(_T("%d MB"), bufferSize / (1024 * 1024));

			pCombo->AddString(text);

			bufferSize *= 2;
		}

		pCombo->SetCurSel(pCombo->GetCount() - 6);
	}
	GetDlgItem(IDC_BUTTON2)->EnableWindow(FALSE);
	GetDlgItem(IDC_BUTTON1)->EnableWindow(FALSE);
	GetDlgItem(IDC_COMBO3)->EnableWindow(FALSE);
	GetDlgItem(IDC_COMBO1)->EnableWindow(FALSE);

	return TRUE;
}

void CMFCApp1Dlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CMFCApp1Dlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this);

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

HCURSOR CMFCApp1Dlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CMFCApp1Dlg::OnBnClickedButton2()
{
	m_outputFile.Empty();
	UpdateControlsState();

	OPENFILENAME ofn = { 0 };
	TCHAR szFile[MAX_PATH] = { 0 };

	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = m_hWnd;
	ofn.lpstrFilter = _T("All Files (*.*)\0*.*\0");
	ofn.lpstrFile = szFile;
	ofn.nMaxFile = MAX_PATH;
	ofn.Flags = OFN_OVERWRITEPROMPT;

	if (GetSaveFileName(&ofn))
	{
		CString selected = szFile;

		if (selected.CompareNoCase(m_inputFile) != 0)
		{
			m_outputFile = selected;
			UpdateControlsState();
		}
	}
}

void CMFCApp1Dlg::OnBnClickedButton3()
{
	m_outputFile.Empty();
	m_inputFile.Empty();

	GetDlgItem(IDC_BUTTON2)->EnableWindow(FALSE);

	UpdateControlsState();

	OPENFILENAME ofn = { 0 };
	TCHAR szFile[MAX_PATH] = { 0 };

	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = m_hWnd;
	ofn.lpstrFilter = _T("All Files (*.*)\0*.*\0");
	ofn.lpstrFile = szFile;
	ofn.nMaxFile = MAX_PATH;
	ofn.Flags = OFN_FILEMUSTEXIST | OFN_HIDEREADONLY;

	if (GetOpenFileName(&ofn))
	{
		CString selected = szFile;
		m_inputFile = selected;

		GetDlgItem(IDC_BUTTON2)->EnableWindow(TRUE);

		UpdateControlsState();
	}
}

void CMFCApp1Dlg::OnCbnSelchangeCombo3()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO3);
	if (!pCombo) return;

	int sel = pCombo->GetCurSel();
	if (sel < 0) return;

	CString text;
	pCombo->GetLBText(sel, text);

	int value = _ttoi(text);

	if (text.Find(_T("MB")) != -1)
		m_selectedBufferSize = value * 1024 * 1024;
	else
		m_selectedBufferSize = value * 1024;
}

class SHA1 {
public:
	SHA1() {
		reset();
	}

	void update(const uint8_t* data, size_t length) {
		totalLength += length;

		while (length > 0) {
			size_t space = 64 - bufferSize;
			size_t toCopy = (length < space) ? length : space;

			memcpy(buffer + bufferSize, data, toCopy);
			bufferSize += toCopy;
			data += toCopy;
			length -= toCopy;

			if (bufferSize == 64) {
				processBlock(buffer);
				bufferSize = 0;
			}
		}
	}

	void update(const std::string& data) {
		update(reinterpret_cast<const uint8_t*>(data.c_str()), data.size());
	}

	std::string final() {
		uint64_t bitLength = totalLength * 8;

		buffer[bufferSize++] = 0x80;

		if (bufferSize > 56) {
			while (bufferSize < 64)
				buffer[bufferSize++] = 0;
			processBlock(buffer);
			bufferSize = 0;
		}

		while (bufferSize < 56)
			buffer[bufferSize++] = 0;

		for (int i = 7; i >= 0; --i)
			buffer[bufferSize++] = (bitLength >> (i * 8)) & 0xFF;

		processBlock(buffer);

		std::ostringstream result;
		for (int i = 0; i < 5; ++i) {
			result << std::hex << std::setw(8) << std::setfill('0') << state[i];
		}

		reset();
		return result.str();
	}

private:
	uint32_t state[5];
	uint8_t buffer[64];
	size_t bufferSize;
	uint64_t totalLength;

	void reset() {
		state[0] = 0x67452301;
		state[1] = 0xEFCDAB89;
		state[2] = 0x98BADCFE;
		state[3] = 0x10325476;
		state[4] = 0xC3D2E1F0;
		bufferSize = 0;
		totalLength = 0;
	}

	static uint32_t leftRotate(uint32_t value, uint32_t bits) {
		return (value << bits) | (value >> (32 - bits));
	}

	void processBlock(const uint8_t block[64]) {
		uint32_t w[80];

		for (int i = 0; i < 16; ++i) {
			w[i] = (block[i * 4] << 24) |
				(block[i * 4 + 1] << 16) |
				(block[i * 4 + 2] << 8) |
				(block[i * 4 + 3]);
		}

		for (int i = 16; i < 80; ++i) {
			w[i] = leftRotate(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
		}

		uint32_t a = state[0];
		uint32_t b = state[1];
		uint32_t c = state[2];
		uint32_t d = state[3];
		uint32_t e = state[4];

		for (int i = 0; i < 80; ++i) {
			uint32_t f, k;

			if (i < 20) {
				f = (b & c) | (~b & d);
				k = 0x5A827999;
			}
			else if (i < 40) {
				f = b ^ c ^ d;
				k = 0x6ED9EBA1;
			}
			else if (i < 60) {
				f = (b & c) | (b & d) | (c & d);
				k = 0x8F1BBCDC;
			}
			else {
				f = b ^ c ^ d;
				k = 0xCA62C1D6;
			}

			uint32_t temp = leftRotate(a, 5) + f + e + k + w[i];
			e = d;
			d = c;
			c = leftRotate(b, 30);
			b = a;
			a = temp;
		}

		state[0] += a;
		state[1] += b;
		state[2] += c;
		state[3] += d;
		state[4] += e;
	}
};

class FileChunk {
public:
	BYTE* data;
	DWORD size;
	DWORD chunkIndex;

	FileChunk() : data(nullptr), size(0), chunkIndex(0) {}
	FileChunk(BYTE* d, DWORD s, DWORD idx) : data(d), size(s), chunkIndex(idx) {}

	~FileChunk() {
		if (data) {
			delete[] data;
			data = nullptr;
		}
	}
};

class ChunkResult {
public:
	std::string hash;
	DWORD chunkIndex;

	ChunkResult() : chunkIndex(0) {}
	ChunkResult(const std::string& h, DWORD idx) : hash(h), chunkIndex(idx) {}
};

class TaskQueue {
private:
	std::vector<FileChunk*> chunks;
	CRITICAL_SECTION csQueue;
	size_t currentIndex;

public:
	TaskQueue() : currentIndex(0) {
		InitializeCriticalSection(&csQueue);
	}

	~TaskQueue() {
		clear();
		DeleteCriticalSection(&csQueue);
	}

	void addChunk(FileChunk* chunk) {
		EnterCriticalSection(&csQueue);
		chunks.push_back(chunk);
		LeaveCriticalSection(&csQueue);
	}

	FileChunk* getNextChunk() {
		FileChunk* result = nullptr;
		EnterCriticalSection(&csQueue);
		if (currentIndex < chunks.size()) {
			result = chunks[currentIndex++];
		}
		LeaveCriticalSection(&csQueue);
		return result;
	}

	size_t getTotalChunks() const {
		return chunks.size();
	}

	void clear() {
		EnterCriticalSection(&csQueue);
		chunks.clear();
		currentIndex = 0;
		LeaveCriticalSection(&csQueue);
	}
};

class ResultStorage {
private:
	std::vector<ChunkResult> results;
	CRITICAL_SECTION csResults;

public:
	ResultStorage() {
		InitializeCriticalSection(&csResults);
	}

	~ResultStorage() {
		DeleteCriticalSection(&csResults);
	}

	void addResult(const ChunkResult& result) {
		EnterCriticalSection(&csResults);
		results.push_back(result);
		LeaveCriticalSection(&csResults);
	}

	std::vector<ChunkResult> getSortedResults() {
		EnterCriticalSection(&csResults);
		std::vector<ChunkResult> copy = results;
		LeaveCriticalSection(&csResults);

		std::sort(copy.begin(), copy.end(),
			[](const ChunkResult& a, const ChunkResult& b) {
				return a.chunkIndex < b.chunkIndex;
			});

		return copy;
	}
};

struct ThreadParams {
	TaskQueue* taskQueue;
	ResultStorage* resultStorage;

	ThreadParams() : taskQueue(nullptr), resultStorage(nullptr) {}
};

DWORD WINAPI WorkerThreadProc(LPVOID lpParam) {
	ThreadParams* params = static_cast<ThreadParams*>(lpParam);

	if (!params || !params->taskQueue || !params->resultStorage) {
		return 1;
	}

	while (true) {
		FileChunk* chunk = params->taskQueue->getNextChunk();
		if (!chunk) break;

		SHA1 sha1;
		sha1.update(chunk->data, chunk->size);
		std::string hash = sha1.final();

		ChunkResult result(hash, chunk->chunkIndex);
		params->resultStorage->addResult(result);

		delete chunk;
	}

	return 0;
}

class FileProcessor {
private:
	CString inputFile;
	CString outputFile;
	int bufferSize;
	int threadCount;
	static constexpr DWORD CHUNK_SIZE = 4 * 1024 * 1024;

	TaskQueue taskQueue;
	ResultStorage resultStorage;

public:
	FileProcessor(const CString& input, const CString& output, int bufSize, int threads)
		: inputFile(input), outputFile(output), bufferSize(bufSize), threadCount(threads) {}

	bool readAndSplitFile() {
		HANDLE hInputFile = CreateFile(inputFile, GENERIC_READ, FILE_SHARE_READ, NULL,
			OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);

		BYTE* buffer = new BYTE[bufferSize];
		DWORD bytesRead = 0;
		DWORD chunkBytes = 0;
		DWORD chunkIndex = 0;
		BYTE* currentChunk = nullptr;

		while (ReadFile(hInputFile, buffer, bufferSize, &bytesRead, nullptr) && bytesRead > 0) {
			DWORD offset = 0;
			while (offset < bytesRead) {
				if (!currentChunk) {
					currentChunk = new BYTE[CHUNK_SIZE];
					chunkBytes = 0;
				}

				DWORD toProcess = min(bytesRead - offset, CHUNK_SIZE - chunkBytes);
				memcpy(currentChunk + chunkBytes, buffer + offset, toProcess);
				offset += toProcess;
				chunkBytes += toProcess;

				if (chunkBytes == CHUNK_SIZE) {
					FileChunk* chunk = new FileChunk(currentChunk, chunkBytes, chunkIndex++);
					taskQueue.addChunk(chunk);
					currentChunk = nullptr;
				}
			}
		}

		if (chunkBytes > 0 && currentChunk) {
			FileChunk* chunk = new FileChunk(currentChunk, chunkBytes, chunkIndex++);
			taskQueue.addChunk(chunk);
		}
		else if (currentChunk) {
			delete[] currentChunk;
		}

		CloseHandle(hInputFile);
		delete[] buffer;

		return true;
	}

	bool processChunks() {
		std::vector<HANDLE> threads;
		std::vector<ThreadParams*> threadParamsList;

		for (int i = 0; i < threadCount; ++i) {
			ThreadParams* params = new ThreadParams();
			params->taskQueue = &taskQueue;
			params->resultStorage = &resultStorage;
			threadParamsList.push_back(params);

			HANDLE hThread = CreateThread(NULL, 0, WorkerThreadProc, params, 0, NULL);
			if (hThread) {
				threads.push_back(hThread);
			}
		}

		WaitForMultipleObjects((DWORD)threads.size(), threads.data(), TRUE, INFINITE);

		for (HANDLE hThread : threads) {
			CloseHandle(hThread);
		}

		for (auto params : threadParamsList) {
			delete params;
		}

		return true;
	}

	bool writeResults() {
		HANDLE hOutputFile = CreateFile(outputFile, GENERIC_WRITE, 0, NULL,
			CREATE_ALWAYS, FILE_FLAG_SEQUENTIAL_SCAN, NULL);

		std::vector<ChunkResult> results = resultStorage.getSortedResults();

		DWORD bytesWritten;
		for (const auto& result : results) {
			std::string hashLine = result.hash + "\r\n";
			WriteFile(hOutputFile, hashLine.c_str(), (DWORD)hashLine.size(),
				&bytesWritten, nullptr);
		}

		CloseHandle(hOutputFile);
		return true;
	}

	bool process(DWORD& processingTime) {
		DWORD startTime = GetTickCount();

		readAndSplitFile();
		processChunks();
		writeResults();

		DWORD endTime = GetTickCount();
		processingTime = endTime - startTime;

		return true;
	}
};

void CMFCApp1Dlg::ProcessFile() {
	GetDlgItem(IDC_BUTTON1)->SetWindowTextW(L"Working...");
	GetDlgItem(IDC_BUTTON1)->EnableWindow(FALSE);

	CComboBox* pComboThreads = (CComboBox*)GetDlgItem(IDC_COMBO1);
	int sel = pComboThreads->GetCurSel();

	CString cpuStr;
	pComboThreads->GetLBText(sel, cpuStr);
	int cpuCount = _wtoi(cpuStr);

	FileProcessor processor(m_inputFile, m_outputFile, m_selectedBufferSize, cpuCount);
	DWORD processingTime = 0;

	processor.process(processingTime);

	CString msg;
	msg.Format(L"Operation completed in %lu ms.", processingTime);
	MessageBox(msg, L"Info", MB_OK | MB_ICONINFORMATION);

	GetDlgItem(IDC_BUTTON1)->SetWindowTextW(L"Start &Processing");
	GetDlgItem(IDC_BUTTON1)->EnableWindow(TRUE);
}

void CMFCApp1Dlg::OnBnClickedButton1() {
	ProcessFile();
}