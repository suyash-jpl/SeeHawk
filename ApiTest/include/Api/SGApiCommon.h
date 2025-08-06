#ifndef __PCTEL_SGAPI_43A2C964_36EA_46ce_9360_5B5628A5A4B0_H__
#define __PCTEL_SGAPI_43A2C964_36EA_46ce_9360_5B5628A5A4B0_H__


#ifdef SGAPI_EXPORTS
#define SGAPICONST __declspec(dllexport)
#else
#define SGAPICONST __declspec(dllimport)
#endif


#ifdef SGAPI_EXPORTS
#define SGAPICALL __declspec(dllexport) __stdcall
#else
#define SGAPICALL __declspec(dllimport) __stdcall
#endif



#ifdef __cplusplus
extern "C" {
#endif

// =========================================================================
// Common typedefs
// =========================================================================
typedef const char* TConnStr;

typedef char int8;
typedef unsigned char uint8;
typedef short int int16;
typedef unsigned short int uint16;
typedef int int32;
typedef unsigned int uint32;
typedef __int64 int64;
typedef unsigned __int64 uint64;
typedef double DATE;

typedef uint8 byte;
typedef uint64 TFrequencyValue;

typedef struct SBatteryInfo
{
	int32	level;					// Value from 0-100 indication percentage of DC Power
	bool	charging;				// TRUE if charging, FALSE otherwise
} TBatteryInfo;

typedef struct SBatteryPackInfo
{
	bool			dcConnected;	// TRUE if DC Power Connected, FALSE otherwise
	int32			runtime;		// Number of minutes of battery power remaining
	bool			ignitionSense;	// TRUE if in Ignition Sense mode, FALSE otherwise
	int32			batteryPackStatus;
									// [0 - Running] [1 - 10 minutes or less remaining] [2 - Very low, shutdown imminent]
	TBatteryInfo	*pBattery1;		// Optional information about Battery 1
	TBatteryInfo	*pBattery2;		// Optional information about Battery 2
} TBatteryPackInfo;

typedef struct SHeartbeatInfo
{
	int32				status;
	LPCTSTR				message;
	int8				dcPowerLevel;
	SYSTEMTIME			timestamp;
	int8				warrantyExpired;
	int8				calibrationExpired;
	TBatteryPackInfo	*pBatteryPackInfo;
} THeartbeatInfo;

// =========================================================================
// Status type definitions and macros
// =========================================================================

enum EApiStatusCode
{
    eStatus_First                           = -83, 

    // Error statuses
	eStatus_ScannerBusy_StopScanInProgress	= -82,
	eStatus_DSP_Failure						= -81,
	eStatus_ASN1_Decoding_Error				= -80,
	eStatus_FPGA_Image_Incompatible			= -79,
	eStatus_NIOS_Image_Incompatible			= -78,
	eStatus_WiFiDeviceCommandError			= -77,
	eStatus_ServerError						= -76,
	eStatus_RequestOutOfAntennaRange		= -75,
	eStatus_UnableToConnect					= -74,
	eStatus_OpenFileError					= -73,
	eStatus_IncorrectKernelVersion			= -72,
	eStatus_USBDeviceBusy					= -71,
	eStatus_USBDeviceError					= -70,
	eStatus_USBMediaFull					= -69,
	eStatus_USBDeviceMissing				= -68,
	eStatus_SDMediaBusy						= -67,
	eStatus_SDMediaError					= -66,
	eStatus_SDMediaFull						= -65,
	eStatus_SDMediaMissing					= -64,
	eStatus_DeviceInitializationErrorType11	= -63,
	eStatus_DeviceInitializationErrorType10	= -62,
	eStatus_DeviceInitializationErrorType09	= -61,
	eStatus_DeviceInitializationErrorType08	= -60,
	eStatus_DeviceInitializationErrorType07	= -59,
	eStatus_DeviceInitializationErrorType06	= -58,
	eStatus_DeviceInitializationErrorType05	= -57,
	eStatus_DeviceInitializationErrorType04	= -56,
	eStatus_DeviceInitializationErrorType03	= -55,
	eStatus_DeviceInitializationErrorType02	= -54,
	eStatus_DeviceInitializationErrorType01	= -53,
	eStatus_DeviceInitializationError		= -52,
	eStatus_LicenseExpired					= -51,
	eStatus_CorruptConfigTable				= -50,
	eStatus_HardwareRequiredNotInstalled	= -49,
	eStatus_OtherScansWithBlindScanNotSupported = -48,
	eStatus_UnableToProcessInCurrentState	= -47,	
    eStatus_TooManyScanRequests             = -46,
    eStatus_BadPilotId                      = -45,
    eStatus_BadCopilotId                    = -44,
    eStatus_FddModeNotSupported             = -43,
    eStatus_TddModeNotSupported             = -42,
    eStatus_BadDataLength                   = -41,
    eStatus_BadDataType                     = -40,
    eStatus_AlreadyInitialized              = -39,
    eStatus_AlreadyInUse                    = -38,
    eStatus_ApiNotInitialized               = -37,
    eStatus_BadBand                         = -36,
    eStatus_BadBandProtocol                 = -35,
    eStatus_BadChannelFrequency             = -34,
    eStatus_BadChannelStyleBandwidth        = -33,
    eStatus_BadDwellTime                    = -32,
    eStatus_BadManualRequest                = -31,
    eStatus_BadMessage                      = -30,
    eStatus_BadNumberOfBlocks               = -29,
    eStatus_BadParameter                    = -28,
    eStatus_BadProtocol                     = -27,
    eStatus_BadTimingOffset                 = -26,
    eStatus_CallbackFail                    = -25,
    eStatus_DeviceDisconnected              = -24,
    eStatus_DeviceError                     = -23,
    eStatus_DeviceExclusiveMode             = -22,
    eStatus_DeviceNotBooted                 = -21,
    eStatus_DeviceNotFound                  = -20,
    eStatus_DeviceNotInitialized            = -19,
    eStatus_DeviceOverflow                  = -18,
    eStatus_InsufficientBuffer              = -17,
    eStatus_IoError                         = -16,
    eStatus_MandatoryDataRequired           = -15,
    eStatus_MultipleBandsNotSupported       = -14,
    eStatus_MultipleScansNotSupported       = -13,
    eStatus_NoDataAvailable                 = -12,
    eStatus_NoScanRunning                   = -11,
    eStatus_NoTriggerMode                   = -10,
    eStatus_NotSupported                    = -9,
    eStatus_OperationTimeout                = -8,
    eStatus_OptionRequired                  = -7,
    eStatus_OutOfMemory                     = -6,
    eStatus_ParameterOutOfRange             = -5,
    eStatus_UndeclaredMemory                = -4,
    eStatus_TooManyChannels                 = -3,
    eStatus_TooManyPilots                   = -2,
    eStatus_Fail                            = -1,

    // Success status
	eStatus_Success                         = 0,

    // Warning statuses
    eStatus_BadGpsMessage                   = 1,      
    eStatus_CarrierRssiBelowThreshold       = 2,
    eStatus_DataDropped                     = 3,
    eStatus_DeviceNotCallibrated            = 4,
    eStatus_DeviceNotConfigured             = 5,
    eStatus_GpsHoldover                     = 6,
    eStatus_InputValueAdjusted              = 7,
    eStatus_InvalidParameter                = 8,
    eStatus_MessageTruncated                = 9,
    eStatus_NetworkTimeAlignment            = 10,
    eStatus_NoGpsTimeAlignment              = 11,
    eStatus_NoNetworkTimeAlignment          = 12,
    eStatus_NoPilotAvailable                = 13,
    eStatus_RfAttenuatorActive              = 14,
    eStatus_ScanSamplingNotSupported        = 15,
    eStatus_TemperatureNotAvailable         = 16,
    eStatus_TooHighPower                    = 17,
	eStatus_PwrSupplyVoltageTooLow			= 18,
	eStatus_IgnitionNotSensed				= 19,
	eStatus_ResponseRateAdjusted			= 20,
	eStatus_NoLTEInformationBlocksFound		= 21,
	eStatus_UnableToKeepUpWithSamplingTime	= 22,
	eStatus_WiFi_Detected					= 23,
	eStatus_DownConverterNotCalibrated		= 24,
	eStatus_No_PCI_Detected					= 25,
	eStatus_SIB1_Content_Too_Large			= 26,

    eStatus_Last							= 27,
	eStatus_UndefinedStatus					= 512
};

typedef EApiStatusCode TApiStatus;

#define IS_API_ERROR(status) (static_cast<int>(status) < 0)
#define IS_API_SUCCESS(status) ((status) == eStatus_Success)
#define IS_API_WARNING(status) (static_cast<int>(status) > 0)

// =========================================================================
// enum EDeviceStatus
// =========================================================================

enum EDeviceStatus
{
    eDeviceStatus_Connected,
    eDeviceStatus_Disconnected,
	eDeviceStatus_ConnectionReset
};

// =========================================================================
// enum EReportMode
// =========================================================================

enum EReportMode
{
    eReportMode_once,
    eReportMode_auto,
    eReportMode_stop
};


// =========================================================================
// enum EBaudRateMode
// =========================================================================

enum EBaudRateMode
{
    eBaudRateMode_query,
    eBaudRateMode_38400,
    eBaudRateMode_115200
};

// =========================================================================
// enum EPulseCountMode
// =========================================================================

enum EPulseCountMode
{
    ePulseCount_start,
    ePulseCount_stop,
    ePulseCount_request
};


// =========================================================================
// Channel-frequency convert mode
// =========================================================================

enum EChannelToFrequencyConvertMode
{
    eConvert_ChannelToFrequency,
    eConvert_FrequencyToChannel
};


// =========================================================================
// Scan modes
// =========================================================================

enum ERunScanMode
{
	eScanMode_Invalid = -1,
    eScanMode_Auto = 0,
    eScanMode_Manual = 1,
    eScanMode_Immediate = 2,
	eScanMode_AutoWithSDCard = 3,	// These next two modes are for IBflex only
	eScanMode_AutoWithUSBDrive = 4
};

// =========================================================================
// Constants
// =========================================================================

extern SGAPICONST const int INVALID_SCAN_NUMBER;
extern SGAPICONST const int MINIMUM_SCAN_NUMBER;
extern SGAPICONST const int MAXIMUM_SCAN_NUMBER;

extern SGAPICONST const int INVALID_DEVICE_ID;
extern SGAPICONST const int MINIMUM_DEVICE_ID;
extern SGAPICONST const int MAXIMUM_DEVICE_ID;

#ifdef __cplusplus
} // extern "C"
#endif


#endif // __PCTEL_SGAPI_43A2C964_36EA_46ce_9360_5B5628A5A4B0_H__