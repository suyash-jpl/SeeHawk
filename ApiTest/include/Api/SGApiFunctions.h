#ifndef __PCTEL_SGAPI_FUNCTION_0CC2D024_96F9_4f43_9A1C_454A0DF315E5_H__
#define __PCTEL_SGAPI_FUNCTION_0CC2D024_96F9_4f43_9A1C_454A0DF315E5_H__

#include "SGApiTypes.h"

#ifdef __cplusplus
extern "C" {
#endif

//==========================================================================
// API life cycle functions
//==========================================================================

TApiStatus SGAPICALL InitializeAPI();

// This function is optional. By default worker threads are not used.
TApiStatus SGAPICALL SetMaxWorkerThreads(int maxNumScanDataWorkerThreads);

// This function is optional. By default queue size is 256.
// Limitation is per each scan.
TApiStatus SGAPICALL SetMaxDataQueueSize(int numberOfMessages);

TApiStatus SGAPICALL DisposeAPI();

// Free pointer ppApiVersion after use by calling ApiFreeMemory
TApiStatus SGAPICALL GetAPIVersion(TVersion** ppApiVersion);

// Used to free memory allocated by API.  Required to free pointers allocated 
// by GetDeviceInfo, RunImmediately, GetDiagnosticInfo, GetGPSData, GetAPIVersion,
// ChannelFrequencyConvert, and GetChannelFrequencyInfo
void SGAPICALL ApiFreeMemory(void* ptr);

//==========================================================================
// Diagnostic functions
//==========================================================================

typedef void (*DiagnosticCallback)(TApiStatus status, 
								   LPCTSTR source, 
								   LPCTSTR message,
								   const SYSTEMTIME* timestamp,
								   void* pContext);

TApiStatus SGAPICALL SetDiagnosticCallback(
	DiagnosticCallback newCallback,
	void* pContext,
	DiagnosticCallback* pCurrentCallback,
	void** ppCurrentContext);

// Free ppDiagInfo after use by calling ApiFreeMemory 
TApiStatus SGAPICALL GetDiagnosticInfo(int deviceId, TDiagnosticInfo** ppDiagInfo);

//==========================================================================
// Device discovery (auto detect) functions
//==========================================================================

// Get all known PCTEL scanner devices
// call ::ApiFreeMemory(pDeviceIdArray) when done with device list
TApiStatus SGAPICALL GetKnownDevices(
	/*in*/ bool forceAutoDetection,
	/*out*/ size_t* pDeviceIdArraySize,	/*out*/ int* pDeviceIdArray[]);

// Same as "GetKnownDevices" above but search is limited to Mx devices 
// (or devices that connect with USB as USB (not USB as virtual Comm Port).
// call ::ApiFreeMemory(pDeviceIdArray) when done with device list
TApiStatus SGAPICALL GetKnownUSBDevices(
	/*in*/ bool forceAutoDetection, 

	/*out*/ size_t* pDeviceIdArraySize, 
	/*out*/ int* pDeviceIdArray[]);

// Same as "GetKnownDevices" above but search is limited to Ex/Cx/Lx devices 
// (devices that connect as a Comm port (virtual or physical Comm Port).
// call ::ApiFreeMemory(pDeviceIdArray) when done with device list
TApiStatus SGAPICALL GetKnownCommDevices(
	/*in*/ bool forceAutoDetection,
	/*out*/ size_t* pDeviceIdArraySize, 
	/*out*/ int* pDeviceIdArray[]);

// Free pointer ppDeviceInfo after use by calling ApiFreeMemory
TApiStatus SGAPICALL GetDeviceInfo(int deviceId, TDeviceInfo** ppDeviceInfo);

// Used to connect to to device if connection string is know in advance
// Can also be used by a device that is already connected to verify the connection.
// pDeviceId is an out parameter that will have the value of the scanner's device Id 
// (if the connection string is known).

// In: LPCTSTR connectionString - should be of type wchar_t since SeeGullMaster.dll
// is built with UNICODE defined

// Out: int* pDeviceId address of int with deviceId associated with connectionString provided
// Out: TApiStatus eStatus_Success if device found.
TApiStatus SGAPICALL CheckConnectionString(LPCTSTR connectionString, 
										   int* pDeviceId);

// Out: size_t* pNumDevices - number of network devices found
// Out: TNetworkDevice* pNetworkDeviceList[] - list of network devices found with device details
// call ::ApiFreeMemory(pNetworkDeviceList) when done with device list
TApiStatus SGAPICALL DiscoverNetworkDevices(size_t* pNumDevices, TNetworkDevice* pNetworkDeviceList[]);

//==========================================================================
// Device Status functions (Mx USB connection Plug & Play)
//==========================================================================

typedef void (*DeviceStatusCallback)(int deviceId, 
									 EDeviceStatus status,
									 const SYSTEMTIME* timestamp,
									 void* pContext);

// After callback is set it can receive one of the three following
// EDeviceStatus values:
// 1) eDeviceStatus_Connected		Mx scanner USB cable was plugged in
// 2) eDeviceStatus_Disconnected	Mx scanner USB cable was unplugged
// 3) eDeviceStatus_ConnectionReset Mx scanner USB connection was closed then reopen (not used yet)
TApiStatus SGAPICALL SetDeviceStatusCallback(
	DeviceStatusCallback newCallback,
	void* pNewContext,
	DeviceStatusCallback* pCurrentCallback,
	void** ppCurrentContext);

// ClearMxBootingUpHistory
//
// If Application is using DeviceStatus callback, and an MX is in the process of
// connecting, but has not finished booting, it returns a device status of
// eDeviceStatus_Connected with a deviceId of -1*(index+1 of BootingConnectionStringList).
// Where index is the zero-based location of that Mx's connection string in the list.
// The connection strings for these booting-up Mx's are stored in a list, the function below clears
// that list.  The list maintains iteslf as connction strings are removed once connected.
//
// If you are making use of DeviceStatus callback when deviceId is negative (i.e. invalid value)
// to do a timer-based retry of autodetection until Mx(s) are connected, then call this function
// if your retry limit has been reached (app has given up waiting for Mx(s) to "go green").
// This list is also cleared if it's been more than seven minutes since the last time something
// was added to the list.
TApiStatus SGAPICALL ClearMxBootingUpHistory();

//==========================================================================
// Heartbeat message callback
//==========================================================================

typedef void (*HeartbeatCallback)(int deviceId,
								  THeartbeatInfo heartbeatInfo,
								  void* pContext);

TApiStatus SGAPICALL SetHeartbeatCallback(
	HeartbeatCallback newCallback,
	void* pNewContext,
	HeartbeatCallback* pCurrentCallback,
	void** ppCurrentContext);

//==========================================================================
// Device life cycle functions
//==========================================================================

TApiStatus SGAPICALL InitDevice(int deviceId);
TApiStatus SGAPICALL DisposeDevice(int deviceId);
TApiStatus SGAPICALL ResetDevice(int deviceId);
bool SGAPICALL IsDeviceConnected(int deviceId);

//==========================================================================
// Scan functions
//==========================================================================

typedef bool (*ScanDataCallback)(TApiStatus status, 
								 int deviceId, int scanId, 
								 const TScanResponse* pData,
								 void* pContext);

TApiStatus SGAPICALL AddScanDataCallback(int deviceId, int scanId, 
										 ScanDataCallback pCallback, 
										 void* pContext,
										 int* pCallbackId);
// Remove all callbacks if pDeviceId == NULL,
// remove all callbacks for specified device if pScanNumber == NULL,
// remove all callbacks for specified device and scan if pCallbackId == NULL,
// otherwise remove specified callback.
TApiStatus SGAPICALL RemoveScanDataCallback(
	/*in, optional*/ int* pDeviceId, 
	/*in, optional*/ int* pScanNumber, 
	/*in, optional*/ int* pCallbackId);

// Used to Run in Auto or Manual modes.  Immediate mode only supported here for
// Ex BlindScan and Ex EnhancedTopNSignal
TApiStatus SGAPICALL RunScan(int deviceId, int scanId, ERunScanMode mode, 
							 const TScanRequest* pReq, 
							 const TScanSampling* pSMode,
							 TDeviceCapacity* pDevCapacity);

TApiStatus SGAPICALL StopScan(int deviceId, int scanId, 
							  uint32* pSlotsRemaining);

TApiStatus SGAPICALL StopAllScans(int deviceId, uint32* pSlotsRemaining);

// Not supported for MX scans, not supported for EX BlindScan and Ex EnhancedTopNSignal (use
// RunScan instead).
// Free pointer ppResp after use by calling ApiFreeMemory
TApiStatus SGAPICALL RunImmediately(int deviceId, const TScanRequest* pReq, 
									const TScanSampling* pSMode,
									TScanResponse** ppResp);

TApiStatus SGAPICALL QueryManualScanData(int deviceId, int scanId);

// NOT IMPLEMENTED
TApiStatus SGAPICALL ChangeScanSchedule(int deviceId, int scanId, 
										const TScanScheduleRequest* pReq,
										TScanScheduleResponse** ppResp);
// NOT IMPLEMENTED
TApiStatus SGAPICALL SetTriggerMode(int deviceId, 
									const TTriggerModeRequest* pReq,
									TTriggerModeResponse** ppResp);

//==========================================================================
// GPS functions
//==========================================================================

typedef bool (*GpsDataCallback)(TApiStatus status, int deviceId, 
								const TGpsData* pData, void* pContext);

TApiStatus SGAPICALL AddGpsDataCallback(int deviceId, 
										GpsDataCallback pCallback, 
										void* pContext,
										int* pCallbackId);

// Remove all callbacks if pDeviceId == NULL,
// remove all callbacks for specified device and scan if pCallbackId == NULL,
// otherwise remove specified callback.
TApiStatus SGAPICALL RemoveGpsDataCallback(
	/*in, optional*/ int* pDeviceId, 
	/*in, optional*/ int* pCallbackId
	);

// Does a "Read Once" and returns the GPS data - No callback required
// Free pointer ppData after use by calling ApiFreeMemory
TApiStatus SGAPICALL GetGpsData(int deviceId, TGpsData** ppData);

TApiStatus SGAPICALL SetGpsReportMode(int deviceId, EReportMode mode);

//==========================================================================
// Miscellaneous functions
//==========================================================================

// mode: 0 - normal, 1 - ignitionSense
// shutoffTime is only used for ignitionSense and is in seconds
TApiStatus SGAPICALL SetOperatingMode(int deviceId, eOpMode mode, 
									  uint32 shutoffTime);

TApiStatus SGAPICALL GetCurrentLicenseInformation(
	int deviceId, TLicenseInquiryResp* licInfo);

// Free pointer pNetworkArray after use by calling ApiFreeMemory
TApiStatus SGAPICALL GetNetworkInterfaces(
	/*in*/	int deviceId, 
	/*out*/ bool* pIsUPnPEnabled,
	/*out*/ size_t* pNetworkArraySize,
	/*out*/ TNetworkConfiguration* pNetworkArray[]);

TApiStatus SGAPICALL SetNetworkInterface(
	/*in*/	int deviceId, 
	/*in*/	TNetworkInterface* pNetworkInterface,	// pNetworkInterface value is *Optional*, if not used set to NULL
	/*in*/	bool *pEnableUPnP);						// pEnableUPnP value is *Optional*, if not used set to NULL

// Free pointer pAntennaArray after use by calling ApiFreeMemory
TApiStatus SGAPICALL GetAntennaRange(
	/*in*/ int deviceId, 
	/*out*/ size_t* pAntennaArraySize,
	/*out*/ TAntenna* pAntennaArray[]);

TApiStatus SGAPICALL SetAntennaRange(
	int deviceId, 
	size_t antennaArraySize, 
	TAntenna* pAntennaArray);

TApiStatus SGAPICALL SetSDCardFolderNamePrefix(
	int deviceId, 
	const wchar_t* pSdCardFolderNamePrefix);

// Free pointer ppResponse after use by calling ApiFreeMemory
TApiStatus SGAPICALL ChannelFrequencyConvert(int deviceId, 
	EChannelToFrequencyConvertMode mode,
	const TChannelFrequencyInfo* pRequest, 
	TChannelFrequencyInfo** ppResponse);

// Free pointer ppResponse after use by calling ApiFreeMemory
TApiStatus SGAPICALL GetChannelFrequencyInfo(int deviceId, 
	const TChannelFrequencyInfoRequest* pRequest,
	TChannelFrequencyInfoResponse** ppResponse);

// For Ex and Lx Only: Enable/Disable Ack Nack Protocol
TApiStatus SGAPICALL ToggleAckNack(int deviceId, bool useAckNack);

// NOT IMPLEMENTED
TApiStatus SGAPICALL SetDeviceReceiverId(int deviceId, uint32 receiverId,
										 uint32* pOldReceiverId);
// NOT IMPLEMENTED To Set Lx Baud Rate
TApiStatus SGAPICALL SetBaudRate(int deviceId, EBaudRateMode* pMode);

// NOT IMPLEMENTED
TApiStatus SGAPICALL GetPulseCount(int deviceId, EPulseCountMode mode,
								   uint32* pCount);

//==========================================================================
// Layer 3 Parsing functions
//==========================================================================

// BCH Layer 3 parsing functions

// Original one that does not do complete set
TApiStatus SGAPICALL ParseWcdmaBchL3Msg(TBchAssembledMessages* pSIBs,
										uint32 bwfParsedMessages,
										TBchParsedMessages* pMessages);

// New version that parses additional layer 3 messages as well as original set
TApiStatus SGAPICALL ParseWcdmaLayer3Msg(TBchAssembledMessages* pSIBs,
										 uint32 bwfParsedMessages,
										 TParsedWcdmaL3Messages* pMessages);

// Must be called after ParseWcdmaLayer3Msg (new one) to free allocated memory
TApiStatus SGAPICALL FreeMemoryForWcdmaLayer3Msg(TParsedWcdmaL3Messages* pMessages);

// BCCH Layer 3 parsing function for Color Code 
TApiStatus SGAPICALL ParseColorCodeBcchMsg(uint8* pData, 
										   TBCCHMessageInfoEx* pBCCHMsgEx);

// PCH Layer 3 parsing function
TApiStatus SGAPICALL ParseL3PCHMsg(uint16 msgtype, uint8* pData, 
								   uint16 len, TPCHMessageInfo* pPCHMsgEx);

// BCCH Layer 3 parsing function for LTE
TApiStatus SGAPICALL ParseLteBcchL3Msg(const TIblock* pIblock, TLteBcchMsgInfo* pLteBcchMsg);

// Call after parsing using ParseLteBcchL3Msg to free memory
TApiStatus SGAPICALL FreeMemoryForLteBcchMsg(TLteBcchMsgInfo* pLteBcchMsg);

// BCCH NB Layer 3 parsing function for LTE NBIoT
TApiStatus SGAPICALL ParseLteBcchNBL3Msg(const TIblock* pIblock, TLteBcchMsgInfoNB* pLteBcchNBMsg);

// Call after parsing using ParseLteBcchNBL3Msg to free memory
TApiStatus SGAPICALL FreeMemoryForLteBcchNBMsg(TLteBcchMsgInfoNB* pLteBcchNBMsg);

// Layer 3 parsing function for nr TopN
TApiStatus SGAPICALL ParseNrBcchMsg(const TIblock* pIblock, TNrLayer3Info* pNrBcchMsg);

// Call after parsing using ParseNrBcchMsg to free memory
TApiStatus SGAPICALL FreeMemoryForNrBcchMsg(TNrLayer3Info* pNrBcchMsg);

// Function to parse Si2Quater Rest Octets
bool SGAPICALL ParseSi2QuaterRestOctets(
	uint8* pRaw, 
	uint32 len, 
	sSI2QuaterRestOctets** ppRestOcts);

// Function to free memory allocated by ParseSi2QuaterRestOctets above
void SGAPICALL FreeRestOctets(sSI2QuaterRestOctets* pRestOcts);

// Function to format Si2Quater Msg To String
bool SGAPICALL Si2QuaterRestOctetsToString(
	sSI2QuaterRestOctets& si2QuaterRestOctets, 
	wchar_t** ppSi2ToStr);

// Function to free memory allocated by Si2QuaterRestOctetsToString above
void SGAPICALL FreeSi2QuaterRestOctetsString(wchar_t* si2ToStr);

#ifdef __cplusplus
} // extern "C"
#endif


#endif // __PCTEL_SGAPI_FUNCTION_0CC2D024_96F9_4f43_9A1C_454A0DF315E5_H__
