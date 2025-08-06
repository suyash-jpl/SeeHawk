#ifndef __PCTEL_SGAPI_TYPES_70D29E48_EB78_4f2b_A178_610C2C88BBA7_H__
#define __PCTEL_SGAPI_TYPES_70D29E48_EB78_4f2b_A178_610C2C88BBA7_H__

#include "SGApiCommon.h"
#include "SGApiBch.h"
#include "SGApiBCCH.h"
#include "SGApiPCH.h"
#include "SGApiLteBcch.h"
#include "SGApiNrBcch.h"
#include "GsmClarifyTypes.h"
#include "WcdmaClarifyTypes.h"
#include "GsmSi2QuaterTypes.h"

#ifdef __cplusplus
extern "C" 
{
#endif

#pragma pack(push)
#pragma pack(1)

	// =========================================================================
	// Strutures for TopN BCH Layer 3
	// =========================================================================

	typedef sAssembledMessages		TBchAssembledMessages;
	typedef sParsedMessages			TBchParsedMessages;
	typedef sParsedWcdmaL3Messages	TParsedWcdmaL3Messages;

	// Color Code
	typedef sL3BCCHMessageInfoEx TBCCHMessageInfoEx;
	typedef sL3PCHMessageInfo TPCHMessageInfo;

#pragma pack(pop)

	// =========================================================================
	// Api Constants
	// =========================================================================

	const int BCCH_DATA_LEN = 24;

	// =========================================================================
	// Common data structures
	// =========================================================================

	typedef struct SVersion
	{
		uint16  v1;
		uint16  v2;
		uint16* pV3; // optional
		uint16* pV4; // optional
	} TVersion;

	// =========================================================================
	// Data link buffer structure
	// =========================================================================

	typedef struct SBuffer
	{
		size_t capacity;
		size_t dataSize;
		size_t startPosition;
		byte* pBufferBegin;
	} TBuffer;

	// =========================================================================
	// Device info structures
	// =========================================================================

	typedef struct SLxDeviceInfo
	{
		uint32 maxNumberOfSlots;
		uint32 icdVersion;
		uint32 band1;
		uint32 band2;
		uint32 clockCardId;
		uint32 gpsCardId;
		uint32 hwVersion;
		uint32 bootSWVersion;
		uint32 embeddedSWVersion;
		uint32 dspType;
		uint32 dspVersion;
		uint32 digDevId;
		uint32 digVersion;
		uint32 rfDevId;
		uint32 rfVersion;
		uint32 clockCardEmbSWVersion;
		uint32 clockCardLogicVersion;

		uint32 optionArraySize;
		uint32* pOptionArray;
	} TLxDeviceInfo;

	typedef struct SExLogicDeviceInfo
	{
		uint32 rfBoardIndex;
		uint32 logicDeviceIndex;
		uint32 logicDeviceId;
		uint32 logicDeviceVer;
	} TExLogicDeviceInfo;

	typedef struct SExDeviceInfo
	{
		uint32 maxNumberOfSlots;
		uint32 icdVersion;
		uint32 digitalEsn;
		uint32 bootSWVersion;
		uint32 embeddedSWVersion;
		uint32 interfaces;
		uint32 gpsCardId;
		uint32 clockCardEmbSWVersion;
		uint32 dspType;
		uint32 dspVersion;
		uint32 hwVersion;
		uint32 digDevId;
		uint32 digVersion;
		uint32 band1;
		uint32 band2;
		uint32 band3;
		uint32 band4;
		uint32 rf1Esn;
		uint32 rf2Esn;
		uint32 rf1BoardHwVersion;
		uint32 rf2BoardHwVersion;

		uint32 optionArraySize;
		uint32* pOptionArray;

		uint32 logicDeviceArraySize;
		TExLogicDeviceInfo* pLogicDevices;
	} TExDeviceInfo;

	typedef TExDeviceInfo TCxDeviceInfo;

	typedef struct SExflexLogicDeviceInfo
	{
		uint32 niosDeviceId;
		uint32 niosVersion;
		uint32 fpgaDeviceId;
		uint32 fpgaVersion;
	} TExflexLogicDeviceInfo;

	typedef struct SExflexDeviceInfo
	{
		uint32 maxNumberOfSlots;
		uint32 icdVersion;
		uint32 digitalEsn;
		uint32 bootSWVersion;
		uint32 embeddedSWVersion;
		uint32 interfaces;
		uint32 gpsCardId;
		uint32 clockCardEmbSWVersion;
		uint32 dspType;
		uint32 dspVersion;
		uint32 hwVersion;
		uint32 digDevId;
		uint32 digVersion;
		uint32 superBandType;
		uint32 rf1Esn;
		uint32 rf1BoardHwVersion;
		uint32 status;

		uint32 optionArraySize;
		uint32* pOptionArray;

		uint32 logicDeviceArraySize;
		TExflexLogicDeviceInfo* pLogicDevices;
	} TExflexDeviceInfo;

	enum ECommunicationInterface
	{
		eCommInterface_unknown = 0,
		eCommInterface_usb,
		eCommInterface_rs232,
		eCommInterface_ethernet,
		eCommInterface_bluetooth,
		eCommInterface_aoa,
		eCommInterface_wifi
	};

	typedef struct SIntegerPair
	{
		int64 value1;
		int64 value2;
	} TIntegerPair;

	typedef struct SDate
	{
		uint32 year;    // 1900..3000
		uint32 month;   // 1..12
		uint32 day;     // 1..31
	} TDate;

	typedef struct SDateTime
	{
		uint16	year;			// 1900..3000
		uint8	month;			// 1..12
		uint8	day;			// 1..31
		uint8	hours;			// 0..23
		uint8	minutes;		// 0..59
		uint8	seconds;		// 0..59
		uint16	milliseconds;	// 0..999
	} TDateTime;

	typedef struct SProtoBandConfig
	{
		uint32 protocolCode;
		uint32 bandCode;
		uint8* pAntenna;
		TDate* pExpirationDate;
	} TProtoBandConfig;

	typedef struct SOption
	{
		uint32 optionCode;
		uint32* pProtocolCode;
		uint32* pBandCode;
		TDate*	pExpirationDate;
	} TOption;

	typedef struct SMxDeviceInfo
	{
		TVersion productReferenceVersion;
		TVersion apiVersion;
		TVersion softwareReleaseVersion;
		TVersion asn1Version;
		TDate calibrationDate;

		uint32 numDeviceMacAddressBytes;
		byte* pDeviceMacAddress;
		bool* pMasterSlaveMode;
		bool* pWatchdogStatus;

		uint32 numberOfInterfaces;
		ECommunicationInterface* pInterfaces;

		uint32 numberOfProtoBands;
		TProtoBandConfig* pProtoBands;

		uint32 numberOfOptions;
		TOption* pOptions;

		uint32 bootupStatusCode;	// status code will be 0 when LED is green and 1 otherwise 
	} TMxDeviceInfo;

	typedef TMxDeviceInfo TNGxDeviceInfo;
	typedef TMxDeviceInfo TIBflexDeviceInfo;
	typedef TMxDeviceInfo THBflexDeviceInfo;
	typedef TMxDeviceInfo TMxflexDeviceInfo;
	typedef TMxDeviceInfo TGflexDeviceInfo;

	enum EDeviceType
	{
		eDeviceType_Unknown = 0,
		eDeviceType_Lx,
		eDeviceType_Ex,
		eDeviceType_Mx,
		eDeviceType_Reserved,
		eDeviceType_Cx,
		eDeviceType_NGx,
		eDeviceType_Exflex,
		eDeviceType_AntennaHandheld,
		eDeviceType_AntennaRoofTop,
		eDeviceType_IBflex,
		eDeviceType_Mxflex,
		eDeviceType_HBflex,
		eDeviceType_Gflex,
	};

	enum eOpMode
	{
		eOpMode_Normal = 0,
		eOpMode_IgnitionSense = 1
	};

	typedef struct SAntHandheldDeviceInfo
	{
		uint32 maxNumberOfSlots;
		uint32 icdVersion;
		uint32 band1;
		uint32 band2;
		uint32 clockCardId;
		uint32 gpsCardId;
		uint32 hwVersion;
		uint32 bootSWVersion;
		uint32 embeddedSWVersion;
		uint32 dspType;
		uint32 dspVersion;
		uint32 digDevId;
		uint32 digVersion;
		uint32 rfDevId;
		uint32 rfVersion;
		uint32 clockCardEmbSWVersion;
		uint32 clockCardLogicVersion;

		uint32 optionArraySize;
		uint32* pOptionArray;
	} TAntHandheldDeviceInfo;

	typedef struct SAntRoofTopDeviceInfo
	{
		uint32 maxNumberOfSlots;
		uint32 icdVersion;
		uint32 band1;
		uint32 band2;
		uint32 clockCardId;
		uint32 gpsCardId;
		uint32 hwVersion;
		uint32 bootSWVersion;
		uint32 embeddedSWVersion;
		uint32 dspType;
		uint32 dspVersion;
		uint32 digDevId;
		uint32 digVersion;
		uint32 rfDevId;
		uint32 rfVersion;
		uint32 clockCardEmbSWVersion;
		uint32 clockCardLogicVersion;

		uint32 optionArraySize;
		uint32* pOptionArray;
	} TAntRoofTopDeviceInfo;

	typedef struct SDeviceInfo
	{
		int deviceId;
		const char* pConnectionString;
		unsigned long* pUsedByProcessId;

		uint8 esn[8];

		EDeviceType deviceType;
		union 
		{
			TLxDeviceInfo* pLxDeviceInfo;
			TExDeviceInfo* pExDeviceInfo;
			TCxDeviceInfo* pCxDeviceInfo;
			TMxDeviceInfo* pMxDeviceInfo;
			TNGxDeviceInfo* pNGxDeviceInfo;
			TExflexDeviceInfo* pExflexDeviceInfo;
			TAntHandheldDeviceInfo* pAntHandheldDeviceInfo;
			TAntRoofTopDeviceInfo* pAntRoofTopDeviceInfo;
			TIBflexDeviceInfo* pIBflexDeviceInfo;
			THBflexDeviceInfo* pHBflexDeviceInfo;
			TMxflexDeviceInfo* pMxflexDeviceInfo;
			TGflexDeviceInfo* pGflexDeviceInfo;
			void* pReservedDeviceInfo;
		} typedInfo;

	} TDeviceInfo;	

	// =========================================================================
	// TLicenseInquiryResp
	// =========================================================================

	typedef struct SLicenseBalance
	{
		uint32	minutes;			
		uint32	hours;
		uint32	days;
	} TLicenseBalance;

	typedef struct SCalibrationInfo
	{
		byte	version;			// 0 if not calibrated
		byte	year;				// Calibration year offset from 2000
		byte	month;				// 1 - 12
		byte	day;				// 1 - 31
	} TCalibrationInfo;

	typedef struct SLicenseInquiryResp
	{
		uint32 status;				// Status Code (0 = OK)
		uint64 esn;					// Electronic Serial Number (ESN)
		uint32 currentTime;			// Current time in UTC Time in seconds
		uint32 warrantyExpTime;		// Warranty Expiration Time in UTC Time in seconds
		uint32 licenseNumber;		// License Number of latest license

		uint32 licenseModel;		// 0 - Rental, 1 - Pay-per-use, 3 - Own 
		uint32 licenseState;		// 0 - Active Normal, 3 - Expired

		uint32 expiration;			// Latest License Expiration Time in UTC Time in seconds
		TLicenseBalance balance;	// Time remaining on curernt license
		TCalibrationInfo calInfo;
	} TLicenseInquiryResp;

	// =========================================================================
	// Network Interface
	// =========================================================================

	enum EWiFiSecurity
	{
		eSecurity_WEP = 0,
		eSecurity_WPA_Personal = 1,
		eSecurity_WPA_Enterprise = 2,
		eSecurity_WPA2_Personal = 3,
		eSecurity_WPA2_Enterprise = 4,
		eSecurity_Open = 5
	};

	typedef struct SNetworkInterface
	{
		// Requuired fields:
		byte macAddress[8];					// network MAC Address
		bool enableDHCP;					// flag to enable/disable DHCP 
		bool isDefaultInterface;			// flag to indicate this interface is device default

		// Optional common fields:
		bool hasIpv4Address;
		byte ipv4Address[4];				// optional IP Address
		bool hasSubnetMask;
		byte subnetMask[4];					// optional Subnet Mask
		bool hasDefaultGateway;
		byte defaultGateway[4];				// optional Default Gateway

		// Optional WiFi only fields
		wchar_t* pRouterSSID;				// optional Router SSID
		wchar_t* pWirelessKey;				// optional Wireless Key
		EWiFiSecurity* pWifiSecurityMode;	// optional WiFi Security Mode
	} TNetworkInterface;

	typedef struct SNetworkConfiguration
	{
		uint32 status;					// Status Code (0 = OK)
		wchar_t* name;					// network name
		TNetworkInterface settings;		// network settings
	} TNetworkConfiguration;

	// =========================================================================
	// Network Device 
	// =========================================================================

	typedef struct SNetworkDevice
	{
		EDeviceType deviceType;
		wchar_t esn[20];
		uint8 ipAddress[4];
		wchar_t description[80];
		wchar_t connectionString[40];
	} TNetworkDevice;

	// =========================================================================
	// Antenna 
	// =========================================================================

	typedef struct SAntenna
	{
		uint32 antennaId;
		TFrequencyValue minFrequency;			// in Hz
		TFrequencyValue maxFrequency;			// in Hz
	} TAntenna;

	// =========================================================================
	// TDiagnosticInfo
	// =========================================================================

	typedef struct SDiagnosticInfo
	{
		uint32 numberOfCodes;
		uint32* pCodes;
	} TDiagnosticInfo;

	// =========================================================================
	// TDeviceCapacity
	// =========================================================================

	typedef struct SDeviceCapacity
	{
		uint32 slotsUsed;
		uint32 slotsRemaining;
	} TDeviceCapacity;

	// =========================================================================
	// TScanScheduleRequest
	// =========================================================================

	typedef struct SScanScheduleRequest
	{
	} TScanScheduleRequest;

	// =========================================================================
	// TScanScheduleResponse
	// =========================================================================

	typedef struct SScanScheduleResponse
	{
	} TScanScheduleResponse;

	// =========================================================================
	// TTriggerModeRequest
	// =========================================================================

	typedef struct STriggerModeRequest
	{
	} TTriggerModeRequest;

	// =========================================================================
	// TTriggerModeResponse
	// =========================================================================

	typedef struct STriggerModeResponse
	{
	} TTriggerModeResponse;

	// =========================================================================
	// TGpsData
	// =========================================================================

	typedef struct SSchedulerEntry
	{
		uint8 listNumber;
		uint8 loopCount;
	} TSchedulerEntry;

	typedef struct SSchedulerEntries
	{
		uint8 numberOfEntries;
		TSchedulerEntry* pEntries;
	} TSchedulerEntries;

	typedef struct SGpsData
	{
		EReportMode reportMode;

		double longitude;   // degrees
		double latitude;    // degrees
		double altitude;    // meters
		double velocity;    // mph
		double heading;     // degrees 

		// Corresponds to eICD Status code field of GPS response message
		uint32 gpsStatus; 
		// Corresponds to eICD GPS mode field of GPS response message
		uint8  gpsMode;
		uint8  numberOfSatellites;

		uint16 utcYear;           
		uint8  utcMonth;          
		uint8  utcDay;            
		uint8  utcHour;           
		uint8  utcMinute;         
		uint8  utcSeconds;        
		uint8  leapSeconds;      
		uint32 gpsSeconds; 

		TSchedulerEntries* pEntries;
	} TGpsData;

	// =========================================================================
	// TChannelFrequencyInfoRequest
	// =========================================================================

	typedef struct SChannelFrequencyInfoRequest
	{
		uint32 bandCode;
		uint32 protocolCode;
	} TChannelFrequencyInfoRequest;

	// =========================================================================
	// TChannelFrequencyInfoResponse
	// =========================================================================

	typedef struct SChannelFrequencyRegion
	{
		TFrequencyValue startFrequency;
		TFrequencyValue stopFrequency;
		uint32 startChannel;
		uint32 stopChannel;
		uint32 channelSpacing;
		uint32 bandwidth;
		uint32 channelStyleCode;
		uint32 channelModifierCode;
	} TChannelFrequencyRegion;

	typedef struct SChannelFrequencyInfoResponse
	{
		uint32 bandCode;
		uint32 protocolCode;
		uint32 numberOfRegions;
		TChannelFrequencyRegion* pChFreqRegionsArray;
	} TChannelFrequencyInfoResponse;

	// =========================================================================
	// Frequency list
	// =========================================================================

	typedef struct SFrequency
	{
		uint32 bandwidthCode;
		TFrequencyValue frequency;
	} TFrequency;

	typedef struct SFrequencyList
	{
		uint32 bandCode;
		uint32 numberOfFrequencies;
		TFrequency* pFrequencies;
	} TFrequencyList;

	// =========================================================================
	// Channel list
	// =========================================================================

	typedef struct SChannel
	{
		uint8  channelStyleCode;
		uint32 channelId;
	} TChannel;

	typedef struct SChannelList
	{
		uint16 protocolCode;
		uint16 bandCode;
		uint16 numberOfChannels;
		TChannel* pChannels;
	} TChannelList;

	// =========================================================================
	// TChannelFrequencyInfo
	// =========================================================================

	typedef struct SChannelFrequencyInfo
	{
		uint32 protocolCode;
		uint32 bandCode;
		uint32 channelizationCode;	// 0 for standard or 1 for additional
		TChannel channel;
		TFrequencyValue frequency;	// in Hz  
		uint32 bandwidth;			// in Hz
	} TChannelFrequencyInfo;

	// =========================================================================
	// Channel or Frequency Types
	// =========================================================================

	typedef struct SChannelOrFrequency
	{
		bool channelSpecified;
		union
		{
			TChannelList channelList;
			TFrequencyList frequencyList;
		} data;
	} TChannelOrFrequency;

	typedef struct SSingleChannelOrFrequency
	{
		bool isChannel;
		union
		{
			TChannel*	pChannel;
			TFrequency*	pFrequency;
		} chanFreq;

	} TSingleChannelOrFrequency;

	typedef struct SProtocolBandChannelOrFrequency
	{
		uint32						bandCode;			// band code for band to use 
		uint32						protocolCode;		// protocol code for protocol to use
		TSingleChannelOrFrequency	channelOrFrequency;	// Channel Or Frequency value (one or the other)
	} TProtocolBandChannelOrFrequency;

	// =========================================================================
	// Timestamp
	// =========================================================================

	typedef struct STimestamp
	{
		uint32 gpsSeconds;
		uint32 hrTimestamp;
		uint32 extHrTimestamp;
		void* pReserved;
	} TTimestamp;

	// =========================================================================
	// Scan sampling
	// =========================================================================

	typedef struct SScanSamplingMode
	{
		uint32 useMinimalReporting : 1;
		uint32 getAverage : 1;
		uint32 getMinimum : 1;
		uint32 getMaximum : 1;
		uint32 getStandardDeviation: 1;
		uint32 getMedian : 1;
	} TScanSamplingMode;

	enum EScanSamplingTriggerType
	{
		eScanSampling_Distance,
		eScanSampling_Counts,
		eScanSampling_Time
	};

	typedef struct SScanSampling
	{
		TScanSamplingMode mode;
		EScanSamplingTriggerType triggerType;
		uint32 triggerValue;
	} TScanSampling;

	// =========================================================================
	// TFloatSampledValue
	// =========================================================================

	typedef struct SIntSampledValue
	{
		uint32 averageCounter;
		int32 value; // average, median or just value

		uint32 stdDeviationPresent : 1;
		uint32 minValuePresent : 1;
		uint32 maxValuePresent : 1;

		float  stdDeviation;
		int32 minValue;
		int32 maxValue;
	} TIntSampledValue;

	typedef struct SFloatSampledValue
	{
		uint32 averageCounter;
		float  value; // average, median or just value

		uint32 stdDeviationPresent : 1;
		uint32 minValuePresent : 1;
		uint32 maxValuePresent : 1;

		float  stdDeviation;
		float  minValue;
		float  maxValue;
	} TFloatSampledValue;

	// =========================================================================
	// PCH
	// =========================================================================
	typedef struct SPchData
	{
		// TODO
	} TPchData;

	// =========================================================================
	// Layer 3
	// =========================================================================

	typedef struct SLayer3Data
	{
		uint8 data[24];
	} TLayer3Data;

	typedef struct SCchData 
	{
		uint8 data[24];
	} TCchData;

	// =========================================================================
	// Data modes
	// =========================================================================

	typedef struct SDataModeArray
	{
		uint16  numberOfDataModes;
		uint32* pDataModes;
	} TDataModeArray;

	enum EDataModeBlockValueType
	{
		eDataModeBlockValueType_Unknown = 0,
		eDataModeBlockValueType_Float,
		eDataModeBlockValueType_Int,
		eDataModeBlockValueType_Cch,
		eDataModeBlockValueType_L3Data,
		eDataModeBlockValueType_Pch
	};

	typedef struct SDataModeBlock
	{
		uint32 dataMode;
		EDataModeBlockValueType valueType;
		union
		{
			TFloatSampledValue* pFVal;
			TIntSampledValue*   pIVal;
			TCchData*           pCchData;
			TLayer3Data*        pL3Data;
			TPchData*           pPchData;
		} value;
	} TDataModeBlock;

	// =========================================================================
	// RSSI scan for channels
	// =========================================================================

	typedef struct SRssiChannelRequest
	{
		TChannelList channels;
		bool useStackMode;
	} TRssiChannelRequest;

	typedef struct SRssiChannelDataBlock
	{
		TChannel channel;
		uint32 channelStatus;
		TFloatSampledValue value;
	} TRssiChannelDataBlock;

	typedef struct SRssiChannelResponse
	{
		uint16 numberOfUniqueChannels;
		uint16 numberOfDataBlocks;
		TRssiChannelDataBlock* pDataBlocks; // array
	} TRssiChannelResponse;

	// =========================================================================
	// RSSI scan for frequencies
	// =========================================================================

	typedef struct SRssiFrequencyRequest
	{
		TFrequencyList frequencies;
		bool useStackMode;
	} TRssiFrequencyRequest;

	typedef struct SRssiFrequencyDataBlock
	{
		TFrequency frequency;
		uint32 frequencyStatus;
		float value;
	} TRssiFrequencyDataBlock;

	typedef struct SRssiFrequencyResponse
	{
		uint16 numberOfUniqueFrequencies;
		uint16 numberOfDataBlocks;
		TRssiFrequencyDataBlock* pDataBlocks; // array
	} TRssiFrequencyResponse;

	// =========================================================================
	// Enhanced Power Scan
	// =========================================================================

	typedef struct SEnhancedPowerScanRequest
	{
		// If Ex or EXflex, frequency value is limited to 40 bits (1,099,511,627,775 Hz is max)
		TChannelOrFrequency channelOrFrequency;
		uint16 epsFlags;				// 0 - Center, 256 - Min, 512 - Max
		uint32 timingPeriodMark;
		uint32 timingPeriodMarkOffset;
		uint32 measurementWindow;		// Optional, 0 for auto configuration
		uint16 numberOfBins;
		uint16 resolutionBW;
		uint16 frequencyStepSize;
		uint8  numberOfSweeps;			// Optional, Used only for Spectrum Analysis scan
		uint16 numReservedInUse;		// Optional, for internal use by PCTEL only
		uint8  reservedInternal[64];	// Optional, for internal use by PCTEL only
		uint16* pTimeUnit;				// Optional, 0 - 50 micro seconds, 
										//		1 - 1/30.72 micro seconds (32.5520833 nano seconds) 
										//		default is 0
		int16* pReserved;				// Optional, for internal use by PCTEL only
	} TEnhancedPowerScanRequest;

	typedef struct SEnhancedPowerScanResponse
	{
		// If Ex or EXflex, frequency value is limited to 40 bits (1,099,511,627,775 Hz is max)
		TFrequency frequency;
		uint16 frequencyStepSize;
		uint32 numberOfDataBlocks;
		uint32 status;
		TFloatSampledValue* pDataBlocks;    // array
	} TEnhancedPowerScanResponse;

	// =========================================================================
	// Top N Signal Scan
	// =========================================================================

	typedef struct STopNSignalSyncReqElement
	{
		float  measurementThreshold; // dBm
		TDataModeArray dataModes;
		uint8  operationalMode;
	} TTopNSignalSyncReqElement;

	typedef struct SSubBandConfig
	{
		uint16 subBandStart;
		uint16 numberOfSubBands;
		uint16 subBandSize;
	} TSubBandConfig;

	typedef struct STopNSignalRefReqElement
	{
		float  measurementThreshold; // dBm
		TDataModeArray dataModes;
		uint8  operationalMode;
		TSubBandConfig *pSubBandConfig; //Optional
	} TTopNSignalRefReqElement;

	typedef struct STopNSignalScanRequest
	{
		// Top N Signal Request element
		float  carrierRssiThreshold; // dbM
		uint8  numberOfSignals;
		uint8  *pNumberOfRxAntennaPorts;            //Optional
		uint8  numberOfTxAntennaPorts;
		uint8  cyclicPrefix;						// (0 or 1)

		TTopNSignalSyncReqElement* pSyncElement;    // optional 
		TTopNSignalRefReqElement*  pRefElement;     // optional 

		TChannelOrFrequency channelOrFrequency;
	} TTopNSignalScanRequest;

	typedef struct STopNSignalSyncBlock
	{
		uint8  blockStatus;
		uint16 cellId;
		uint16 uniqueId;
		uint8  cyclicPrefix;				// (0 or 1)
		uint8  numberOfAntennaPorts;
		// Values for data modes
		TIntSampledValue*   pTimeOffset;    // optional 
		TFloatSampledValue* pPSCH_RQ;       // optional 
		TFloatSampledValue* pPSCH_RP;       // optional 
		TFloatSampledValue* pSSCH_RQ;       // optional 
		TFloatSampledValue* pSSCH_RP;       // optional 
		TFloatSampledValue* pSCH_CINR;      // optional 
	} TTopNSignalSyncBlock;

	typedef struct STopNSignalRefBlock
	{
		uint8  blockStatus;
		uint16 cellId;
		uint16 uniqueId;
		uint8  cyclicPrefix;				// (0 or 1)
		uint8  numberOfAntennaPorts;
		uint8  numberOfRbBlocks;

		// Values for data modes
		TIntSampledValue*   pTimeOffset;    // optional 
		TIntSampledValue*   pDelaySpread;   // optional 
		TFloatSampledValue* pRS_RQ;			// optional 
		TFloatSampledValue* pRS_RP;			// optional 
		TFloatSampledValue* pRS_RQi;		// optional array
		TFloatSampledValue* pRS_RPi;		// optional array
		TFloatSampledValue* pRS_CINR;		// optional 
		TFloatSampledValue* pRB_RQ;			// optional array
		TFloatSampledValue* pRB_RP;			// optional array
		TFloatSampledValue* pRB_CINR;		// optional array
	} TTopNSignalRefBlock;

	typedef struct STopNSignalScanResponse
	{
		TChannelOrFrequency channelOrFrequency; // single channel or frequency
		TFloatSampledValue carrierRssi;

		uint32 syncStatus;
		uint8  numberOfSyncBlocks;
		TTopNSignalSyncBlock* pSyncBlocks;  // array

		uint32 refStatus;
		uint8  numberOfRefBlocks;
		TTopNSignalRefBlock* pRefBlocks;    // array
	} TTopNSignalScanResponse;

	// =========================================================================
	// Spectrum analysis
	// =========================================================================

	typedef struct SSpectrumAnalysisRequest
	{
		uint16 numberOfBins;
		uint32 bandCode;
		// If Ex or EXflex, frequency value is limited to 40 bits (1,099,511,627,775 Hz is max)
		TFrequencyValue startFrequency;	
		uint32 resolutionBandwidth;
		uint8  numberOfSweeps;
	} TSpectrumAnalysisRequest;

	typedef struct SSpectrumAnalysisResponse
	{
		uint32 status;
		uint16 numberOfDataBlocks;
		TFloatSampledValue* pDataBlocks;    // array
	} TSpectrumAnalysisResponse;

	// =========================================================================
	// Top N Pilot
	// =========================================================================
	typedef struct SLayer3Msg
	{
		uint32 msgType;
		uint16 msgLength;   // message length in bits!
		uint8* pMsg;        // array
	} TLayer3Msg;

	typedef struct SLayerMsgType
	{
		uint32 numL3MsgTypes;
		uint32* pL3MsgTypeList;
	} TLayer3MessageType;

	typedef struct STopNPilotRequest
	{
		uint16 numberOfPilots;
		TDataModeArray dataModes;
		TChannelList channels;      // lx and ex support only 1 channel
		uint8  timeOffset;
		uint8  correlationTaps;		// Pilot Mode = (correlationTaps >> 3) & 0x07

		// Pilot mode (after correlationTaps is shifted 3 to the right & 0x07)
		// mode values:	0 - High Speed				 
		//				1 - High Dynamic			 
		//				2 - Reserved				
		//				3 - Sync DL					
		//				4 - midambleMode			
		//				5 - SyncDL midamble combined

		uint8  timingMode;
		uint16 chipWindowSize;				// Pilot Window Length = chipWindowSize & 0x007F
											// Pilot Window Mode = (chipWindowSize >> 8) & 0x0003
											// Pilot Window Search = (chipWindowSize >> 10) & 0x0003
		float  pnThreshold;
		uint32 dwellingTime;				// Reserved for Mx TopN w/BCH, set to zero otherwise.
		TLayer3MessageType layer3MsgType;	// Reserved for Mx TopN w/BCH, set to zero otherwise.
	} TTopNPilotRequest;

	typedef struct STopNPilotDataBlock
	{
		uint16 pilotId;
		uint8  status;
		uint16 numberOfDataModes;
		TDataModeBlock* pDataModeBlocks;// array
		uint32* pDetectionRate;			// Optional
		uint8  pilotAssistInfo;			// Used to process L3 messages
		uint32 numberOfL3Msg;
		TLayer3Msg* pL3MsgList;			// array with numberOfL3Msg members
		TBchAssembledMessages l3AssembledMsgs;
	} TTopNPilotDataBlock;

	typedef struct SLxTimeSlotData
	{
		float data[320];
	} TLxTimeSlotData;

	typedef struct SChannelPilotBlock
	{
		TChannel channel;
		uint32 status;
		TFloatSampledValue io;
		TFloatSampledValue* pIo2;			// optional - IO for midamble mode (TDSCDMA)
		TLxTimeSlotData* pTimeSlotData;     // optional
		uint16 numberOfDataBlock;
		TTopNPilotDataBlock* pDataBlocks;   // array
	} TChannelPilotBlock;

	typedef struct STopNPilotResponse
	{
		int numberOfChannelBlocks;              //always=1 for Lx/Ex
		TChannelPilotBlock* pChannelBlocks;
	} TTopNPilotResponse;

	// =========================================================================
	// Top N Pilot BCH
	// =========================================================================

	typedef struct STopNPilotBchRequest
	{
		uint8 numberOfPilots;
		uint8 measurementMode;		// TDCDMA only: 0 - Midamble, 8 - Sync-DL (bit 3)
		TDataModeArray dataModes;
		TChannelList channels;      // lx and ex support only 1 channel
		float  pnThreshold;
		uint32 layer3MsgType;
		uint32 dwellingTime;
	} TTopNPilotBchRequest;

	typedef struct STopNPilotBchDataBlock
	{
		uint16 pilotId;
		uint8  pilotStatus;
		uint8  pilotAssistInfo;
		uint16 numberOfDataModes;
		TDataModeBlock* pDataModeBlocks; // array
		uint8 numberOfL3Msg;
		TLayer3Msg* pL3Msg; // array
		TBchAssembledMessages l3Messages;
	} TTopNPilotBchDataBlock;

	typedef struct SChannelBchBlock
	{
		TChannel channel;
		TFloatSampledValue io;
		uint16 dataCollectionStatus;
		uint16 numberOfDataBlock;
		TTopNPilotBchDataBlock* pDataBlocks; // array
	} TChannelBchBlock;

	typedef struct STopNPilotBchResponse
	{
		int numberOfChannelBlocks;               // this will always be = 1 for LX/EX
		TChannelBchBlock* pChannelBlocks;
	} TTopNPilotBchResponse;

	// =========================================================================
	// Color Code Data Types
	// =========================================================================

	typedef struct SColorCodeRequest
	{
		TChannelList channels;
		uint32 numChanRet;
		TDataModeArray dataModes;
		float  rssiThreshold;
		uint16 *pControlChannelMessages;	// optional
		bool enableMultipleColorCode;
		uint8 collectionMode;
		uint32 dwellingTime;
		bool useStackMode;
	} TColorCodeRequest;

	typedef struct CBCCHBlock
	{
		uint16 bcchMessageCode;
		uint8 BCCHBlock[24];
	} TBCCHBlock;

	typedef struct SCCHDataBlock
	{
		int status;
		uint16* pColorCode;                 // optional 
		TFloatSampledValue *pCtoI;          // optional 
		TIntSampledValue *pHrToA;           // optional 
		uint16 numOfBcchBlocks;
		TBCCHBlock* pBCCHData;              
	} TCCHDataBlock;

	typedef struct SColorCodeChannelDataBlock
	{
		TChannel channel;
		uint32 channelStatus;
		uint32 bandCode;
		TFloatSampledValue carrierRssi;
		uint16 numberOfColorCodes;
		TCCHDataBlock* pCCHData;
	} TColorCodeChannelDataBlock;

	typedef struct SColorCodeResponse
	{
		uint16 numberOfUniqueChannels;
		uint16 numberOfDataBlocks;
		TColorCodeChannelDataBlock* pDataBlocks; // array
	} TColorCodeResponse;

	// =========================================================================
	// Code Domain Data Types
	// =========================================================================

	typedef struct SCodeDomainRequest
	{
		TChannel	channel;	// Which frequency channel to scan for the pilots on.
		uint16		band;		// Band of Channel
		uint16 		protocol;	// Protocol for Channel
		TDataModeArray dataModes;
		uint32 walshCodeLength;	// Length of Walsh Codes used for this list (0=64, 1=128) 
		uint32 chipWindowSize;	// Sets the chip window size in 1-64 range
		uint32 pilotNumber;		// Pilot Number to perform Code Domain Analysis on
		uint32 timingMode;		// 0=GPS only, 1=Sync and 2=GPS priority defines the scanner mode for acquiring chip timing/synchronization
		uint32 numbCode;		// Number of Code Channels that Follow (64 or 128 max depending on the Walsh Code Length field).
		uint16* pCodeChannel;	// Identifier(s) of the Code Channel(s) to return data for (0 to 63 or 127 depending on the Walsh Code Length field).
	} TCodeDomainRequest;

	typedef struct SCodeDomainDataBlock
	{
		uint32 codeChannel;			// Code Channel identifier
		uint8  status;				// Code Channel Status
		TFloatSampledValue  ecwEc;	// Code Channel Data
	} TCodeDomainDataBlock;

	typedef struct SCodeDomainResponse
	{
		TIntSampledValue frequencyOffset;	// Must be 0 for Lx.  For Ex: Frequency Offset in Hz. 
		// Valid values range is -10000 to 10000.
		// If pilot is not detected, 0x7FFF is returned. 

		TIntSampledValue estimatedRho;		// Reserved for LX, must be 0.
		// For Ex: Estimated Rho *10000 is a modulation quality. 
		// Estimated Rho*10000 valid values range is  0 to 10000.
		// If pilot is not detected, 0x7FFF is returned

		TFloatSampledValue  io;				// Io is total power in the channel (RSSI).
		TIntSampledValue pilotDelay;		// Reserved for LX, must be 0.
		// For EX: Pilot Delay in chips. 
		// Valid values range is dependent on 
		// Pilot Window Mode.of Window Chip Size field
		// If pilot is not detected, 0x7FFF is returned.

		TIntSampledValue pilotDelayFractional; // Reserved for LX, must be 0.
		// For Ex: Pilot Delay Fractional portion in 1/100ths of chip. 
		// Valid values range is 0 to 99.
		// If pilot is not detected, 0x00 is returned.

		uint32 numDataBlocks;				// How many points in this response
		TCodeDomainDataBlock* pDataBlock;	// Code Domain Data Block
	} TCodeDomainResponse;

	// =========================================================================
	// Time Slot Data Types
	// =========================================================================
	typedef struct STimeSlotRequest
	{
		TChannel	channel;			// Which frequency channel to scan for the pilots on.
		uint16		band;				// Band of Channel
		uint16 		protocol;			// Protocol for Channel
		TDataModeArray dataModes;
		uint32		compressionRate;	//Sample, Symbol or Chip Compression Rate.
		uint32		decimationRate;		// Decimation Rate
	} TTimeSlotRequest;

	typedef struct STimeSlotResponse
	{
		float	io;						// Total power in the channel (RSSI)
		uint32	compressionRate;		// Sample, Symbol or Chip Compression Rate.
		float*	pDataBlock;				// Time Slot Data.
	} TTimeSlotResponse;

	// =========================================================================
	// Pilot Zoom Data Types
	// =========================================================================

	typedef struct SPilotZoomRequest
	{
		TChannel	channel;			// Which frequency channel to scan for the pilots on.
		uint16		band;				// Band of Channel
		uint16 		protocol;			// Protocol for Channel
		TDataModeArray dataModes;
		uint32		zoomWindowSize;		// Number of chips to return results
		uint32		correlationTaps;	// Number of Correlation Taps (0=128, 1=256, 2=512, 3=1024) 
		uint32      pilotNumber;        // Pilot number to zoom into
		int32		zoomWindowStart;	// Defines start of the zoom window in chips with respect to beginning of the selected Pilot sequence. Can be from -32 to +31
		uint32		timingMode;			// 0=GPS only, 1=Sync and 2=GPS priority defines the scanner mode for acquiring chip timing/synchronization
	} TPilotZoomRequest;

	typedef struct SPilotZoomResponse
	{
		uint32 pilotNumber;				// Which pilot was zoomed into.
		int32  zoomWindowStart;			// Defines start of the zoom window in chips with respect to beginning of the selected Pilot sequence. Can be from -32 to +31	
		float  io;						// Io is total power in the channel (RSSI)
		uint32 numDataBlocks;			// How many chips in this response.
		float *pDataBlock;				// Data Blocks
	} TPilotZoomResponse;

	// =========================================================================
	// Pilot Scan Data Types
	// =========================================================================

	typedef struct SPilotScanRequest
	{
		TChannel	channel;			// Which frequency channel to scan for the pilots on.
		uint16		band;				// Band of Channel
		uint16 		protocol;			// Protocol for Channel
		TDataModeArray dataModes;
		uint32		numPilots;			// Number of Pilots in List
		uint32		correlationTaps;	// Number of Correlation Taps (0=128, 1=256, 2=512, 3=1024, 4=2048) 
		uint32		chipWindowSize;		// Sets the chip window size in the 1 - 64 range.
		uint32		decimationRate;		// not used 
		float		pnThreshold;		// PN Threshold in dB
		uint16*		pPilotNumbers;		// Pilot numbers blocks
		uint32		timingMode;			// 0=GPS only, 1=Sync and 2=GPS priority defines the scanner mode for acquiring chip timing/synchronization
	} TPilotScanRequest;

	typedef struct SPilotScanResponse
	{
		float				io;				// Io is total power in the channel (RSSI).
		uint32				numDataBlocks;	// How many pilots in this response.
		TTopNPilotDataBlock* pDataBlocks;	// TopN Pilot Data blocks	
		TLxTimeSlotData*	pTimeSlotData;	// optional
	} TPilotScanResponse;

	// =========================================================================
	// TopN Pilot PCH Scan Data Types
	// =========================================================================

	typedef struct STopNPilotPCHRequest
	{
		uint16 numberOfPilots;
		TDataModeArray dataModes;
		TChannelList channels;      // lx and ex support only 1 channel
		uint8  timingMode;
		uint16 chipWindowSize;
		float  pnThreshold;
		uint32 requestedMsgType;
	} TTopNPilotPCHRequest;

	typedef struct SPCHPilotDecodeMessage
	{
		uint32 msgType;
		uint32 msgLen;
		uint8 msg[256]; 
	} TPCHPilotDecodeMessage;

	typedef struct STopNPilotPCHScanDataBlock
	{
		TTopNPilotDataBlock pilotData;
		uint32 numMsgs;
		TPCHPilotDecodeMessage pchDataBlock[13];
	} TTopNPilotPCHScanDataBlock;

	typedef struct STopNPilotPCHResponse
	{
		TChannel channel;
		TFloatSampledValue io;
		uint16 numberOfDataBlock;
		TTopNPilotPCHScanDataBlock* pDataBlocks;   // array
	} TTopNPilotPCHResponse;

	// =========================================================================
	// Enhanced Top N Signal Types
	// =========================================================================

	typedef struct SEnhancedTopNSignalRequestElement
	{
		float		carrierRssiThreshold;	 
		uint8		numberOfSignals;
		uint8 *		pNumberOfTxAntennaPorts;	// Optional
		uint8 *		pNumberOfRxAntennaPorts;	// Optional
		uint8 *		pCyclicPrefix;				// Optional (0 or 1)
		uint32*		pSignalMode;				// Optional (0 - standard, 1 - high speed train, 2 - 4G/5G spectrum sharing enabled,
												//           3 - Ultra High Speed, 4 - 4G/5G Spectrum Sharing Ultra High Speed )
	} TEnhancedTopNSignalRequestElement;

	typedef struct SEnhancedTopNSignalSyncRequestElement
	{
		float			measurementThreshold;
		TDataModeArray	dataModes;
		uint8			operationalMode;
		uint32			numIblockTypes;
		eIblockType*	pIblockTypes;		// OPTIONAL - Layer 3, list of I-Block types
		uint32*			pDwellingTime;		// OPTIONAL - Layer 3, dwelling time units of 40 mS 
	} TEnhancedTopNSignalSyncRequestElement;

	typedef struct SEnhancedTopNSignalRefRequestElement
	{
		float			measurementThreshold;
		TSubBandConfig*	pSubBandConfig;			// Optional
		TDataModeArray	dataModes;
		uint8			operationalMode;
	} TEnhancedTopNSignalRefRequestElement;

	typedef struct SEnhancedTopNSignalScanRequest
	{
		TEnhancedTopNSignalRequestElement		eTopNSignalRequest;
		TChannelOrFrequency						channelOrFrequency;
		TEnhancedTopNSignalSyncRequestElement*	pSyncRequest;	// Optional
		TEnhancedTopNSignalRefRequestElement*	pRefRequest;	// Optional
	} TEnhancedTopNSignalScanRequest;

	typedef struct SAntennaPortCarrierRssi
	{
		uint32				antennaPort;
		TFloatSampledValue	carrierRssi;
	} TAntennaPortCarrierRssi;

	typedef struct SIblock		// Layer 3 information block (MIM, SIB1, etc.)
	{
		eIblockType	etype;
		uint32		len;
		uint8*		pData;		// Optional 
	} TIblock;

	typedef struct SEnhancedTopNSignalSyncDataBlock
	{
		uint32				status;
		uint32*				pDetectionRate;		// Optional
		uint16				cellId;
		uint16				uniqueId;
		uint8				cyclicPrefix;		// (0 or 1)
		uint8				numberOfTxAntennaPorts;
		TIntSampledValue*   pTimeOffset;		// Optional
		TFloatSampledValue* pPsch_rq;			// Optional
		TFloatSampledValue* pPsch_rp;			// Optional
		TFloatSampledValue* pSsch_rq;			// Optional
		TFloatSampledValue* pSsch_rp;			// Optional
		TFloatSampledValue* pSch_cinr;			// Optional
		float* pBch_bler;						// Optional Block Error Rate, Range 0 - 1
		TFloatSampledValue* pBch_rp;			// Optional Currently Only with MIB, Subject to change
		TFloatSampledValue* pBch_rq;			// Optional Currently only with MIB, Subject to change
		TFloatSampledValue* pBch_cinr;			// Optional Currently only with MIB, Subject to change
		uint32*				pMibDecodedNumAntennaPorts;	 // Optional
		uint32				numIblocks;			// Number of I-Blocks in list
		TIblock*			pIblockList;		// Optional - List of information blocks
	} TEnhancedTopNSignalSyncDataBlock;

	typedef struct STransmitDiversityBlock
	{
		uint8 ecqi;
		float etput;
	} TTransmitDiversityBlock;

	//Channel Condition values for 3-layer closed loop
	typedef struct SChannelConditionL3
	{
		uint8 ecqi_l3cl1;
		uint8 ecqi_l3cl2;
		uint8 ecqi_l3cl3;
		float eigenRatio1_2;
	} TChannelConditionL3;

	//Channel Condition values for 4-layer closed loop
	typedef struct SChannelConditionL4
	{
		uint8 ecqi_l4cl1;
		uint8 ecqi_l4cl2;
		uint8 ecqi_l4cl3;
		uint8 ecqi_l4cl4;
		float eigenRatio1_3;
	} TChannelConditionL4;

	typedef struct SChannelConditionBlock
	{
		// Estimated Channel Quality Indicators (0 – 15 integer values)
		uint8	ecqi_l1cl;		// single layer closed-loop spatial multiplexing (rank-1 precoding)
		uint8	ecqi_l1ol;		// single layer open-loop spatial multiplexing (Transmit Diversity)  
		uint8	ecqi_l2cl1;		// Layer one of a two-layer closed-loop spatial multiplexing
		uint8	ecqi_l2cl2;		// Layer two of a two-layer closed-loop spatial multiplexing
		uint8	ecqi_l2ol1;		// Layer one of a two-layer open-loop spatial multiplexing
		uint8	ecqi_l2ol2;		// Layer two of a two-layer open-loop spatial multiplexing

		float	channelCondition;	// Channel Condition Number from 0 to 50 db

		// Estimated throughput in Mbps (values range from 0 - 500 Mbps)
		float	etput_l1cl;		// single layer closed-loop spatial multiplexing (rank-1 precoding)
		float	etput_l1ol;		// single layer open-loop spatial multiplexing (Transmit Diversity)
		float	etput_l2cl1;	// Layer one of a two-layer closed-loop spatial multiplexing
		float	etput_l2cl2;	// Layer two of a two-layer closed-loop spatial multiplexing
		float	etput_l2ol1;	// Layer one of a two-layer open-loop spatial multiplexing
		float	etput_l2ol2;	// Layer two of a two-layer open-loop spatial multiplexing

		uint32	numTransDivBlks;
		TTransmitDiversityBlock* pTransDivList;		// Optional

		uint8*	pRank;								// Optional Rank based on wideband throughput, applies to wideband only.
		TChannelConditionL3* pChannelConditionL3;	// Optional Channel Condition values for 3-layer closed loop.
		TChannelConditionL4* pChannelConditionL4;	// Optional Channel Condition values for 4-layer closed loop.
		float*				 pEtput_l2cl;			// Optional etput_l2cl Estimated throughput in Mbps
		float*				 pEtput_l3cl;			// Optional etput_l3cl Estimated throughput in Mbps
		float*				 pEtput_l4cl;			// Optional etput_l4cl Estimated throughput in Mbps
	} TChannelConditionBlock;

	typedef struct SExtendedSBChannelConditionBlock
	{
		// Estimated throughput in Mbps (values range from 0 - 500 Mbps)
		float	etput_l1cl;			// single layer closed-loop spatial multiplexing (rank-1 precoding)
		float	etput_l1ol;			// single layer open-loop spatial multiplexing (Transmit Diversity)
		float	etput_l2cl1;		// Layer one of a two-layer closed-loop spatial multiplexing
		float	etput_l2cl2;		// Layer two of a two-layer closed-loop spatial multiplexing
		float	etput_l2ol1;		// Layer one of a two-layer open-loop spatial multiplexing
		float	etput_l2ol2;		// Layer two of a two-layer open-loop spatial multiplexing

		uint32	numTransDivBlks;
		TTransmitDiversityBlock* pTransDivList;	// Optional (Mx/NGx MIMO only)
	} TExtendedSBChannelConditionBlock;

	typedef struct SSubBandChannelConditionBlock
	{	
		// Estimated Channel Quality Indicators (0 – 15 integer values)
		uint8	ecqi_l1cl;			// single layer closed-loop spatial multiplexing (rank-1 precoding)
		uint8	ecqi_l1ol;			// single layer open-loop spatial multiplexing (Transmit Diversity)  
		uint8	ecqi_l2cl1;			// Layer one of a two-layer closed-loop spatial multiplexing
		uint8	ecqi_l2cl2;			// Layer two of a two-layer closed-loop spatial multiplexing
		uint8	ecqi_l2ol1;			// Layer one of a two-layer open-loop spatial multiplexing
		uint8	ecqi_l2ol2;			// Layer two of a two-layer open-loop spatial multiplexing
		float	channelCondition;	// Channel Condition Number from 0 to 50 db

		TExtendedSBChannelConditionBlock* pExtendedCCBlock;	// Optional (Mx/NGx MIMO only)
	} TSubBandChannelConditionBlock;

	typedef struct SRfPathTimingBlock
	{
		uint32				rfPathIndex;
		TIntSampledValue*	pTimeOffset;	// Optional
		TIntSampledValue*	pDelaySpread;	// Optional
	} TRfPathTimingBlock;

	typedef struct SRfPathDataBlock
	{
		uint32					rfPathIndex;
		TFloatSampledValue*		pRs_rq;		// Optional
		TFloatSampledValue*		pRs_rp;		// Optional
		TFloatSampledValue*		pRs_cinr;	// Optional
	} TRfPathDataBlock;

	typedef struct SSubBandDataBlock
	{
		uint32					subBandIndex;
		TSubBandChannelConditionBlock* pSBChannelCondition;	// Optional
		TFloatSampledValue*		pRs_rq;						// Optional
		TFloatSampledValue*		pRs_rp;						// Optional
		TFloatSampledValue*		pRs_cinr;					// Optional
		uint32					numRfPathDataBlocks;		// zero if pRfPathDataBlocks is null 
		TRfPathDataBlock*		pRfPathDataBlocks;			// Optional
	} TSubBandDataBlock;

	typedef struct SSubBandData
	{
		TSubBandConfig		subBandConfig;
		uint32				numberOfSubBandDataBlocks;
		TSubBandDataBlock*	pSubBandDataBlocks;
	} TSubBandData;

	typedef struct SpecialSubframeConfig
	{
		uint32 specialSubframeConfig;
		uint32 dwPTS;
		uint32 gp;               
		uint32 upPTS;                
		TFloatSampledValue gp_Power;  
	} TSpecialSubframeConfig;

	typedef struct SIQValue
	{
		int16 iValue;
		int16 qValue;
	} TIQValue;

	typedef struct SChannelMatrix
	{
		uint32 numIQValues;			// Num Tx Ant Ports * Num Rx Ant Ports 
		TIQValue* pIQValues;		// List if iq values Tx x Rx (where Tx is X and Rx is Y)
									// Tx0Rx0, Tx1Rx0, Tx2Rx0, Tx3Rx0, Tx0Rx1, Tx1Rx1, Tx2Rx1, Tx3Rx1....
		float noisePower;			// Noise power in dBm
	} TChannelMatrix;

	typedef struct SEnhancedTopNSignalRefDataBlock
	{
		uint32					status;
		uint32*					pDetectionRate;			// Optional
		uint16					cellId;
		uint16					uniqueId;
		uint8					cyclicPrefix;			// (0 or 1)
		uint8					numberOfTxAntennaPorts;
		TIntSampledValue*   	pTimeOffset;			// Optional (All Widebands)
		TFloatSampledValue* 	pRs_cinr;				// Optional (All Widebands)
		TIntSampledValue* 		pDelaySpread;			// Optional (All Widebands)
		TFloatSampledValue* 	pRs_rp;					// Optional (All Widebands)
		TFloatSampledValue* 	pRs_rq;					// Optional (All Widebands)
		TChannelConditionBlock* pChannelCondition;		// Optional (All Widebands)
		uint32					numRfPathTimingBlocks;	// zero if pRfPathTimingBlcks is null
		TRfPathTimingBlock*		pRfPathTimingBlocks;	// Optional
		uint32					numRfPathDataBlocks;	// zero if pRfPathDataBlocks is null
		TRfPathDataBlock*		pRfPathDataBlocks;		// Optional
		TSubBandData*			pSubBandData;			// Optional
		uint8*					pDwPTSSymbol;			// Optional (TD Wideband) Valid values: 0 - 13, 14 - No Power, 15 - Indeterminate or Not used	
		uint8*					pUlDlConfig;			// Optional (TD Wideband) Valid values: 0 - 6, 15 if not detected
		TSpecialSubframeConfig*	pSpecialSubframeConfig;	// Optional (TD Wideband) Special subframe configuration values
		uint32					numChannelMatrixItems;	// Number of TChannelMatrix objects in channelMatrix
		TChannelMatrix*			pChannelMatrix;			// Optional MIMO Channel Matrix
		int32*					pFrequencyOffset;		// Optional Frequency Offset in Hz
	} TEnhancedTopNSignalRefDataBlock;

	typedef struct SEnhancedTopNSignalSyncDataElement
	{
		uint32								status;
		uint32								numberOfDataBlocks;
		TEnhancedTopNSignalSyncDataBlock*	pDataBlocks;
	} TEnhancedTopNSignalSyncDataElement;

	typedef struct SEnhancedTopNSignalRefDataElement
	{
		uint32								status;
		uint32								numberOfDataBlocks;
		TEnhancedTopNSignalRefDataBlock*	pDataBlocks;
	} TEnhancedTopNSignalRefDataElement;

	typedef struct SEnhancedTopNSignalScanResponse
	{
		TChannelOrFrequency					channelOrFrequency;
		uint32								numAntennaPortCarrierRssi;
		TAntennaPortCarrierRssi*			pAntennaPortCarrierRssi;
		TEnhancedTopNSignalSyncDataElement*	pSyncDataBlock;		// Optional
		TEnhancedTopNSignalRefDataElement*	pRefDataBlock;		// Optional
		TFrequencyValue*					pFrequency;			// Optional - Frequency if channelOrFrequency is a channel
	} TEnhancedTopNSignalScanResponse;

	// =========================================================================
	// Top N NB-IoT Signal Types
	// =========================================================================

	typedef struct STopNNBIoTSignalScanRequest
	{
		TProtocolBandChannelOrFrequency	nBIoTChannelOrFrequency;	// NB-IoT Channel or Frequency to scan
		TSingleChannelOrFrequency*		pStandardChannelOrFrequency;// Optional: Channel or frequency of a standard LTE signal for non-standalone operation mode. 
																	// NULL for standalone mode.

		TDataModeArray					dataModes;					// See Product Reference
		uint32							operationMode;				// 0 - standalone, 1 - non-standalone in-band, or 2 - non-standalone guard-band
		uint32							subFramePatternPeriod;		// Subframe pattern period: 0 (auto-detect), 1, or 4

		uint32							numSubFramePatterns;		// Size of subframe pattern in subframe pattern list (subFramePatternPeriod * 10)
		uint32*							pSubFramePatterns;			// Optional: Pointer to array of size 0, 10, or 40. Values are 0 or 1.  
																	// Every 10 values defines a subframe pattern (1 or 4 from subFramePatternPeriod).

		float							carrierRssiThreshold;		// Minimum power threshold to consider for detection

		uint32*							pNumberOfTxAntennaPorts;	// Optioinal: Number of transmit antenna ports 
																	// Dereferenced values: 0 - autodetect, 1, or 2. If pointer is NULL then scanner will auto-detect
		uint32							numberOfSignals;			// Number Of Signals to detect: 1 to 16
		uint32							sortingDataMode;			// Data mode to sort the order of response data blocks (nrs_rq, nrs_rp, etc.)	
		uint32							numIblockTypes;				// number of I-Block types in the IblockTypes list
		eIblockType*					pIblockTypes;				// List of Layer 3 block types to return
		uint32*							pFrequencyOffset;			// Optional: Frequency offset to use when operation mode is 2 (guard-band)
																	// Values are: 0 (Auto detect), 1 (+7.5 kHz offset), 2 (-7.5 kHz offset)
	} TTopNNBIoTSignalScanRequest;

	typedef struct STopNNBIoTSignalDataBlock
	{
		uint32							status;						// Status for this data block
		uint32							cellId;						// Cell ID common to Sync and Reference Signals
		uint32							cyclicPrefix;				// Cyclic prefix detected (0 or 1)
		uint32							numberOfTxAntennaPorts;		// The number of transmit antenna ports detected

		// Reference Signal Values:
		TFloatSampledValue				nrs_rq;						// Narrowband ref signal received quality in dBM
		TFloatSampledValue				nrs_rp;						// Narrowband ref signal received power in dBM						
		TFloatSampledValue				nrs_cinr;					// Narrowband reference signal Carrier to Interference + Noise Ratio in dB
		TIntSampledValue				nrs_timeOffset;				// Narrowband reference signal time offset
		float*							pEstimatedMaxDLThroughput;	// Optional: Estimated Maximum DL throughput

		// RF path data mode values:	
		uint32							numNrsRfPathDataBlocks;		// Number of elements in pNrsRfPathData array
		TRfPathDataBlock*				pNrsRfPathDataBlocks;		// Optional: Array of narrowband reference signal RF path data blocks
																	// Used if datamode 20 (RF Path) is requested.
		// Sync Signal Values:
		TFloatSampledValue				npss_rq;					// Narrowband primary sync signal received quality in dBm
		TFloatSampledValue				npss_rp;					// Narrowband primary sync signal received power in dBm
		TFloatSampledValue				npss_cinr;					// Narrowband primary sync signal Carrier to Interference+Noise Ratio in dB
		TFloatSampledValue				nsss_rq;					// Narrowband secondary sync signal received quality in dBm
		TFloatSampledValue				nsss_rp;					// Narrowband secondary sync signal received power in dBm
		TFloatSampledValue				nsss_cinr;					// Narrowband secondary sync signal Carrier to Interference+Noise Ratio in dB
		TIntSampledValue				nss_timeOffset;				// Narrowband sync signal time offset

		// MIB Decoded data
		uint32*							pMibDecodedNumOfAntennaPorts;	// Optional: MIB Decoded Number of Antenna Ports
		uint32*							pSystemFrameNumber;			// Optional: MIB System Frame Number.  10 ms radio frame number from 0 to 1023

		// Layer 3 values (Optional):
		uint32							numIblocks;					// Number of I-Blocks in list
		TIblock*						pIblockList;				// Optional: List of information blocks

	} TTopNNBIoTSignalDataBlock;

	typedef struct STopNNBIoTSignalScanResponse
	{
		TSingleChannelOrFrequency		channelOrFrequency;			// Channel or Frequency that was scanned
		uint32							numAntennaPortCarrierRssi;	// Number of TAntennaPortCarrierRssi objects in the following list
		TAntennaPortCarrierRssi*		pAntennaPortCarrierRssi;	// List of TAntennaPortCarrierRssi objects, one per
		uint32							numDataBlocks;				// The number of data blocks retuned (1 per detected signal)
		TTopNNBIoTSignalDataBlock*		pDataBlocks;				// Data blocks used for this scan
		uint32							subFramePatternPeriod;		// Subframe pattern period: 1, or 4
		uint32							numSubFramePatterns;		// Size of subframe pattern in subframe pattern list (subFramePatternPeriod * 10)
		uint32*							pSubFramePatterns;			// Pointer to array of size 10, or 40. Values are 0 or 1.  
																	// Every 10 values defines a subframe pattern (1 or 4 subframe patterns will be resturned).
		int32*							pFrequencyOffset;			// Optional: Actual frequency offset (in Hz) used if using operation mode 2 (non-standalone guard-band).
	} TTopNNBIoTSignalScanResponse;

	// =========================================================================
	// QuickTopNSignal Scan
	// =========================================================================
	
	typedef struct SQuickTopNSignalScanRequest
	{
		TProtocolBandChannelOrFrequency channelOrFrequency;			// Protocol, Band, Channel or Frequency to scan
		TDataModeArray					dataModes;					// See Product Reference
		uint32							measurementMode;			// Measurement mode: 0 - regular mode, 1 - express mode
		float							carrierRssiThreshold;		// Carrier RSSI threshold: -20 to -120 dBm.
		uint32							numberOfSignals;			// Number Of Signals: 1 to 16 (8 if T-F RSSI Matrix is on)
		uint32*							pNumberOfTxAntennaPorts;	// Optional: Number of Transmit Antenna Ports: For LAA: 0, 1, 2.  For Standard LTE: 0, 1, 2, 4
																	// If 0 or left out scanner will auto-detect
		uint32*							pCyclicPrefix;				// Optional: For LAA: always 1.  For Standard LTE: 0-autodetect, 1-Normal 15kHz, 2-Extended 15kHz
																	// If 0 or left out scanner will auto-detect
		uint32							sortingDataMode;			// Order in which data blocks are sorted - see Product Reference for details.: 
		uint32							t_f_RSSIMatrixFlag;			// 0 - Time-Frequency RSSI Matrix off, 1 - Time-Frequency RSSI Matrix on
		uint32							subframeDataBlockFlag;		// 0 - Subframe data block off, 1 - Subframe data block on
	} TQuickTopNSignalScanRequest;

	typedef struct STimeFrequencyMatrix
	{
		uint32							timeDimension;				// Size of time dimension (rows)
		uint32							freqDimension;				// Size of frequency dimension (columns)
		float**							pData;						// 2D array of float values for RSSI: data[timeDimension][freqDimension] 
	} TTimeFrequencyMatrix;

	typedef struct SQuickTopNSubframeDataBlock
	{
		uint32							size;						// Regular mode: 10, Express mode: 1							
		byte*							pActiveSubframeBitmap;
		float*							pSubframeRSSI;
	} TQuickTopNSubframeDataBlock;

	typedef struct SQuickTopNSignalDataBlock
	{
		uint32							status;						// Data block status
		uint32							cellId;						// Detected cell ID (Sync and Ref)
		uint32							cyclicPrefix;				// Detected cylic prefix
		uint32							numberOfTxAntennaPorts;		// Detected number of TX antenna ports
		
		// Reference Signal Values:
		TFloatSampledValue				rs_rq;						// Ref signal received qualilty dBm
		TFloatSampledValue				rs_rp;						// Ref signal received power dBm
		TFloatSampledValue				rs_cinr;					// Ref signal carrier to interference + noise ratio dB 
		TIntSampledValue				rs_timeOffset;				// Ref signal time offset
		TIntSampledValue				rs_delaySpread;				// Ref signal delay spread
		
		// RF path data mode values:
		uint32							numRFPathBlocks;			// Number of RF path blocks (same for timeing and data)
		TRfPathTimingBlock*				pRs_rfPathTiming;			// Optional RF path timing blocks
		TRfPathDataBlock*				pRs_rfPathData;				// Optional RF path data blocks
		
		// Sync Signal Values:
		TFloatSampledValue				pss_rq;						// Primary sync signal received qualilty dBm
		TFloatSampledValue				pss_rp;						// Primary sync signal received power dBm
		TFloatSampledValue				pss_cinr;					// Primary sync signal carrier to interference + noise ratio dB 
		TFloatSampledValue				sss_rq;						// Secondary sync signal received qualilty dBm
		TFloatSampledValue				sss_rp;						// Secondary sync signal received power dBm
		TFloatSampledValue				sss_cinr;					// Secondary sync signal carrier to interference + noise ratio dB
		TIntSampledValue				ss_timeOffset;				// Sync signal time offset
	} TQuickTopNSignalDataBlock;

	typedef struct SQuickTopNSignalScanResponse
	{
		TSingleChannelOrFrequency		channelOrFrequency;			// Channel or frequency, Bandwidth is that of strongest PCI
		TAntennaPortCarrierRssi			antennaPortCarrierRssi;		// Antenna Port Carrier Rssi (RX)
		uint32							numDataBlocks;				// Number of data blocks 
		TQuickTopNSignalDataBlock*		pDataBlocks;				// List of data blocks returned
		uint32*							pBestPCI;					// Optional: PCI that Rssi Matrix and Subframe Data Block are based on.
		TTimeFrequencyMatrix*			pT_F_RssiMatrix;			// Optional: Time-Frequency RSSI Matrix
		TQuickTopNSubframeDataBlock*	pSubframeDataBlock;			// Optional: Subframe data
	} TQuickTopNSignalScanResponse;

	// =========================================================================
	// nr TopN Signal Scan
	// =========================================================================
	
	typedef struct SNrTopNSignalScanRequest
	{
		TProtocolBandChannelOrFrequency	channelOrFrequency;			// Channel or frequency
		uint32							numberOfSsBursts;			// Number of SS Bursts
		uint32							mobilityMode;				// Mobility format: 0-high speed train, 1-driving, 2-pedestrian
		uint32							subcarrierSpacing;			// Subcarrier spacing: 0-Autodetect, 1-15 kHz, 2-30 kHz, 3-120 kHz, 4-240 kHz
																	//                     11-15 kHz Polarized, 12-30 kHz polarized
																	//					   13-120 kHz single RF, 14-240 kHz single RF
		TDataModeArray					dataModes;					// See Product Reference
		uint32							numIblockTypes;				// number of I-Block types in the IblockTypes list
		eIblockType*					pIblockTypes;				// List of Layer 3 block types to return
		uint32*							pSsbPeriod;					// Optional: SSB Period. (Default: 20) [0 - Auto detect] [5 - 5 ms period] [10 - 10 ms period] [20 - 20 ms period]
																	//      [40 - 40 ms period] [80 - 80 ms period. Not currently supported.] [160 - 160 ms period. Not currently supported.]
		float*							pAntennaGainRf1;			// Optional: Antenna gain for RF1 (polarized)
		float*							pAntennaGainRf2;			// Optional: Antenna gain for RF2 (polarized)
	} TNrTopNSignalScanRequest;

	typedef struct SNrTopNBeamDataBlock
	{
		uint32							beamIndex;					// SSB Beam Index: (Radio channel < 6 GHz: 0-7, >6 GHz: 0-63)
		uint32							halfFrameNumber;			// Half frame number in which the SSB is transmitted.  (0-1)
		TIntSampledValue				timeOffset;					// Number of samples between SSB Signal time arrival and receiver timing reference (0-307199 in units of Ts)
		TFloatSampledValue				pss_rp;						// Received Power on the PSS (dBm/RE)
		TFloatSampledValue				pss_rq;						// Received Quality on the PSS (dB/RE)
		TFloatSampledValue*				pPss_cinr;					// OPTIONAL: Received Signal to interference and noise ratio on the PSS (dB)
		TFloatSampledValue				sss_rp;						// Received Power on the SSS (dBm/RE)
		TFloatSampledValue				sss_rq;						// Received Quality on the SSS (dB)
		TFloatSampledValue*				pSss_cinr;					// OPTIONAL: Received Signal to interference and noise ratio on the SSS (dB)
		uint32*							pSss_delaySpread;			// OPTIONAL: Number of samples between the first and last tap of the channel estimate from SSS signal (Ts)
		TFloatSampledValue				ss_cinr;					// Received Signal to interference and noise ratio on the PSS and SSS (dB)
		TFloatSampledValue				rspbch_rp;					// Received Power on the DM-RS of the PBCH (dBm/RE)
		TFloatSampledValue				rspbch_rq;					// Received Quality on DM-RS of the PBCH (dB)
		TFloatSampledValue				rspbch_cinr;				// Received Signal to interference and noise ratio on the DM-RS of the PBCH (dB)
		TFloatSampledValue				ssb_rp;						// Received Power on the SSB measured over the PSS, SSS, DM-RS PBCH (dBm/RE)
		TFloatSampledValue				ssb_rq;						// Received Quality on the SSB (dB)
		TFloatSampledValue				ssb_cinr;					// Received Signal to interference and noise ratio on the SSB (dB)
	} TNrTopNBeamDataBlock;

	typedef struct SNrTopNSsBurstDataBlock
	{
		uint32							status;						// Status
		uint32							cellId;						// Cell identity (1-1007)
		TFrequencyValue					channelFrequency;			// Channel frequency in Hz
		uint32							bsRepetitionPeriod;			// Burst set periodicity in ms
		uint32							subcarrierSpacing;			// Subcarrier spacing (in kHz) used to map the SSB resource elements
		uint32							repetitionPattern;			// SSB repetition pattern (ASCII vallues A-E)
		uint32							numBeamDataBlocks;			// Number of Beam Data Blocks
		TNrTopNBeamDataBlock*			pBeamDataBlocks;			// Beam specific data blocks
		// Layer 3 values (Optional):
		uint32							numIblocks;					// Number of I-Blocks in list
		TIblock*						pIblockList;				// Optional: List of information blocks
		uint32*							pNetworkOperationMode;		// Optional: Network Operation Mode [0-SA][1-NSA]
		TFrequencyValue*				pFCarrier;					// Optional: Carrier center frequency in Hz
		uint32*							pCarrierBandwidth;			// Optional: Carrier bandwidth in MHz
	} TNrTopNSsBurstDataBlock;

	typedef struct SNrTopNSignalScanResponse
	{
		uint32							numSsBurstDataBlocks;		// Number of SS Burst data blocks 
		TNrTopNSsBurstDataBlock*		pSsBurstDataBlocks;			// List of SS Burst data blocks returned
		float*							pSsbRssi;					// SSB RSSI
		float*							pSsbRssi2;					// SSB RSSI 2
	} TNrTopNSignalScanResponse;

	// =========================================================================
	// P25 Decode Scan
	// =========================================================================
	
	typedef struct SP25DecodeScanRequest
	{
		uint32							protocol;					// Protocol
		uint32							band;						// Band code
		TFrequency*						frequencies;				// List of frequencies and bandwidths to scan. Bandwidth code 0: 12.5 KHz
		uint32							numberOfFrequencies;		// Number of frequencies
		uint32							deploymentPhase;			// P25 deployment phase (Default: 1) [0 - Autodetect (future)] [1 - Phase I]
		uint32							controlOrTrafficChannel;	// Control or Traffic channel [0 - Autodetect (future)] [1 - Traffic channel] [2 - Control channel]
		uint32							signalClassification;		// Signal classification [0 - Autodetect] [1 - C4FM] [2 - CQPSK]
		TDataModeArray					dataModes;					// Requested data modes [0 - SNR,RSSI,FBER] [1 - NID]
		bool*							pHighSpeed;					// High speed flag
	} TP25DecodeScanRequest;

	typedef struct SP25DecodeScanDataBlock
	{
		TFrequency						frequency;					// Frequency
		TFloatSampledValue				rssi;						// RSSI -150 dBm to -10 dBm
		TFloatSampledValue				snr;						// SNR -10 dB to +50 dB
		float*							pBer;						// Optional: 0-100%
		float*							pFber;						// Optional: 0.00 - 100.00%
		uint64*							pNid;						// Optional: 64 bits
		uint32							controlOrTrafficChannel;	// Control or Traffic Channel [1 - Traffic channel] [2 - Control channel]
		uint32							deploymentPhase;			// P25 Deployment Phase [1 - Phase I] [2 - Phase II] [255 - Unidentified]
		uint32							signalClassification;		// [1 - C4FM] [2 - CQPSK] [3 - HDQPSK] [255 - Unidentified]
		uint32*							pReserved1;					// Optional: Reserved
		uint32*							pReserved2;					// Optional: Reserved
	} TP25DecodeScanDataBlock;

	typedef struct SP25DecodeScanResponse
	{
		uint32							numP25DecodeScanDataBlocks;	// Number of P25 Decode Scan data blocks 
		TP25DecodeScanDataBlock*		pP25DecodeScanDataBlocks;	// List of P25 Decode Scan data blocks returned
	} TP25DecodeScanResponse;

	// =========================================================================
	// DMR Decode Scan
	// =========================================================================
	
	typedef struct SDmrDecodeScanRequest
	{
		uint32							protocol;					// Protocol
		uint32							band;						// Band code
		TFrequency*						frequencies;				// List of frequencies and bandwidths to scan. Bandwidth code 0: 12.5 KHz
		uint32							numberOfFrequencies;		// Number of frequencies
		TDataModeArray					dataModes;					// Requested data modes [0 - SNR,RSSI,FBER] [1 - Color Code (future, requires data mode 0)]
	} TDmrDecodeScanRequest;

	typedef struct SDmrDecodeScanDataBlock
	{
		TFrequency						frequency;					// Frequency
		TFloatSampledValue				rssi;						// RSSI -150 dBm to -10 dBm
		TFloatSampledValue*				pSnr;						// Optional: SNR -10 dB to +50 dB
		float*							pFber;						// Optional: 0.00 - 100.00%
		uint32*							pColorCode;					// Optional: 8 bits
		uint32*							pReserved1;					// Optional: Reserved
		uint32*							pReserved2;					// Optional: Reserved
		uint32*							pCSysCode;					// Optional: cSysCode
		uint32*							pCsbko;						// Optional: CSBKO
	} TDmrDecodeScanDataBlock;

	typedef struct SDmrDecodeScanResponse
	{
		uint32							numDmrDecodeScanDataBlocks;	// Number of DMR Decode Scan data blocks 
		TDmrDecodeScanDataBlock*		pDmrDecodeScanDataBlocks;	// List of DMR Decode Scan data blocks returned
	} TDmrDecodeScanResponse;

	// =========================================================================
	// TETRA Decode Scan
	// =========================================================================
	
	typedef struct STetraDecodeScanRequest
	{
		uint32							protocol;					// Protocol
		uint32							band;						// Band code
		TFrequency*						frequencies;				// List of frequencies and bandwidths to scan. Bandwidth code 0: 12.5 KHz
		uint32							numberOfFrequencies;		// Number of frequencies
		TDataModeArray					dataModes;					// Requested data modes [0 - SNR,RSSI,FBER] [1 - Color Code (future, requires data mode 0)]
	} TTetraDecodeScanRequest;

	typedef struct STetraDecodeScanDataBlock
	{
		TFrequency						frequency;					// Frequency
		TFloatSampledValue				rssi;						// RSSI -150 dBm to -10 dBm
		TFloatSampledValue*				pSnr;						// Optional: SNR -10 dB to +50 dB
		float*							pFber;						// Optional: 0.00 - 100.00%
		uint32*							pColorCode;					// Optional 32 bits [Bits 30-24 Color Code][Bits 23-14 MCC] [Bits 13-0 MNC]
		uint32*							pReserved1;					// Optional: Reserved
		uint32*							pReserved2;					// Optional: Reserved
	} TTetraDecodeScanDataBlock;

	typedef struct STetraDecodeScanResponse
	{
		uint32							numTetraDecodeScanDataBlocks;	// Number of TETRA Decode Scan data blocks 
		TTetraDecodeScanDataBlock*		pTetraDecodeScanDataBlocks;	// List of TETRA Decode Scan data blocks returned
	} TTetraDecodeScanResponse;

	// =========================================================================
	// P25 UL Decode
	// =========================================================================
	
	typedef struct SP25ULDecodeRequest
	{
		uint32							protocol;					// Protocol
		uint32							band;						// Band code
		TFrequency*						frequencies;				// List of frequencies and bandwidths to scan. Bandwidth code 0: 12.5 KHz
		uint32							numberOfFrequencies;		// Number of frequencies
		uint32							deploymentPhase;			// P25 deployment phase (Default: 1) [0 - Autodetect (future)] [1 - Phase I][2 - Phase II]
		uint32							signalClassification;		// Signal classification [0 - Autodetect] [1 - C4FM] [2 - CQPSK] [3 - HCPM]
		TDataModeArray					dataModes;					// Requested data modes [0 - SNR,RSSI,FBER] [1 - NID, Unscrambled Mobile ID (requires data mode 0)]
																	//                      [2 - Scrambled Mobile ID (requires data mode 0)]
		uint32*							pWacn;						// Optional: WACN (20 bits) for Phase 2 Decode
		uint16*							pSystemId;					// Optional: System ID (12 bits) for Phase 2 Decode
		uint16*							pColorCode;					// Optional: Color Code (12 bits) for Phase 2 Decode
	} TP25ULDecodeRequest;

	typedef struct SP25ULDecodeDataBlock
	{
		TFrequency						frequency;					// Frequency
		TFloatSampledValue				rssi;						// RSSI -150 dBm to -10 dBm
		TFloatSampledValue*				pSnr;						// Optional SNR -10 dB to +50 dB
		float*							pFber;						// Optional: 0.00 - 100.00%
		uint64*							pNid;						// Optional: 64 bits
		uint32*							pMobileId;					// Optional: 24 bits
		uint32							deploymentPhase;			// P25 Deployment Phase [1 - Phase I] [2 - Phase II] [255 - Unidentified]
		uint32							signalClassification;		// [1 - C4FM] [2 - CQPSK] [3 - HCPM] [255 - Unidentified]
		uint32*							pReserved1;					// Optional: Reserved
		uint32*							pReserved2;					// Optional: Reserved
		uint8*							pVch;						// Optional: VCH [0-VCH0, 1-VCH1]
		uint8*							pDuid;						// Optional: DUID (8 bits)
		uint8*							pOpcode;					// Optional: Opcode (8 bits)
		uint8*							pB1B2;						// Optional: B1B2 (8 bits)
		uint8*							pMco;						// Optional: MCO (8 bits)
		int32*							pFrequencyOffset;			// Optional: Frequency Offset in Hz
	} TP25ULDecodeDataBlock;

	typedef struct SP25ULDecodeResponse
	{
		uint32						numP25ULDecodeDataBlocks;	// Number of P25 UL Decode data blocks 
		TP25ULDecodeDataBlock*		pP25ULDecodeDataBlocks;		// List of P25 UL Decode data blocks returned
	} TP25ULDecodeResponse;

	// =========================================================================
	// P25 UL Control Decode
	// =========================================================================
	
	typedef struct SP25ULControlDecodeRequest
	{
		uint32							protocol;					// Protocol
		uint32							band;						// Band code
		TFrequency*						frequencies;				// List of frequencies and bandwidths to scan. Bandwidth code 0: 12.5 KHz
		uint32							numberOfFrequencies;		// Number of frequencies
		TDataModeArray					dataModes;					// Requested data modes [0 - SNR,RSSI,FBER] [1 - BER, FER, NID (requires data mode 0)]
		TDateTime						systemTimeStamp;			// Current system time
	} TP25ULControlDecodeRequest;

	typedef struct SP25ULControlDecodeFrequencyDataBlock
	{
		uint32							timeOffset;					// Time offset in milliseconds of collected sample
		TFloatSampledValue				rssi;						// RSSI -150 dBm to -10 dBm
		TFloatSampledValue*				pSnr;						// Optional SNR -10 dB to +50 dB
		float*							pFber;						// Optional: 0.00 - 100.00%
		uint64*							pNid;						// Optional: 64 bits
		uint32*							pMobileId;					// Optional: 24 bits
		uint8*							pDuid;						// Optional: DUID (8 bits)
		TDateTime*						pCalculatedTimeStamp;		// Optional: Calculated time stamp based on systemTimeStamp
		uint32*							pReserved1;					// Optional: Reserved
		uint32*							pReserved2;					// Optional: Reserved
		int32*							pFrequencyOffset;			// Optional: Frequency Offset in Hz
	} TP25ULControlDecodeFrequencyDataBlock;

	typedef struct SP25ULControlDecodeDataBlock
	{
		TFrequency								frequency;									// Frequency
		uint32									numP25ULControlDecodeFrequencyDataBlocks;	// Number of P25 UL Control Decode Frequency data blocks 
		TP25ULControlDecodeFrequencyDataBlock*	pP25ULControlDecodeFrequencyDataBlocks;		// List of P25 UL Control Decode Frequency data blocks returned
	} TP25ULControlDecodeDataBlock;

	typedef struct SP25ULControlDecodeResponse
	{
		TDateTime						systemTimeStamp;					// System time stamp from request
		uint32							numP25ULControlDecodeDataBlocks;	// Number of P25 UL Control Decode data blocks 
		TP25ULControlDecodeDataBlock*	pP25ULControlDecodeDataBlocks;		// List of P25 UL Control Decode data blocks returned
	} TP25ULControlDecodeResponse;

	// =========================================================================
	// P25 DL Active Scan List
	// =========================================================================
	
	typedef struct SP25DLActiveScanListRequest
	{
		uint32							protocol;					// Protocol
		uint32							band;						// Band code
		TFrequency*						frequencies;				// List of frequencies and bandwidths to scan. Bandwidth code 0: 12.5 KHz
		uint32							numberOfFrequencies;		// Number of frequencies
		uint32							deploymentPhase;			// P25 deployment phase [0 - Autodetect][1 - Phase I][2 - Phase II][100 - Phase I - 1011 Hz tone]
																	//                      [101 - Phase I - 511 ITU-T 0.153][102 - Phase II - STD OB 1031]
		uint32							controlOrTrafficChannel;	// Control or Traffic channel [0 - Autodetect] [1 - Traffic channel] [2 - Control channel]
		uint32							signalClassification;		// Signal classification [0 - Autodetect] [1 - C4FM] [2 - CQPSK]
		TDataModeArray					dataModes;					// Requested data modes [0 - SNR,RSSI,FBER] [1 - NID]
		float							threshold;					// Threshold to be used to detect active channels
	} TP25DLActiveScanListRequest;

	typedef struct SP25DLActiveScanListDataBlock
	{
		TFrequency						frequency;					// Frequency
		TFloatSampledValue				rssi;						// RSSI -150 dBm to -10 dBm
		TFloatSampledValue*				pSnr;						// Optional SNR -10 dB to +50 dB
		float*							pBer;						// Optional: 0-100%
		float*							pFber;						// Optional: 0.00 - 100.00%
		uint64*							pNid;						// Optional: 64 bits
		uint32							controlOrTrafficChannel;	// Control or Traffic Channel [1 - Traffic channel] [2 - Control channel]
		uint32							deploymentPhase;			// P25 Deployment Phase [1 - Phase I] [2 - Phase II] [255 - Unidentified]
		uint32							signalClassification;		// [1 - C4FM] [2 - CQPSK] [3 - HDQPSK] [255 - Unidentified]
		uint32*							pReserved1;					// Optional: Reserved
		uint32*							pReserved2;					// Optional: Reserved
	} TP25DLActiveScanListDataBlock;

	typedef struct SP25DLActiveScanListResponse
	{
		uint32							numP25DLActiveScanListDataBlocks;	// Number of P25 Decode Scan data blocks 
		TP25DLActiveScanListDataBlock*	pP25DLActiveScanListDataBlocks;		// List of P25 Decode Scan data blocks returned
	} TP25DLActiveScanListResponse;

	// =========================================================================
	// DMR DL Active Scan List
	// =========================================================================
	
	typedef struct SDmrDLActiveScanListRequest
	{
		uint32							protocol;					// Protocol
		uint32							band;						// Band code
		TFrequency*						frequencies;				// List of frequencies and bandwidths to scan. Bandwidth code 0: 12.5 KHz
		uint32							numberOfFrequencies;		// Number of frequencies
		TDataModeArray					dataModes;					// Requested data modes [0 - SNR,RSSI,FBER] [1 - Color Code (future, requires data mode 0)]
		float							threshold;					// Threshold to be used to detect active channels
	} TDmrDLActiveScanListRequest;

	typedef struct SDmrDLActiveScanListDataBlock
	{
		TFrequency						frequency;					// Frequency
		TFloatSampledValue				rssi;						// RSSI -150 dBm to -10 dBm
		TFloatSampledValue*				pSnr;						// Optional: SNR -10 dB to +50 dB
		float*							pFber;						// Optional: 0.00 - 100.00%
		uint32*							pColorCode;					// Optional: 8 bits
		uint32*							pReserved1;					// Optional: Reserved
		uint32*							pReserved2;					// Optional: Reserved
		uint32*							pCSysCode;					// Optional: cSysCode
		uint32*							pCsbko;						// Optional: CSBKO
	} TDmrDLActiveScanListDataBlock;

	typedef struct SDmrDLActiveScanListResponse
	{
		uint32							numDmrDLActiveScanListDataBlocks;	// Number of DMR Decode Scan data blocks 
		TDmrDLActiveScanListDataBlock*	pDmrDLActiveScanListDataBlocks;		// List of DMR Decode Scan data blocks returned
	} TDmrDLActiveScanListResponse;

	// =========================================================================
	// TETRA DL Active Scan List
	// =========================================================================
	
	typedef struct STetraDLActiveScanListRequest
	{
		uint32							protocol;					// Protocol
		uint32							band;						// Band code
		TFrequency*						frequencies;				// List of frequencies and bandwidths to scan. Bandwidth code 0: 12.5 KHz
		uint32							numberOfFrequencies;		// Number of frequencies
		TDataModeArray					dataModes;					// Requested data modes [0 - SNR,RSSI,FBER] [1 - Color Code (future, requires data mode 0)]
		float							threshold;					// Threshold to be used to detect active channels
	} TTetraDLActiveScanListRequest;

	typedef struct STetraDLActiveScanListDataBlock
	{
		TFrequency						frequency;					// Frequency
		TFloatSampledValue				rssi;						// RSSI -150 dBm to -10 dBm
		TFloatSampledValue*				pSnr;						// Optional: SNR -10 dB to +50 dB
		float*							pFber;						// Optional: 0.00 - 100.00%
		uint32*							pColorCode;					// Optional 32 bits [Bits 30-24 Color Code][Bits 23-14 MCC] [Bits 13-0 MNC]
		uint32*							pReserved1;					// Optional: Reserved
		uint32*							pReserved2;					// Optional: Reserved
	} TTetraDLActiveScanListDataBlock;

	typedef struct STetraDLActiveScanListResponse
	{
		uint32								numTetraDLActiveScanListDataBlocks;	// Number of TETRA Decode Scan data blocks 
		TTetraDLActiveScanListDataBlock*	pTetraDLActiveScanListDataBlocks;	// List of TETRA Decode Scan data blocks returned
	} TTetraDLActiveScanListResponse;

	// =========================================================================
	// Analog FM Scan
	// =========================================================================
	
	typedef struct SAnalogFmScanFrequency
	{
		TFrequencyValue					frequency;					// Frequency
		uint32							bandwidth;					// Bandwidth [0-NB, 1-WB]
		uint32							squelchType;				// Squelch Type [0-PL, 1-DPL, 2-CSQ]
	} TAnalogFmScanFrequency;

	typedef struct SAnalogFmScanRequest
	{
		uint32							protocol;					// Protocol
		uint32							band;						// Band code
		TAnalogFmScanFrequency*			frequencies;				// List of frequencies to scan
		uint32							numberOfFrequencies;		// Number of frequencies
		TDataModeArray					dataModes;					// Requested data modes [0 - SINR,RSSI][1 - SINR, RSSI, PL/DPL/CSQ]
	} TAnalogFmScanRequest;

	typedef struct SAnalogFmScanDataBlock
	{
		TFrequencyValue					frequency;					// Frequency
		TFloatSampledValue				rssi;						// RSSI -150 dBm to -10 dBm
		TFloatSampledValue				sinr;						// SNR -10 dB to +50 dB
		uint32*							pPlCode;					// Optional: PL Code (* 10)
		uint32*							pDplCode;					// Optional: DPL Code (3 digit octal)
		uint32*							pDpliCode;					// Optional: Inverted DPL Code (3 digit octal)
		uint32*							pReserved1;					// Optional: Reserved, decimal
		uint32*							pReserved2;					// Optional: Reserved, hexadecimal
	} TAnalogFmScanDataBlock;

	typedef struct SAnalogFmScanResponse
	{
		uint32							numAnalogFmScanDataBlocks;	// Number of Analog FM Scan data blocks 
		TAnalogFmScanDataBlock*			pAnalogFmScanDataBlocks;	// List of Analog FM Scan data blocks returned
	} TAnalogFmScanResponse;

	// =========================================================================
	// PC5 Decode Scan
	// =========================================================================

	enum ESubframeConfig
	{
		eSubframeConfig_bs10_r14,
		eSubframeConfig_bs16_r14,
		eSubframeConfig_bs20_r14,
		eSubframeConfig_bs30_r14,
		eSubframeConfig_bs40_r14,
		eSubframeConfig_bs50_r14,
		eSubframeConfig_bs60_r14,
		eSubframeConfig_bs100_r14,
	};

	typedef struct SSLCommResourcePoolV2XRequestBlock
	{
		uint32								resourcePoolIndex;			// Resource Pool Index (0-999)
		uint32 								resourcePoolType;			// Resource Pool Type [0 - TxPoolNormalCommon] [1 - p2xTxPool] [2 - TxPoolExceptional] [3 - RxPool]
		ESubframeConfig						subframeConfig;				// Subframe configuration
		byte								subframeBitmapSL[13];		// Storage bytes for Subframe Bitmap
		bool								adjacencyPSCCH_PSSCH;		// Adjacency PSCCH-PSSCH flag
		uint32								sizeOfSubchannel;			// Size of subchannel (4, 5, 6, 8, 9, 10, 12, 15, 16, 18, 20, 25, 30, 48, 50, 72, 75, 96, 100)
		uint32								numOfSubchannel;			// Number of subchannel (1, 3, 5, 8, 10, 15, 20)
		uint32								startRBSubchannel;			// Start RB Subchannel (0-99).
		uint32*								pStartRBPSCCHPool;			// OPTIONAL Start RB PSCCH Pool (0-99). Only applies to nonadjacent PSCCH-PSSCH
	} TSLCommResourcePoolV2XRequestBlock;

	typedef struct SPC5DecodeScanRequest
	{
		TProtocolBandChannelOrFrequency		channelOrFrequency;			// Protocol, band, and Channel or frequency to scan
		uint32								syncPriority;				// Sync priority.  Default: gnss.  gnss uses GPS for time sync reference. [0 - GNSS][1 - ENB]
		uint32*								pOffsetDFN;					// OPTIONAL DFN timing offset in .001 ms increments (0-1000). Default: 0
																		// Indicates the timing offset for the UE to determine DFN timing when GNSS is used for timing reference.
		uint32								tddConfigSL;				// TDD Config SL. TDD Config SL. Default: 0 (none) FDD. Defines the structure of the subframe whether it is UL , DL or special subframe.
																		// [0 - none] [1 - sa0] [2 - sa1] [3 - sa2] [4 - sa3] [5 - sa4] [6 - sa5] [7 - sa6]
		uint32*								pSLOffsetIndicatorSync;		// OPTIONAL SL Offset Indicator Sync (0 to 159).  Default: not present (no SLSS).
																		// The timeoffset of PSSCH and SSSCH and MIB signal within a 160 ms period.
		bool								pscchAutoDetect;			// PSCCH Auto Detect. If TRUE the scanner ignores the RP input and search for all valid PSCCH and reports the KPI plus the SCI1.
		uint32								numSLCommResourcePoolBlocks;// Number of SLCommResourcePoolBlocks 
		TSLCommResourcePoolV2XRequestBlock*	pSLCommResourcePoolV2XList;	// List of Comm Resource Pool blocks
	} TPC5DecodeScanRequest;

	typedef struct SSCIFormat1
	{
		TBitString							payload;					// Payload (8 hex values)
		TBitString							priority;					// Priority (3 bits)
		TBitString							resourceReservation;		// Resource Reservation (4 bits)
		TBitString							frequencyResourceLocation;	// Frequency Resource Location
		TBitString							timeGap;					// Time Gap (4 bits)
		TBitString							mcs;						// MCS (5 bits)
		TBitString							retransmissionIndex;		// Retransmission Index (1 bit)
		TBitString*							pTransmissionFormat;		// OPTIONAL Transmission Format (1 bit)
	} TSCIFormat1;

	typedef struct SV2XSubchannelBlock
	{
		TDateTime							uTCTimeStamp;				// UTC location of this subchannel
		uint32								subchannelIndexNumber;		// SCH index inside this RP
		uint32								directFrameNumber;			// Direct Frame Number (0-1023)
		uint32								directSubframeNumber;		// Direct Subframe Number (0-9)
		TFloatSampledValue					sRssi;						// Sidelink RSSI
		TFloatSampledValue					pscch_rsrp;					// PSCCH RS-RP
		TFloatSampledValue					pscch_cinr;					// PSCCH CINR
		uint32								pscchRBStart;				// PSCCH Resource Block Start
		uint32								pscchRBEnd;					// PSCCH Resource Block End
		bool								pscchDecodedSuccess;		// PSCCH Decoding Successful
		TSCIFormat1*						ppscchPayload;				// OPTIONAL PSCCH Payload
		TFloatSampledValue*					ppssch_rsrp;				// OPTIONAL PSSCH RS-RP
		TFloatSampledValue*					ppssch_cinr;				// OPTIONAL PSSCH CINR
		uint32*								ppsschRBStart;				// OPTIONAL PSSCH Resource Block Start
		uint32*								ppsschRBEnd;				// OPTIONAL PSSCH Resource Block End
		bool*								ppsschDecodedSuccess;		// OPTIONAL PSSCH Decoding Successful
		uint32								psschPayloadSize;			// Size of PSSCH payload
		byte*								ppsschPayload;				// OPTIONAL PSSCH Payload
	} TV2XSubchannelBlock;

	typedef struct SSLCommResourcePoolV2XResultBlock
	{
		uint32								resourcePoolIndex;			// Resource Pool Index
		uint32 								resourcePoolType;			// Resource Pool Type
		float								pscch_cbr;					// PSCCH Channel Busy Ratio (0-100%) w/2 decimal places
		float								pssch_cbr;					// PSSCH Channel Busy Ratio (0-100%) w/2 decimal places
		TFloatSampledValue					rssi;						// Average power of all detected PSCCH and PSSCH
		TFloatSampledValue					rssiMax;					// Maximum power of all detected PSCCH and PSSCH
		TFloatSampledValue					rssiMin;					// Minimum power of all detected PSCCH and PSSCH
		TFloatSampledValue					rssiGT;						// Guard time (symbol 13) power of all detected PSCCH and PSSCH
		uint32								numOfV2XSubchannelBlocks;	// Number of V2X subchannel blocks
		TV2XSubchannelBlock*				pV2XSubchannelBlocks;		// V2X Subchannel blocks
	} TSLCommResourcePoolV2XResultBlock;

	typedef struct SPC5DecodeScanResponse
	{
		uint32								offsetDFN;								// DFN timing offset in .001 ms increments (0-1000)
		uint32								numSLCommResourcePoolV2XResultBlocks;	// Number of SL Comm Resource Pool blocks 
		TSLCommResourcePoolV2XResultBlock*	pSLCommResourcePoolV2XResultBlocks;		// List of SL Comm Resource Pool blocks returned
	} TPC5DecodeScanResponse;

	// =========================================================================
	// TopNeMBMSSignal Scan
	// =========================================================================

	typedef struct STopNeMBMSSignalRequest
	{
		uint8*					pNumberOfAreaIds;		// Optional
		uint8*					pNumberOfCellIds;		// Optional
		TDataModeArray			dataModes;				// 1 - multicast, 2 - unicast, 4 - Layer 3 
		uint8					operationalMode;		// 0 - mixed, 1 - dedicated
		TChannelOrFrequency		channelOrFrequency;
		float					carrierRssiThreshold;	// dbM
		uint8*					pNumberOfTxAntennaPorts;// Optional
		uint8*					pNumberOfRxAntennaPorts;// Optional
		uint8*					pMulticastCyclicPrefix;	// Optional
		uint8*					pUnicastCyclicPrefix;	// Optional
		uint32					numIblockTypes;			// number of I-Block types in the IblockTypes list
		eIblockType*			pIblockTypes;			// Optional - Layer 3, list of I-Block types
	} TTopNeMBMSSignalScanRequest;

	typedef struct SSignalDataBlock
	{
		TIntSampledValue		timeOffset;
		TFloatSampledValue		rssi;
		TFloatSampledValue		rp;
		TFloatSampledValue		rq;
		TFloatSampledValue		cinr;
		TIntSampledValue		delaySpread;
	} TSignalDataBlock;

	typedef struct SSubframeDataBlock
	{
		uint8 subframeId;
		TSignalDataBlock multicastRefSignalDataBlock;
	} TSubframeDataBlock;

	enum ESubframeConfigType
	{
		eSubframeConfig_oneFrame	= 1,
		eSubframeConfig_fourFrames	= 2,
	};

	enum ERadioFrameAllocationPeriod
	{
		eAllocPeriod1	= 1,
		eAllocPeriod2	= 2,
		eAllocPeriod4	= 4,
		eAllocPeriod8	= 8,
		eAllocPeriod16	= 16,
		eAllocPeriod32	= 32
	};

	typedef struct SSubframeConfiguration
	{
		ERadioFrameAllocationPeriod	radioFrameAllocationPeriod;
		uint8						radioFrameAllocationOffset;
		ESubframeConfigType			type;
		TBitString					subframeAllocation;			
	} TSubframeConfiguration;

	typedef struct SMulticastDataBlock
	{
		int						status;
		uint8					areaId;
		uint32					uniqueClusterId;
		uint8					cyclicPrefix;
		uint8					radioFrameNumber;
		TSubframeConfiguration*	pMulticastConfig;		// Optional
		uint32					numMulticastSubframes;
		TSubframeDataBlock*		pMulticastSubframeDataList;
	} TMulticastDataBlock;

	typedef struct SMulticastDataElement
	{
		int						status;
		uint32					numMulticastDataBlocks;
		TMulticastDataBlock*	pDataBlocks;
	} TMulticastDataElement;

	typedef struct SUnicastDataBlock
	{
		int					status;
		uint32				cellId;
		uint32				uniqueClusterId;
		uint8				numberOfTxAntennaPorts;
		uint8				cyclicPrefix;
		TSignalDataBlock	cellSpecificRefSignalData;		// Reference Signal Data for this cellId
		TSignalDataBlock	pSyncSignalData;				// Primary Sync Signal Data
		TSignalDataBlock	sSyncSignalData;				// Secondary Sync Signal Data
		TSignalDataBlock*	pBchSignalData;					// Optional
		float*				pBch_bler;						// Optional Block Error Rate, Range 0 - 1
		uint8*				pMibDecodedNumOfAntennaPorts;	// Optional
		uint32				numIblocks;						// Number of I-Blocks in list
		TIblock*			pIblockList;					// Optional - List of information blocks
		int*				pInternalPCTEL;					// Optional
	} TUnicastDataBlock;

	typedef struct SUnicastDataElement
	{
		int status;
		uint32 numUnicastDataBlocks;
		TUnicastDataBlock* pDataBlocks;
	} TUnicastDataElement;

	typedef struct STopNeMBMSSignalChannelBlock
	{
		TSingleChannelOrFrequency	channelOrFrequency;
		uint32						numAntennaPortCarrierRssi;
		TAntennaPortCarrierRssi*	pAntennaPortCarrierRssi;
		TMulticastDataElement*		pMulticastDataElement;	// Optional
		TUnicastDataElement*		pUnicastDataElement;	// Optional
	} TTopNeMBMSSignalChannelBlock;

	typedef struct STopNeMBMSSignalResponse
	{
		uint32							numChannelBlocks;
		TTopNeMBMSSignalChannelBlock*	pChannelBlocks;
	} TTopNeMBMSSignalScanResponse;

	// =========================================================================
	// Blind Scan
	// =========================================================================

	typedef struct SThreshold
	{
		uint32 type;	// Rssi - 0, PN - 1, Measurment - 2 (for Ex only Rssi allowed)
						// Start Frequency(MHz) - 3, End Frequency(MHz) - 4 (Exflex/IBflex)
		float value;
	} TThreshold;

	// Blind Scan Request
	typedef struct SBlindScanRequest
	{
		uint32  searchMode; // 0 - L3 Transport Block, 1 - High Speed, 2 - High Dynamic
		uint32  protocol;
		uint32  band;
		TDataModeArray  dataModes;
		uint32  numberOfPilots;	// Number of ID's (pilots, cell Ids, color codes)
		uint32  channelizationMode;
		uint32	channelStyle;
		uint32  dwellingTime;
		uint32  numberOfThresholds;
		TThreshold*  pThresholds;
	} TBlindScanRequest;

	typedef struct SLteBlindData
	{
		uint32 cellStatus;			// Data Block Status - if bad, then data is invalid
		uint32 cellId;
		uint32 uniqueId;

		float rs_rp;				// RS RP value
		float rs_rq;				// RS RQ value
		float rs_cinr;				// RS CINR value
		int32 rs_TimeOffset;		// Time Offset value
		int32 rs_DelaySpread;		// Delay Spread value

		uint32 cyclicPrefix;		// cyclic prefix (0 or 1)
		uint32 numberOfTxAntennas;	// number of Transmit Antennas detected 

		// Next two fields only reported by EXflex Blind Scan if protocol is TD-LTE
		// Otherwise they are set to zero and have no meaning.
		uint8	dwPTSSymbol;		// Valid values: 0 - 13, 14 - No Power, 15 - Indeterminant or Not used	
		uint8	ulDlConfig;			// Valid values: 0 - 6, 15 if not detected
	} TLteBlindData;

	typedef struct SGsmBlindData
	{
		uint32 ccStatus;			// Data Block Status - if bad, then data is invalid
		uint32 colorCode;
		float* pCToI;				// OPTIONAL - C TO I Ratio
		uint32* pHrToA;				// OPTIONAL - High Resolution Time of Arrival
	} TGsmBlindData;

	// EX Blind Scan Data Response
	typedef struct SBlindScanDataResponse
	{
		uint32 band;
		uint32 protocol;
		TChannel channel;					// The channel discovered

		TFloatSampledValue io;				// Io is wide-band channel power.
		uint32 dataCollectionStatus;		// Status during the collection

		uint32 numDataBlocks;				// How data blocks in this response, applies to next three pointers

		// Only one of the next three will 
		// apply depending on protocol 
		// otherwise null
		TTopNPilotBchDataBlock* pDataBlock; // WCDMA/CDMA/EV-DO/TDSCDMA scan data block
		TLteBlindData* pLteDataBlock;		// GSM scan data block
		TGsmBlindData* pGsmDataBlock;		// LTE/TD-LTE scan data block

		bool lastFrame;						// Last data response per channel.
		bool lastSequence;					// Last response per band sweep with  data elements
		bool lastResponse;					// Last response, Used only with Scheduler set to 1 (Not Auto Mode, Imm or Manual)											
		bool controlFlag;					// Last response per band sweep with no data elements

	} TBlindScanDataResponse;

	// =========================================================================
	// Power Analysis Scan Structures
	// =========================================================================

	typedef struct SDetailedFramePowerElement
	{
		uint32 ulDlConfiguration;
		uint32 specialSubframeConfig;
		uint32 ulCPType;
		uint32 dlCPType;
	} TDetailedFramePowerElement;

	typedef struct SPowerAnalysisElement
	{
		uint32		dataMode;			// Which measurement analysis of frequency time region will be based on
		// Valid value:
		// 0-Reserved for User Settable Time and Frequency Range, Unit, Offset parameters [FUTURE ENHANCEMENT]
		// 1-Resource Block analysis within Channel Measurement Bandwidth in frequency and Frame in time
		// 2-Time Slot analysis within Channel Measurement Bandwidth in frequency and Frame in time
		// 3-Used for symbol measurement 
		// 4-Used for Time Slot with DwPTS, Guard Period, and UpPTS
		// 14-Time Slot analysis + Subframe and Frame values.

		// The following values are only used for data mode 3 (symbol), and should be set to 0
		// for other data modes.  
		// For data mode 3, frequencyResolution and timeOffset are used, but the rest should be set to 0.
		uint32						timeRange;				// Req - optional Value depends on dataMode
		uint32						timeResolution;			// Req - optional Value depends on dataMode
		uint32						timeOffset;				// Req - optional Value depends on dataMode	
		uint32						frequencyRange;			// Req - optional Value depends on dataMode	
		uint32						frequencyResolution;	// Req - optional Value depends on dataMode		 
		uint32						frequencyOffset;		// Req - optional Value depends on dataMode
		TDetailedFramePowerElement* pDetailedFramePowerElem;// Optional - used for data mode 4
	} TPowerAnalysisElement;

	typedef struct SLTEPowerAnalysisScanRequest
	{
		TChannelList	channel;	// Only single channel used for now.
		TPowerAnalysisElement		powerAnalysisElem;
	} TPowerAnalysisScanRequest;

	typedef struct SPowerAnalysisScanResponse
	{
		uint32					status;
		TFrequency				startingFrequency;
		TPowerAnalysisElement	powerAnalysisElem;
		uint32					dataBlockStatus;
		uint32					numDataPoints;
		TFloatSampledValue*		pDataPoints;
		uint32*					pCellId;			// Optional
		int32*					pCellTimeOffset;	// Optional
		uint32					numSubframes;		// Zero unless dataMode == 14
		TFloatSampledValue*		pSubframePowerList;	// Optional - List of subframe power values (NULL unless dataMode == 14)
		TFloatSampledValue*		pFramePower;		// Optional - Frame power (NULL unless dataMode == 14)
	} TPowerAnalysisScanResponse;

	// =========================================================================
	// Mx Blind Scan structures
	// =========================================================================

	typedef struct SBandParameters
	{
		uint32 band;				// Band Code
		uint32* pChannelization;	// OPTIONAL Channelization Mode
		uint32* pChannelStyle;		// OPTIONAL ChannelStyle Code
	} TBandParameters;

	typedef struct SMxBlindScanRequestElement
	{
		uint32 protocol;
		uint32 numberOfIds;			// number of pilots, cellids, colorcodes to scan for
		uint32 numberOfThresholds;
		TThreshold* pThresholds;	// OPTIONAL: Threshold type and value.
		uint32* pAcquisitionPeriod;	// OPTIONAL: Aquisition period in minutes
		uint32 numberOfBands;		// Number of bands in  bandList, if not present this is 0
		TBandParameters *pBandList;	// OPTIONAL: List of TBandParameters
		uint32 numberOfDataModes;	// Number of DataModes for this protocol to scan for (0 if not used)
		uint32* pDataModes;			// OPTIONAL: list of protocol specific datamodes to return
		uint32* pResponseMode;		// OPTIONAL: 0 - return channel(s), 1 - return frequencies
		bool* pMobileMeasurement;	// OPTIONAL: If true use mobile measurement (requires Mobile Blind Scan Option)
									// Default is NULL.
		uint32* pMeasurementMode;	// OPTIONAL: If present, this value take on the following meanings:
									// 0 - High Speed
									// 1 - High Dynamic (slower)
									// 2 - Fast Speed with Extended Detection (LTE/TDLTE only) 
									// Default is NULL.
		uint32* pNbiotMode;			// OPTIONAL: If present,  this value determines the search mode for NB-IoT Blind Scan search.
									//           If the user knows the type of network in advance, they can use this input to accelerate the search.
									//			 Otherwise the scanner will search all the possible network configurations.
									// These are following meanings for what search algorithm to use:
									// 0 - All
									// 1 - Standalone search
									// 2 - Non-Standalone search
		uint32* pSubcarrierSpacing;	// OPTIONAL: If present,  this value determines the subcarrier spacing for nr Top N Blind Scan search.
									// These are following meanings for what search algorithm to use:
									// 0 - Autodetect
									// 1 - 15 kHz
									// 2 - 30 kHz
									// 3 - 120 kHz
									// 4 - 240 kHz
		TSingleChannelOrFrequency* pNrArfcnOrFref;
		    						// OPTIONAL: If present,  this value determines the ARFCN or Fref to search mode for nr Top N Blind Scan search.
									//           If the user knows the type of network in advance, they can use this input to accelerate the search.
									//			 Otherwise the scanner will search all the entire band.
		uint32* pSignalMode;		// OPTIONAL: If present,  this value determines the signal mode for LTE Blind Scan search.
									// These are the meanings for what search algorithm to use:
									// 0 - Standard LTE Network
									// 1 - 4G/5G Spectrum Sharing Enabled LTE Network
									// 2 - Reserved
									// 3 - Ultra High Speed
									// 4 - 4G/5G Spectrum Sharing Ultra High Speed
		uint32* pSsbPeriod;			// OPTIONAL: If present,  this value determines the SSB period used for the nr Top N Blind Scan search.
									// These are the allowed values:
									//   5 -   5 ms period
									//  10 -  10 ms period
									//  20 -  20 ms period
									//  40 -  40 ms period
									//  80 -  80 ms period
									// 160 - 160 ms period
		float* pAntennaGainRf1;		// OPTIONAL: Antenna gain for RF1 (polarized)
		float* pAntennaGainRf2;		// OPTIONAL: Antenna gain for RF2 (polarized)
		uint32 numIblockTypes;		// Number of I-Block types
		eIblockType* pIblockTypes;	// OPTIONAL - Layer 3, list of I-Block types
		uint32* pL3ReportingMode;	// OPTIONAL:  Layer 3 Reporting Mode
									// These are the allowed values:
									//   0 - Continuous
									//   1 - One-time MIB and SIB1
									//   2 - One-time MIB, SIB1, and SIB2
									//   3 - One-time MIB and all SIBs
	} TMxBlindScanRequestElement;

	typedef struct SMxBlindScanRequest
	{
		uint32 numberOfProtocols;
		TMxBlindScanRequestElement* pRequestParameters;
	} TMxBlindScanRequest;

	typedef struct SLteDataModes
	{
		float rs_rp;				// RS RP value
		float* pRs_rq;				// OPTIONAL - RS RQ value
		float* pRs_cinr;			// OPTIONAL - RS CINR value
		int32* pRs_TimeOffset;		// OPTIONAL - Time Offset value
		int32* pRs_DelaySpread;		// OPTIONAL - Delay Spread value
		int32* pCyclicPrefix;		// OPTIONAL - cyclic prefix	(0 or 1)
		uint32* pNumberOfAntennas;	// OPTIONAL - number of Transmit Antennas detected
		float* pPsch_rp;			// OPTIONAL - Primary sync signal received power  
		float* pPsch_rq;			// OPTIONAL - Primary sync signal received quality
		float* pSsch_rp;			// OPTIONAL - Secondary sync signal received power 
		float* pSsch_rq;			// OPTIONAL - Secondary sync signal received quality 
		int32* pSs_TimeOffset;		// OPTIONAL - Sync signal Time offset
		float* pSch_cinr;			// OPTIONAL - Sync Channel CINR
		float* pBch_bler;			// OPTIONAL - From MIB: Broadcast channel block error rate (0.00000001 - 1)
		float* pBch_rp;				// OPTIONAL - From MIB: Broadcast channel received power
		float* pBch_rq;				// OPTIONAL - From MIB: Broadcast channel received quality
		float* pBch_cinr;			// OPTIONAL - From MIB: Broadcast channel CINR
		uint32*						pMibDecodedNumAntennaPorts;			// Optional - MIB Decoded number of antenna ports
		uint32						numIblocks;							// Number of I-Blocks in list
		TIblock*					pIblockList;						// OPTIONAL - List of information blocks
		int32*						pNbiotOperationMode;				// OPTIONAL - NBIoT Operation Mode
		TSingleChannelOrFrequency*	pNbiotStandardLteChannelOrFrequency;// Optional: Channel or frequency of a standard LTE signal for non-standalone operation mode. 
																		// NULL for standalone mode.
		int32*						pNbiotFrequencyOffset;				// Optional: Frequency offset when operation mode is 2 (guard-band)
																		// Values are: 0 (Auto detect), 1 (+7.5 kHz offset), 2 (-7.5 kHz offset), 3 (+2.5 kHz offset), 4 (-2.5 kHz offset)
		int32*						pFrequencyOffset;				    // Optional: Frequency offset for NTN-LTE measurement
	} TLteDataModes;

	typedef struct SGsmDataModes
	{
		float* pCToI;				// OPTIONAL - C TO I Ratio
		float* pHrToA;				// OPTIONAL - High Resolution Time of Arrival
		uint16 numOfBcchBlocks;		// Number of TBCCHBlock blocks in pBCCHData list
		TBCCHBlock* pBCCHData;      // OPTIONAL - List of Layer 3 Raw data messages        
	} TGsmDataModes;

	typedef struct SCdmaDataModes
	{
		float ecIo;					// EC/IO value
		float* pSir;				// OPTIONAL - sir value
		int32* pTimeOffset;			// OPTIONAL - Time Offset value
		uint8  pilotAssistInfo;		// Used to process L3 messages
		uint32 numberOfL3Msg;		// Number of elements in TLayer3Msg array
		TLayer3Msg* pL3MsgList;		// OPTIONAL array with numberOfL3Msg members
		TBchAssembledMessages l3AssembledMsgs;
	} TCdmaDataModes;

	enum EWiFiMediaType
	{
		eMediaType_802_11a = 0,
		eMediaType_802_11b = 1,
		eMediaType_802_11g = 2,
		eMediaType_802_11n = 3,
		eMediaType_802_11ac = 4,
		eMediaType_802_11ax = 5,
	};

	enum EWiFiSecondaryChannelOffset
	{
		eSCN_NoSecondaryChannel = 0,
		eSCA_SecondaryChannelAbove = 1,
		eSCB_SecondaryChannelBelow = 3
	};

	typedef struct SBSSLoad
	{
		uint32*		pStationCount;			// Optional. The number of stations currently associated with the AP.
		float*		pChannelUtilization;	// Optional. The percentage of time that the AP senses the medium is busy.
		uint32*		pAac;					// Optional.  Available admission capacity:
											//			  The remaining amount of medium time available in units of 32 μs.
	} TBSSLoad;

	typedef struct SWiFiDataModes
	{
		uint32 channel;						// Channel number
		EWiFiSecondaryChannelOffset secondaryChannelOffset; // Secondary Channel Offset (none, above, or below)
		wchar_t* pSsID;						// Network name in unicode 
		uint32 beaconInterval; 				// Beacon Interval, milliseconds (1 - 65535)
		float signalStrength;				// WiFi signal strength in dBm
		float noiseLevel;					// noise level
		float* pCinr;						// Optional - CINR in dB (Carrier to Interference-plus-Noise Ratio)
		wchar_t* pDeviceName;				// Optional - Device name in unicode
		uint32 numMediaTypes;				// Media type list
		EWiFiMediaType* pWiFiMediaList;
		uint32 numSecurities;				// Security List
		EWiFiSecurity* pWiFiSecurityList;
		TBSSLoad*		pBssLoad;			// BSS Load values
	} TWiFiDataModes;

	typedef struct SMxBlindScanDataModes
	{
		uint32 dmType;						// 1 - GSM, 2 - CDMA/WCDMA/EVDO, 3 - FD-LTE/TD-LTE, 4 - WiFi
		union
		{
			TGsmDataModes* pGsm;			// Data modes for GSM protocol
			TCdmaDataModes* pCdma;			// Data modes for EVDO, WCDMA, CDMA protocols   
			TLteDataModes* pLte;			// Data modes for FD or TD LTE protocols
			TWiFiDataModes* pWiFi;			// Data mode values for WiFi protocol
			TNrTopNSsBurstDataBlock* pNr;	// Data mode values for nr protocol
		} dm;

	} TMxBlindScanDataModes;

	typedef struct SMxBlindScanIdBlock
	{
		int32* pStatus;						// OPTIONAL - only present if there is a problem    
		int32* pUniqueId;					// OPTIONAL - unique Id
		uint64 id;							// cellId (LTE/TDLTE), colorCode (GSM), pilot (WCDMA/CDMA), or bssID (WiFi MAC Address)
		TMxBlindScanDataModes dataModes;
	} TMxBlindScanIdBlock;

	typedef struct SMxBlindScanDataBlock
	{
		int32* pStatus;							// OPTIONAL - only present if there is a problem  
		TSingleChannelOrFrequency chanOrFreq;	// The channel or frequency detected (depends on request mode)
		float chanRssi;							// Rssi for this channel or Frequency (for nr, this is SSB RSSI)
		uint32 numberOfIdBlocks;				// Number of protocol spedific Id blocks (pilot, cellId, colorCode, etc).
		TMxBlindScanIdBlock* pIdBlockList;		// OPTIONAL - list of protocol specific "ID" blocks
		float* pChanRssi2;						// OPTIONAL - Rssi2 for this channel or Frequency (for nr, this is SSB RSSI2)
		TFrequencyValue* pFrequency;			// OPTIONAL - Frequency if chanOrFreq is channel
	} TMxBlindScanDataBlock;

	typedef struct SMxBlindScanResultBlock
	{
		uint32 band;								// Band Code for this result block  
		uint32 numberOfDataBlocks;					// number of channel or frequency based datablocks returned
		TMxBlindScanDataBlock* pDataBlockList;		// OPTIONAL list of results by channel or frequency
		TEnhancedPowerScanResponse *pSpectrumPower;	// OPTIONAL spectrum power
		uint32 numberOfReservedBlocks;				// Number of reserved blocks
		TIntegerPair* pReservedList;				// OPTIONAL - reserved
	} TMxBlindScanResultBlock;

	typedef struct SMxBlindScanResponse
	{
		uint32 protocol;						// Protocol code returned (one per response)
		uint32 numberOfResults;
		TMxBlindScanResultBlock* pResults;
	} TMxBlindScanResponse;

	//-----------------------------------------------------------------------------
	// GSM Clarify structures 
	//-----------------------------------------------------------------------------
	typedef struct SGsmClarifyScanRequest
	{
		TChannelList channels;
		uint32 outputMode;			// Must be 0x80 = Exclusive, normal output			
		uint32 dataMode;			// Must be 0x5407 according to Clarify eICD	
	} TGsmClarifyScanRequest;

	// NOTE: Gsm Clarify Response structures are defined in GsmClairfyTypes.h

	//-----------------------------------------------------------------------------
	// Clarify Pilot structures 
	//-----------------------------------------------------------------------------
	typedef struct SWcdmaClarifyScanRequest
	{
		TChannelList channels;
	} TWcdmaClarifyScanRequest;

	// Clarify Pilot Response structures are defined in WcdmaClairfyTypes.h

	//-----------------------------------------------------------------------------
	// Time Slot Analysis structures 
	//-----------------------------------------------------------------------------
	typedef struct STimeSlotAnalysisGSMDataBlock
	{
		TFloatSampledValue	slotPower;			// Total slot power in dBm 
		TFloatSampledValue	cToI;				// Carrier to Interferance ratio in dB
		TFloatSampledValue	correlationPower;	// Correlation Power in dBm
		TIntSampledValue	timeOffset;			// Training sequence burst offset from expected 
		// position in bits.  Valid values: -10 to 10.
		uint32		trainingSequenceCode;		// Valid values: 0 - 8, use 0 for dummy.
		bool		isPeakSlot;					// ture if this slot is peak.
	} TTimeSlotAnalysisGSMDataBlock;

	typedef struct STimeSlotAnalysisChannelBlock
	{
		uint32		channel;
		uint32		channelStatus;
		uint32		numTimeSlots;
		union
		{
			TTimeSlotAnalysisGSMDataBlock* pGSM;	// Datablock list with NumOfTimeSlots elements
													// Type here is based on datamode/protocol
		} slots;
	} TTimeSlotAnalysisChannelBlock;

	typedef struct STimeSlotAnalysisScanRequest
	{
		TChannelList channels;
		uint32		dataMode;		// 1 = GSM Time Slot Analysis
		float		measThreshold;	// Threshold in DB
	} TTimeSlotAnalysisScanRequest;

	typedef struct STimeSlotAnalysisScanResponse
	{
		uint32		status;
		uint32		protocol;
		uint32		band;
		uint32		dataMode;
		uint32		numChannelBlocks;
		TTimeSlotAnalysisChannelBlock* pChannelBlocks;
	} TTimeSlotAnalysisScanResponse;

	// =========================================================================
	// WiFi Throughput Scan
	// =========================================================================

	typedef struct SWiFiThroughputScanRequest
	{
		wchar_t*		pRouterSSID;		// Wireless Access Point (i.e. SSID)
		wchar_t*		pWirelessKey;		// Wireless Access Point Password (OPTIONAL)  
		wchar_t*		pServerIPAddr;		// Server IP Address or Host Name 
		uint32*			pServerPort;		// Server Port Number (OPTIONAL)	     
		uint32*			pNumBytesToXmit;	// Number of bytes to transmit (OPTIONAL)
		uint64*			pBandwidth;			// For UDP, banwidth to send in bits/sec (OPTIONAL)
		TDataModeArray	dataModes;			// Data Modes (OPTIONAL): 1 - Uplink Throughput, 2 - Downlink Throughput
											// Default is both. Allowed combinations are both, and Uplink only
		bool*			pTcpMode;			// true if tcp, false or null (not present) indicates UDP
		EWiFiSecurity*	pWifiSecurityMode;	// optional WiFi Security Mode to use.
	} TWiFiThroughputScanRequest;

	typedef struct SUdpReport
	{
		uint32*		pJitter;				// Optional - The mean deviation of the difference in packet spacing at   
											//			  the receiver compared to the sender for a pair of packets (in microseconds).  
		uint32		lostDatagrams;			// The number of lost datagrams.
		uint32		totalDatagrams;			// The total number of datagrams.
		float		lossPercentage;			// Percentage of datagrams lost.
	} TUdpReport;

	typedef struct STcpReport
	{
		uint32*		pRetransmissions;		// Optional - The number of retransmissions   
	} TTcpReport;

	typedef struct SWiFiResultTime
	{
		float		start;					// Relative start time of this test segment in seconds				
		float		end;					// Relative end time of this test segment in seconds
		uint32		testIndex;				// Index of this test segment. Values:  
											//		0 - 10 for UDP, 0 - 11 for TCP 
											// Summary Report is index 10 for UDP, and 10 and 11 for TCP (sender and receiver)
	} TWiFiResultTime;

	enum EWiFiReportType
	{
		eReportTypeUdp			= 0,
		eReportTypeTcpSender	= 1,
		eReportTypeTcpReceiver	= 2
	};

	typedef struct SWiFiThroughputScanResponse
	{
		uint32				status;
		uint64*				pUplinkThroughput;		// Optional. Uplink throughput in bits per second 
		uint64*				pDownlinkThroughput;	// Optional. Downlink throughput in bits per second
		TUdpReport*			pUdpReport;				// Optional. UDP Summary report
		TTcpReport*			pTcpReport;				// Optional. TCP Summary report
		TWiFiResultTime*	pResultTime;			// Optional. Start and stop times relative to start of test cycle with index of test cycle "slot"
		EWiFiReportType*	pSummaryReportType;		// Optional. Type of summary report if this is a summary result
	} TWiFiThroughputScanResponse;

	// =========================================================================
	// TopN WiFi Signal Scan
	// =========================================================================

	typedef struct SWiFiChannel
	{
		uint32		number;						// Primary channel number
		uint32		band;						// WiFi band code to use.
		uint32*		pStyle;						// Optional. Channel bandwidth code: 
												// 0 - 20MHz, 3 - 40MHz, 4 - 80MHz, 5 - 160MHz
		EWiFiSecondaryChannelOffset* pSecondaryChannelOffset;	// Optional.
		uint32*		pCenterFreqSegment1;		// Optional. Channel number of center frequency segment 1
		uint32*		pCenterFreqSegment2;		// Optional. Channel number of center frequency segment 2
		// (Needed in 80MHz + 80MHz case)
	} TWiFiChannel;

	typedef struct SWiFiFrequency
	{
		uint32		frequency;					// Center frequency of primary channel in MHz.
		uint32*		pBandWidthCode;				// Optional. Channel bandwidth code: 
												//		Values: 0x16 - 20MHz, 0x24 - 40MHz, 0x25 - 80MHz, 0x26 - 160MHz

		EWiFiSecondaryChannelOffset* pSecondaryChannelOffset;	// Optional.
		uint32*		pCenterFreqSegment1;		// Optional. Frequency of center frequency segment 1 in MHz
		uint32*		pCenterFreqSegment2;		// Optional. Frequency of center frequency segment 2 in MHz
												//		(Needed in 80MHz + 80MHz case)
	} TWiFiFrequency;

	typedef struct SWiFiChannelList
	{
		uint32	numChannels;
		TWiFiChannel* pChannels;
	} TWiFiChannelList;

	typedef struct SWiFiFrequencyList
	{
		uint32	numFrequencies;
		TWiFiFrequency* pFrequencies;
	} TWiFiFrequencyList;

	typedef struct SWiFiChannelOrFrequencyList
	{
		bool isChannel;
		union
		{
			TWiFiChannelList channelList;
			TWiFiFrequencyList frequencyList;
		} data;
	} TWiFiChannelOrFrequencyList;

	typedef struct STopNWiFiSignalScanRequest
	{
		TWiFiChannelOrFrequencyList	wifiChannelOrFrequency;
		uint32						numberOfIds;		// Max number of Access Points to scan for.
		TDataModeArray				dataModes;			// Optional. 1 - Include CINR in response if available  
		uint32						numSSIDs;			// Number of SSIDs in ppSsIdFilterList
		wchar_t**					ppSsIdFilterList;	// Optional. List of type wchar_t* for SSIDs to filter results by
	} TTopNWiFiSignalScanRequest;

	typedef struct SWiFiChannelOrFrequency
	{
		bool isChannel;
		union
		{
			TWiFiChannel* pChannel;
			TWiFiFrequency* pFrequency;
		} data;
	} TWiFiChannelOrFrequency;

	typedef struct SWiFiDataBlock
	{
		uint64			bssId;				// Access point Id
		wchar_t*		pSsId;				// Access point name
		wchar_t*		pDeviceName;		// Optional. Device name
		uint32			beaconInterval;		// Beacon interval in TU (1024 milliseconds)
		float			signalStrength;		
		float			noiseLevel;			// If not present value will bo -150.00
		float*			pCinr;				// Optional. CINR
		uint32			numMediaTypes;		// Media type list
		EWiFiMediaType*	pWiFiMediaList;
		uint32			numSecurities;		// Security List
		EWiFiSecurity*	pWiFiSecurityList;
		TBSSLoad		bssLoad;			// BSS Load values
	} TWiFiDataBlock;

	typedef struct STopNWiFiSignalChannelBlock
	{
		TWiFiChannelOrFrequency	channelOrFrequency;
		uint32					numDataBlocks;
		TWiFiDataBlock*			pDataBlocks;
		uint32*					pCount;		// Optional. Number of BSS per channel
											// This could be more than number of dataBlocks as some 
											// APs may be below the signal strength threshold).
	} TTopNWiFiSignalChannelBlock;

	typedef struct STopNWiFiSignalScanResponse
	{
		uint32							status;
		uint32							numChannelBlocks;
		TTopNWiFiSignalChannelBlock*	pChannelBlocks;		// List of Channel Blocks
	} TTopNWiFiSignalScanResponse;

	// =========================================================================
	// Scan structures
	// =========================================================================

	enum EScanType
	{
		eScanType_RssiChannel,
		eScanType_RssiFrequency,
		eScanType_EnhancedPowerScan,
		eScanType_TopNSignal,
		eScanType_SpectrumAnalysis,
		eScanType_TopNPilot,
		eScanType_TopNPilotBch,
		eScanType_ColorCode,
		eScanType_CodeDomain,
		eScanType_TimeSlot,
		eScanType_PilotZoom,
		eScanType_PilotScan,
		eScanType_eTopNSignal,
		eScanType_TopNPilotPCH,
		eScanType_BlindScan,
		eScanType_PowerAnalysis,
		eScanType_ClarifyBCCH,
		eScanType_MxBlindScan,
		eScanType_ClarifyPilot,
		eScanType_TimeSlotAnalysis,
		eScanType_WiFiThroughput,
		eScanType_TopNeMBMSSignal,
		eScanType_TopNWiFiSignal,
		eScanType_TopNNBIoTSignal,
		eScanType_QuickTopNSignal,
		eScanType_NrTopNSignal,
		eScanType_P25DecodeScan,
		eScanType_DmrDecodeScan,
		eScanType_TetraDecodeScan,
		eScanType_P25ULDecode,
		eScanType_P25ULControlDecode,
		eScanType_P25DLActiveScanList,
		eScanType_DmrDLActiveScanList,
		eScanType_TetraDLActiveScanList,
		eScanType_AnalogFmScan,
		eScanType_PC5DecodeScan,
	};

	typedef struct SScanRequest
	{
		EScanType type;
		union
		{
			TRssiChannelRequest* pRssiCh;
			TRssiFrequencyRequest* pRssiFr;
			TEnhancedPowerScanRequest* pEps;
			TTopNSignalScanRequest* pTopNSignal;
			TSpectrumAnalysisRequest* pSA;
			TTopNPilotRequest* pTopNPilot;
			TTopNPilotBchRequest* pTopNPilotBch;
			TColorCodeRequest* pColorCode;
			TCodeDomainRequest* pCodeDomain;
			TTimeSlotRequest* pTimeSlot;
			TPilotZoomRequest* pPilotZoom;
			TPilotScanRequest* pPilotScan;
			TEnhancedTopNSignalScanRequest* peTopNSignal;
			TTopNPilotPCHRequest* pTopNPilotPCH;
			TBlindScanRequest* pBlindScan;
			TPowerAnalysisScanRequest* pPA;
			TGsmClarifyScanRequest* pClarifyBCCH;
			TMxBlindScanRequest* pMxBlindScan;
			TWcdmaClarifyScanRequest* pClarifyPilot;
			TTimeSlotAnalysisScanRequest* pTimeSlotAnalysis;
			TWiFiThroughputScanRequest* pWiFiThroughput;
			TTopNeMBMSSignalScanRequest* pTopNeMBMSSignal;
			TTopNWiFiSignalScanRequest* pTopNWiFiSignal;
			TTopNNBIoTSignalScanRequest* pTopNNBIoTSignal;
			TQuickTopNSignalScanRequest* pQuickTopNSignal;
			TNrTopNSignalScanRequest* pNrTopNSignal;
			TP25DecodeScanRequest* pP25DecodeScan;
			TDmrDecodeScanRequest* pDmrDecodeScan;
			TTetraDecodeScanRequest* pTetraDecodeScan;
			TP25ULDecodeRequest* pP25ULDecode;
			TP25ULControlDecodeRequest* pP25ULControlDecode;
			TP25DLActiveScanListRequest* pP25DLActiveScanList;
			TDmrDLActiveScanListRequest* pDmrDLActiveScanList;
			TTetraDLActiveScanListRequest* pTetraDLActiveScanList;
			TAnalogFmScanRequest* pAnalogFmScan;
			TPC5DecodeScanRequest* pPC5DecodeScan;
		} request;
		void* pReserved;
	} TScanRequest;

	typedef struct SScanResponse
	{
		EScanType type;
		union
		{
			TRssiChannelResponse* pRssiCh;
			TRssiFrequencyResponse* pRssiFr;
			TEnhancedPowerScanResponse* pEps;
			TTopNSignalScanResponse* pTopNSignal;
			TSpectrumAnalysisResponse* pSA;
			TTopNPilotResponse* pTopNPilot;
			TTopNPilotBchResponse* pTopNPilotBch;
			TColorCodeResponse* pColorCode;
			TCodeDomainResponse* pCodeDomain;
			TTimeSlotResponse* pTimeSlot;
			TPilotZoomResponse* pPilotZoom;
			TPilotScanResponse* pPilotScan;
			TEnhancedTopNSignalScanResponse* peTopNSignal;
			TTopNPilotPCHResponse* pTopNPilotPCH;
			TBlindScanDataResponse* pBlindScan;
			TPowerAnalysisScanResponse* pPA;
			TGsmClarifyResponse* pClarifyBCCH;
			TMxBlindScanResponse* pMxBlindScan;
			TWcdmaClarifyResponse* pClarifyPilot;
			TTimeSlotAnalysisScanResponse* pTimeSlotAnalysis;
			TWiFiThroughputScanResponse* pWiFiThroughput;
			TTopNeMBMSSignalScanResponse* pTopNeMBMSSignal;
			TTopNWiFiSignalScanResponse* pTopNWiFiSignal;
			TTopNNBIoTSignalScanResponse* pTopNNBIoTSignal;
			TQuickTopNSignalScanResponse* pQuickTopNSignal;
			TNrTopNSignalScanResponse* pNrTopNSignal;
			TP25DecodeScanResponse* pP25DecodeScan;
			TDmrDecodeScanResponse* pDmrDecodeScan;
			TTetraDecodeScanResponse* pTetraDecodeScan;
			TP25ULDecodeResponse* pP25ULDecode;
			TP25ULControlDecodeResponse* pP25ULControlDecode;
			TP25DLActiveScanListResponse* pP25DLActiveScanList;
			TDmrDLActiveScanListResponse* pDmrDLActiveScanList;
			TTetraDLActiveScanListResponse* pTetraDLActiveScanList;
			TAnalogFmScanResponse* pAnalogFmScan;
			TPC5DecodeScanResponse* pPC5DecodeScan;
		} response;
		uint32 loopCount;
		TTimestamp* pTimestamp;
	} TScanResponse;

#ifdef __cplusplus
} // extern "C"
#endif

#endif // __PCTEL_SGAPI_TYPES_70D29E48_EB78_4f2b_A178_610C2C88BBA7_H__
