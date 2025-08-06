#include <Windows.h>
#include <Api/SGApiFunctions.h>

#include <iostream>
#include <fstream>
using namespace std;

static bool PrintOut = false;
ofstream outfile;

void Usage();
void SendRSSI(int& scan,  TScanRequest **req);
void SendColorCode(int& scan, TScanRequest **req);
void SendSA(int& scan, TScanRequest **req);
void SendTopNPilot(int& scan, TScanRequest **req);
void SendEPS(int& scan, TScanRequest **req);
void SendETopNSignal(int& scan, TScanRequest **req);
void SendQuickTopNSignal(int& scan, TScanRequest **req);
void SendMxBlindScan(int& scan, TScanRequest **req, bool isNr);
void SendTopNNBIoTSignalScan(int& scan, TScanRequest **req);
void SendNrTopNSignalScan(int& scan, TScanRequest **req);
void SendP25DecodeScan(int& scanId, TScanRequest **scanReq);
void SendDmrDecodeScan(int& scanId, TScanRequest **scanReq);
void SendTetraDecodeScan(int& scanId, TScanRequest **scanReq);
void SendP25ULDecode(int& scanId, TScanRequest **scanReq);

bool OutputFilePrompt(string fileName);

bool TestScanDataCallback(TApiStatus status, int deviceId, int scanId,
						  const TScanResponse* pData, void* pContext);

void ShowRSSIResponse(const TScanResponse* pData);
void ShowSpectrumAnalysisResponse(const TScanResponse* pData);
void ShowEPSResponse(const TScanResponse* pData);
void ShowTopNPilotResponse(const TScanResponse* pData);
void ShowColorCodeResponse(const TScanResponse* pData);
void ShowETopNSignalResponse(const TScanResponse* pData);
void ShowQuickTopNSignalResponse(const TScanResponse* pData);
void ShowMxBlindScanResponse(const TScanResponse* pData);
void ShowTopNNBIoTSignalResponse(const TScanResponse* pData);
void ShowNrTopNSignalResponse(const TScanResponse* pData);
void ShowP25DecodeScanResponse(const TScanResponse* pData);
void ShowDmrDecodeScanResponse(const TScanResponse* pData);
void ShowTetraDecodeScanResponse(const TScanResponse* pData);
void ShowP25ULDecodeResponse(const TScanResponse* pData);

// Helper functions for output
void OutputData(char* outstr);
void OutputData(char* format, uint32 value);
void OutputData(char* format, TFrequencyValue value);
void OutputData(char* format, float value);



