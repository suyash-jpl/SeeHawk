#ifndef __PCTEL_SGAPI_BCCH_LTE_TYPES_F270118F_BF69_2B08_584C_6C887F6B3C69_H__
#define __PCTEL_SGAPI_BCCH_LTE_TYPES_F270118F_BF69_2B08_584C_6C887F6B3C69_H__

#ifdef __cplusplus
    extern "C" {
#endif

enum eIblockType 
{
	eIblockMib,
	eIblockSystemInformation,
	eIblockSib1,
	eIblockSib2,
	eIblockSib3,
	eIblockSib4,
	eIblockSib5,
	eIblockSib6,
	eIblockSib7,
	eIblockSib8,
	eIblockSib9,
	eIblockSib10,
	eIblockSib11,
	eIblockSib12,
	eIblockSib13,
	eIblockSib14,
	eIblockSib15,
	eIblockSib16,
	eIblockSib24 = 25,
	eIblockSib25 = 26,
	eIblockSib32 = 33,
	eIblockMib_NB = 100,
	eIblockSib1_NB = 102,
	eIBlockSI_Decoding = 201,
	eIBlockSib1_Decoding = 202,
	eIblockUnknown = 0xFFFF
};

//////////////////////
// MIB Structures:
//////////////////////

typedef struct SPhichConfig
{
	uint32 phichDuration;		// 0 = normal
								// 1 = extended

	uint32 phichResource;		// 0 = oneSixth, 
								// 1 = half,
								// 2 = one,
								// 3 = two
} TPhichConfig;

typedef struct SBitString
{
	uint32 numBits;
	uint8  data[4];
	uint32 value;		// Numeric value of bits
} TBitString;

typedef struct SMib
{
	uint32			dlBandwidth;		// 0 = 6 resource blocks, 
										// 1 = 15 resource blocks, 
										// 2 = 25 resource blocks, 
										// 3 = 50 resource blocks, 
										// 4 = 75 resource blocks,
										// 5 = 100 resource blocks.
	TPhichConfig	phichConfig;
	TBitString		systemFrameNumber;	// Defines the 8 most significant bits of the SFN
	TBitString		spare;				// Ten bits reserved for future/alternamte use
} TMib;

//////////////////////
// SIB1 Structures:
//////////////////////

typedef struct SMobileCode 
{
	uint32 count;
	uint8 digits[3];
} TMobileCode;

typedef struct SPlmnIdentity
{
	TMobileCode* pMcc;		// Optional
	TMobileCode mnc;
} TPlmnIdentity;

typedef struct SPlmnIdentityInfo
{
	TPlmnIdentity plmnId;
	uint32 cellReservedForOperatorUse;	// 0 = Reserved, 1 = Not Reserved
} TPlmnIdentityInfo;

typedef struct SSib1CellAccessRelatedInfo
{
	uint32 plmnIdentityListCount;
	TPlmnIdentityInfo* pPlmnIdentityList;
	TBitString trackingAreaCode;
	TBitString cellIdentity;
	uint32 cellBarred;
	uint32 intraFreqReselection;
	uint8 csgIndication;				// treated as BOOL
	TBitString* pCsgIdentity;			// Optional
} TSib1CellAccessRelatedInfo;

typedef struct SSib1CellSelectionInfo 
{
   int8 qRxLevMin;
   uint8* pQRxLevMinOffset;	// Optional
} TSib1CellSelectionInfo;

typedef struct STDDConfig 
{
	uint32 subframeAssignment;
	uint32 specialSubframePatterns;
} TTDDConfig;

typedef struct SCellSelectionInfo
{
	int8 qQualMin;
	uint8* pqQualMinOffset;		// Optional
} TCellSelectionInfo;

typedef struct SSib1v920IEs 
{
	uint32* pImsEmergencySupport;	// Optional
	TCellSelectionInfo* pCellSelectionInfo; // Optional
} TSib1v920IEs;

typedef struct SSib1v890IEs
{
	uint32 numLateR8NonCriticalExtension;
	uint8* pLateR8NonCriticalExtension;	// Optional
	TSib1v920IEs* pNonCritExt;  // Optional
} TSib1v890IEs;

typedef struct SSIBMappingInfo
{
	uint32 count;
	uint32 data[31];
} TSIBMappingInfo;

typedef struct SSchedulingInfo
{
	uint32 siPeriodicity;
	TSIBMappingInfo sibMappingInfo;
} TSchedulingInfo;

typedef struct SBlockType1 
{
	TSib1CellAccessRelatedInfo	cellAccessRelatedInfo;
	TSib1CellSelectionInfo		cellSelectionInfo;
	char* pMaxPower;			// Optional
	uint8 freqBandIndicator;
	uint32 schedulingInfoListCount;
	TSchedulingInfo* pSchedulingInfoList;
	TTDDConfig* pTddConfig;	// Optional
	uint32 siWindowLength;
	uint8 systemInfoValueTag;
	TSib1v890IEs* pNonCriticalExtension;	// Optional
} TBlockType1;

//////////////////////
// SIB2 Structures:
//////////////////////

typedef struct SAcBarringConfig
{
	uint32 acBarringFactor;
	uint32 acBarringTime;
	TBitString acBarringForSpecialAC;
} TAcBarringConfig;

typedef struct SSib2AcBarringInfo
{
	BOOL acBarringForEmergency;
	TAcBarringConfig* pAcBarringForMoSignalling;	// Optional
	TAcBarringConfig* pAcBarringForMoData;		// Optional
} TSib2AcBarringInfo;

typedef struct SPreamblesGroupAConfig 
{
	uint32 sizeRAPreamblesGroupA;
	uint32 messageSizeGroupA;
	uint32 messagePowerOffsetGroupB;
} TPreamblesGroupAConfig;

typedef struct SConfigCommonPreambleInfo
{
	uint32 numRAPreambles;
	TPreamblesGroupAConfig* pPreamblesGroupAConfig; // Optional (not a list)
} TConfigCommonPreambleInfo;

typedef struct SPowerRampingParameters
{
	uint32 powerRampingStep;
	uint32 preambleInitialReceivedTargetPower;
} TPowerRampingParameters;

typedef struct SraSupervisionInfo
{
	uint32 preambleTransMax;
	uint32 raResponseWindowSize;
	uint32 macContentionResolutionTimer;
} TraSupervisionInfo;

typedef struct SRachConfigCommon
{
	TConfigCommonPreambleInfo preambleInfo;
	TPowerRampingParameters powerRampingParameters;
	TraSupervisionInfo raSupervisionInfo;
	uint8 maxHARQMsg3Tx;
} TRachConfigCommon;

typedef struct SPcchConfig
{
	uint32 defaultPagingCycle;
	uint32 nB;
} TPcchConfig;

typedef struct SPrachConfigInfo 
{
	uint8 prachConfigIndex;
	BOOL highSpeedFlag;
	uint8 zeroCorrelationZoneConfig;
	uint8 prachFreqOffset;
} TPrachConfigInfo;

typedef struct SPrachConfigSib
{
	uint16 rootSequenceIndex;
	TPrachConfigInfo prachConfigInfo;
} TPrachConfigSib;

typedef struct SPdschConfigCommon
{
	int8 refSignalPower;
	uint8 pb;
} TPdschConfigCommon;

typedef struct SPuschConfigBasic
{
	uint8 nSb;
	uint32 hoppingMode;
	uint8 puschHoppingOffset;
	BOOL enable64Qam;
} TPuschConfigBasic;

typedef struct SUlRefSignalsPusch
{
	BOOL groupHoppingEnabled;
	uint8 groupAssignmentPUSCH;
	BOOL sequenceHoppingEnabled;
	uint8 cyclicShift;
} TUlRefSignalsPusch;

typedef struct SPuschConfigCommon
{
	TPuschConfigBasic puschConfigBasic;
	TUlRefSignalsPusch ulRefSignalsPusch;
} TPuschConfigCommon;

typedef struct SPucchConfigCommon
{
	uint32 deltaPucchShift;
	uint8 nRbCqi;
	uint8 nCsAn;
	uint16 n1PucchAn;
} TPucchConfigCommon;

enum SoundingRSUlConfigCommonType
{
	eUlConfigCommonRelease  = 1,
	eUlConfigCommonSetup    = 2
};

typedef struct SSoundingRsUlConfigCommonSetup
{
	uint32 srsBandwidthConfig;
	uint32 srsSubframeConfig;
	BOOL ackNackSRSSimultaneousTransmission;
	uint32* pSrsMaxUpPts;	// Optional
} TSoundingRsUlConfigCommonSetup;

typedef struct SSoundingRsUlConfigCommon
{
	SoundingRSUlConfigCommonType type;
	TSoundingRsUlConfigCommonSetup *pSetup;		// NULL unless type == eUlConfigCommonSetup
} TSoundingRsUlConfigCommon;

typedef struct SDeltaFListPucch
{
	uint32 deltaFPucchFormat1;
	uint32 deltaFPucchFormat1b;
	uint32 deltaFPucchFormat2;
	uint32 deltaFPucchFormat2a;
	uint32 deltaFPucchFormat2b;
} TDeltaFListPucch;

typedef struct SUplinkPowerControlCommon 
{
	int8 p0NominalPusch;
	uint32 alpha;
	int8 p0NominalPucch;
	TDeltaFListPucch deltaFListPucch;
	int8 deltaPreambleMsg3;
} TUplinkPowerControlCommon;

typedef struct SRadioResourceConfigCommon 
{
	TRachConfigCommon rachConfigCommon;
	uint32 bcchModPeriodCoeff;
	TPcchConfig pcchConfig;
	TPrachConfigSib prachConfig;
	TPdschConfigCommon pdschConfigCommon;
	TPuschConfigCommon puschConfigCommon;
	TPucchConfigCommon pucchConfigCommon;
	TSoundingRsUlConfigCommon soundingRsUlConfigCommon;
	TUplinkPowerControlCommon uplinkPowerControlCommon;
	uint32 ulCyclicPrefixLength;
} TRadioResourceConfigCommon;

typedef struct SUeTimersAndConstants 
{
	uint32 t300;
	uint32 t301;
	uint32 t310;
	uint32 n310;
	uint32 t311;
	uint32 n311;
} TUeTimersAndConstants;

typedef struct SSib2FreqInfo {
	uint16 *pUlCarrierFreq;	// Optional
	uint32 *pUlBandwidth;	// Optional
	uint8 additionalSpectrumEmission;
} TSib2FreqInfo;

enum SumFrameAllocType
{
	eSfAllocOneFrame   = 1,
	eSfAllocFourFrames = 2,
};

typedef struct SSubframeAllocation
{
	SumFrameAllocType type;
	union 
	{
		TBitString *pOneFrame;
		TBitString *pFourFrames;
	} subFramAlloc;
} TSubframeAllocation;

typedef struct SSubframeConfig
{
	uint32 radioframeAllocationPeriod;
	uint8 radioframeAllocationOffset;
	TSubframeAllocation subframeAllocation;
} TSubframeConfig;

typedef struct SByteArray
{
	uint32 length;
	uint8* pBytes;
} TByteArray;

typedef struct SBarringConfig
{
	uint32 acBarringFactor;
	uint32 acBarringTime;
	TBitString acBarringForSpecialAC;
} TBarringConfig;

typedef struct SBlockType2 
{
	TSib2AcBarringInfo* pAcBarringInfo;	// Optional
	TRadioResourceConfigCommon radioResourceConfigCommon;
	TUeTimersAndConstants ueTimersAndConstants;
	TSib2FreqInfo freqInfo;
	uint32 numSumFrameConfigs;
	TSubframeConfig* pSubframeConfigList;		// Optional, List
	uint32 timeAlignmentTimerCommon;
	TByteArray *pLateR8NonCriticalExtension;		// Optional
	TBarringConfig *pSsacBarringForMmtelVoice;	// Optional
	TBarringConfig *pSsacBarringForMmtelVideo;	// Optional
} TBlockType2;

//////////////////////
// SIB3 Structures:
//////////////////////

typedef struct SMobilityStateParameters
{
	uint32 tEvaluation;
	uint32 tHystNormal;
	uint8 nCellChangeMedium;
	uint8 nCellChangeHigh;
} TMobilityStateParameters;

typedef struct SQHystSf
{
	uint32 sfMedium;
	uint32 sfHigh;
} TQHystSf;

typedef struct SSib3SpeedStateReselectionPars
{
	TMobilityStateParameters mobilityStateParameters;
	TQHystSf qHystSf;
} TSib3SpeedStateReselectionPars;

typedef struct SSib3CellReselectionInfoCommon 
{
	uint32 qHyst;
	TSib3SpeedStateReselectionPars *pSpeedStateReselectionPars;	//Optional
} TSib3CellReselectionInfoCommon;

typedef struct SSib3CellReselectionServingFreqInfo
{
	uint8 *pSNonIntraSearch;	// Optional
	uint8 threshServingLow;
	uint8 cellReselectionPriority;
} TSib3CellReselectionServingFreqInfo;

typedef struct SSpeedStateScaleFactors
{
	uint32 sfMedium;
	uint32 sfHigh;
} TSpeedStateScaleFactors;

typedef struct SSib3IntraFreqCellReselectionInfo
{
	int8 qRxLevMin;
	int8 *pPMax;	// Optional
	uint8 *pSIntraSearch;	// Optional
	uint32 *pAllowedMeasBandwidth;	// Optional
	BOOL presenceAntennaPort1;
	TBitString neighCellConfig;
	uint8 tReselectionEutra;
	TSpeedStateScaleFactors *ptReselectionEutraSf;	// Optional
} TSib3IntraFreqCellReselectionInfo;

typedef struct SSib3sIntraSearch
{
	uint8 sIntraSearchP;
	uint8 sIntraSearchQ;
} TSib3sIntraSearch;

typedef struct SSib3sNonIntraSearch
{
	uint8 sNonIntraSearchP;
	uint8 sNonIntraSearchQ;
} TSib3sNonIntraSearch;

typedef struct SBlockType3
{
	TSib3CellReselectionInfoCommon cellReselectionInfoCommon;
	TSib3CellReselectionServingFreqInfo cellReselectionServingFreqInfo;
	TSib3IntraFreqCellReselectionInfo intraFreqCellReselectionInfo;
	TByteArray *pLateR8NonCriticalExtension;	// Optional
	TSib3sIntraSearch *psIntraSearch;	// Optional
	TSib3sNonIntraSearch *psNonIntraSearch;	// Optional
	int8 *pqQualMin;	// Optional
	uint32 *pThreshServingLowQ;	// Optional
} TBlockType3;

//////////////////////
// SIB4 Structures:
//////////////////////

typedef struct SFreqNeighCellInfo
{
	uint16 physCellId;
	uint32 qOffsetCell;
} TFreqNeighCellInfo;

typedef struct SPhysCellIdRange
{
	uint16 start;
	uint32 *pRange;	// Optional
} TPhysCellIdRange;

typedef struct SBlockType4 // all members here are optional
{
	uint32 numIntraFreqNeighCells;
	TFreqNeighCellInfo *pIntraFreqNeighCellList;	//Optional, a list
	uint32 numIntraFreqBlackCells;
	TPhysCellIdRange *pIntraFreqBlackCellList;	//Optional - a list
	TPhysCellIdRange *pCsgPhysCellIdRange;	// Optional - *NOT* a list
} TBlockType4;

//////////////////////
// SIB5 Structures:
//////////////////////

typedef struct SThreshXQ
{
	uint8 threshXHighQ;
	uint8 threshXLowQ;
} TThreshXQ;

typedef struct SInterFreqCarrierFreqInfo
{
	uint16 dlCarrierFreq;
	int8 qRxLevMin;
	uint8 *pPMax;	// Optiional
	uint8 tReselectionEutra;
	TSpeedStateScaleFactors *ptReselectionEutraSf;	// Optional
	uint8 threshXHigh;
	uint8 threshXLow;
	uint32 allowedMeasBandwidth;
	BOOL presenceAntennaPort1;
	uint8 *pCellReselectionPriority;	// Optional
	TBitString neighCellConfig;
	uint32 qOffsetFreq;
	uint32 numInterFreqNeighCells;
	TFreqNeighCellInfo *pInterFreqNeighCellList;	// Optional, List
	uint32 numInterFreqBlackCells;
	TPhysCellIdRange *pInterFreqBlackCellList;	// Optional, List
	uint8 *pqQualMin;	// Optional
	TThreshXQ *pThreshXQ;	// Optional
} TInterFreqCarrierFreqInfo;

typedef struct SBlockType5
{
	uint32 numInterFreqCarrierFreqs;
	TInterFreqCarrierFreqInfo *pInterFreqCarrierFreqList;	// A list, NOT optional
	TByteArray *pLateR8NonCriticalExtension;	// Optional
} TBlockType5;

//////////////////////
// SIB6 Structures:
//////////////////////

typedef struct SCarrierFreqUtraFdd
{
	uint16 carrierFreq;
	uint8 *pCellReselectionPriority;	// Optional
	uint8 threshXhigh;
	uint8 threshXlow;
	int8 qRxLevMin;
	int8 pMaxUtra;
	int8 qQualMin;
	TThreshXQ *pThreshXQ;	// Optional
} TCarrierFreqUtraFdd;

typedef struct SCarrierFreqUtraTdd
{
	uint16 carrierFreq;
	uint8 *pCellReselectionPriority;	// Optional
	uint8 threshXHigh;
	uint8 threshXLow;
	int8 qRxLevMin;
	int8 pMaxUtra;
} TCarrierFreqUtraTdd;

typedef struct SBlockType6
{
	uint32 numCarrierFreqListUtraFdds;
	TCarrierFreqUtraFdd *pCarrierFreqListUtraFddList;		// Optional, List
	uint32 numCarrierFreqListUtraTdds;
	TCarrierFreqUtraTdd *pCarrierFreqListUtraTddList;	// Optional, List
	uint8 tReselectionUtra;
	TSpeedStateScaleFactors *ptReselectionUtraSf;	// Optional
	TByteArray *pLateR8NonCriticalExtension;	// Optional
} TBlockType6;

//////////////////////
// SIB7 Structures:
//////////////////////

enum ArfcnType
{
	eExplicitList	= 1,
	eEquallySpaced	= 2,
	eVariableBitMap	= 3
};

typedef struct SExplicitListOfArfcns
{
	uint32 num;
	uint16 elem[31];
} TExplicitListOfArfcns;

typedef struct SEquallySpacedArfcns
{
	uint8 arfcnSpacing;
	uint8 numberOfFollowingArfcns;
} TEquallySpacedArfcns;

typedef struct SVariableBitMapOfArfcns
{
	uint32 num;
	uint8 data[16];
} TVariableBitMapOfArfcns;

typedef struct SCarrierFreqsFollowingArfcns
{
	ArfcnType type;
	union 
	{
		TExplicitListOfArfcns *pExplicitListOfArfcns;	// type == eExplicitList (1)
		TEquallySpacedArfcns *pEquallySpaced;			// type == eEquallySpaced (2)
		TVariableBitMapOfArfcns *pVariableBitMap;		// type == eVariableBitMap (3)
	} arfcn;
} TCarrierFreqsFollowingArfcns;

typedef struct SCarrierFreqs
{
	uint16 startingArfcn;
	uint32 bandIndicator;
	TCarrierFreqsFollowingArfcns followingArfcns;
} TCarrierFreqs;

typedef struct SCarrierFreqsCommonInfo
{
	uint8 *pCellReselectionPriority;	// Optional
	TBitString nccPermitted;
	uint8 qRxLevMin;
	uint8 *pPMaxGeran;	// Optional
	uint8 threshXHigh;
	uint8 threshXLow;
} TCarrierFreqsCommonInfo;

typedef struct SCarrierFreqsInfo
{
	TCarrierFreqs carrierFreqs;
	TCarrierFreqsCommonInfo commonInfo;
} TCarrierFreqsInfo;

typedef struct SBlockType7
{
	uint8 tReselectionGeran;
	TSpeedStateScaleFactors *ptReselectionGeranSf;	// Optional
	uint32 numCarrierFreqs;
	TCarrierFreqsInfo *pCarrierFreqsInfoList;	// Optional, List
} TBlockType7;

//////////////////////
// SIB8 Structures:
//////////////////////

typedef struct SSynchronousSystemTime
{
	uint32 numBits;		// 39 bits
	uint8  data[5];
} TSynchronousSystemTime;

typedef struct SAsynchronousSystemTime
{
	uint32 numBits;		// 49 bits
	uint8  data[7];
} TAsynchronousSystemTime;

enum CdmaSysTimeType
{
	eSynchronous = 1,
	eAsynchronous = 2
};

typedef struct SSystemTimeInfoCdma
{
	CdmaSysTimeType type;	// 1 == Synchronous System Time, 2 == Asynchronous System Time
	union 
	{
		TSynchronousSystemTime *pSynchronous;
		TAsynchronousSystemTime *pAsynchronous;
	} SystemTime;
} TSystemTimeInfoCdma;

typedef struct SSystemTimeInfo
{
	BOOL cdmaEutraSynchronisation;
	TSystemTimeInfoCdma cdmaSystemTime;
} TSystemTimeInfo;

typedef struct SSecondaryPreRegistrationZoneId
{
	uint32 num;
	uint8 elem[2];
} TSecondaryPreRegistrationZoneId;

typedef struct SPreRegistrationInfo
{
	BOOL preRegistrationAllowed;
	uint8 *pPreRegistrationZoneId;	// Optional
	TSecondaryPreRegistrationZoneId *pSecondaryPreRegistrationZoneId;	// Optional
} TPreRegistrationInfo;

typedef struct SBandClassInfo
{
	uint32 bandClass;
	uint8 *pCellReselectionPriority;	// Optional
	uint8 threshXHigh;
	uint8 threshXLow;
} TBandClassInfo;

typedef struct SPhysCellIdList
{
	uint32 num;
	uint16 elem[16];
} TPhysCellIdList;

typedef struct SNeighCellsPerBandClass
{
	uint16 arfcn;
	TPhysCellIdList physCellIdList;
} TNeighCellsPerBandClass;

typedef struct SNeighCell
{
	uint32 bandClass;
	uint32 numNeighCellsPerFreqs;
	TNeighCellsPerBandClass *pNeighCellsPerFreqList;	// List, not optional
} TNeighCell;

typedef struct SCellReselectionParameters
{
	uint32 numBandClasses;
	TBandClassInfo *pBandClassList;	// List, not optional
	uint32 numNeighCells;
	TNeighCell *pNeighCellList;	// List, not optional	
	uint8 tReselection;
	TSpeedStateScaleFactors *ptReselectionSf;	// Optional
} TCellReselectionParameters;

typedef struct SSib8ParametersHrpd
{
	TPreRegistrationInfo preRegistrationInfo;
	TCellReselectionParameters *pCellReselectionParameters;	// Optional
} TSib8ParametersHrpd;

typedef struct SCsfbRegistrationParam1Xrtt
{
	TBitString sid;
	TBitString nid;
	BOOL multipleSid;
	BOOL multipleNid;
	BOOL homeReg;
	BOOL foreignSidReg;
	BOOL foreignNidReg;
	BOOL parameterReg;
	BOOL powerUpReg;
	TBitString registrationPeriod;
	TBitString registrationZone;
	TBitString totalZone;
	TBitString zoneTimer;
} TCsfbRegistrationParam1Xrtt;

typedef struct SSib8Parameters1XrttLongCode
{
	uint32 numBits;		// 42 bits
	uint8  data[6];
} TSib8Parameters1XrttLongCode;

typedef struct SSib8Parameters1XRtt
{
	TCsfbRegistrationParam1Xrtt *pCsfbRegistrationParam1Xrtt;	// Optional
	TSib8Parameters1XrttLongCode *pLongCodeState1Xrtt;	// Optional
	TCellReselectionParameters *pCellReselectionParameters1Xrtt;	// Optional
} TSib8Parameters1XRtt;

typedef struct SPhysCellIdListCdma
{
	uint32 num;
	uint16 elem[24];
} TPhysCellIdListCdma;

typedef struct SNeighCellsPerBandClassListCdma
{
	uint32 numNeighCellsPerBandClasses;
	TPhysCellIdListCdma *pNeighCellsPerBandClass;	// List
} TNeighCellsPerBandClassListCdma;

typedef struct SNeighCellCdmaList
{
	uint32 numNeighCellPreFreqLists;
	TNeighCellsPerBandClassListCdma *pNeighCellsPerFreqList;	// List
} TNeighCellCdmaList;

typedef struct SACBarringConfig1Xrtt
{
	uint8 acBarring0to9;
	uint8 acBarring10;
	uint8 acBarring11;
	uint8 acBarring12;
	uint8 acBarring13;
	uint8 acBarring14;
	uint8 acBarring15;
	uint8 acBarringMsg;
	uint8 acBarringReg;
	uint8 acBarringEmg;
} TACBarringConfig1Xrtt;

typedef struct SBlockType8
{
	TSystemTimeInfo *pSystemTimeInfo;	// Optional
	uint8 *pSearchWindowSize;	// Optional
	TSib8ParametersHrpd *pParametersHrpd;	// Optional
	TSib8Parameters1XRtt *pParameters1XRtt;	// Optional
	TByteArray *pLateR8NonCriticalExtension;	// Optional
	BOOL *pCsfbSupportForDualRxUEs;	// Optional
	uint32 numCellReselectionParametersHrpds;
	TNeighCellCdmaList *pCellReselectionParametersHrpdList;	// Optional, List of List of List
	uint32 numCellReselectionParameters1Xrtts;
	TNeighCellCdmaList *pCellReselectionParameters1XrttList;	// Optional, List of List of List
	uint32 *pCsfbRegistrationParam1Xrtt;	// Optional
	TACBarringConfig1Xrtt *pAcBarringConfig1Xrtt;	// Optional
} TBlockType8;

//////////////////////
// SIB9 Structures:
//////////////////////

typedef struct SSib9HnbName
{
	uint32 num;
	uint8 data[48];
} TSib9HnbName;

typedef struct SBlockType9
{
	TSib9HnbName *pHnbName;	// Optional
} TBlockType9;

//////////////////////
// SIB10 Structures:
//////////////////////

typedef struct SSib10WarningType
{
	uint32 num;
	uint8 data[2];
} TSib10WarningType;

typedef struct SSib10WarningSecurityInfo
{
	uint32 num;
	uint8 data[50];
} TSib10WarningSecurityInfo;

typedef struct SBlockType10
{
	TBitString messageIdentifier;
	TBitString serialNumber;
	TSib10WarningType warningType;
	TSib10WarningSecurityInfo *pWarningSecurityInfo;	// Optional
} TBlockType10;

//////////////////////
// SIB11 Structures:
//////////////////////

typedef struct SSib11DataCodingScheme
{
	uint32 num;
	uint8 data[1];
} TSib11DataCodingScheme;

typedef struct SBlockType11
{
	TBitString messageIdentifier;
	TBitString serialNumber;
	uint32 warningMessageSegmentType;
	uint8 warningMessageSegmentNumber;
	TByteArray warningMessageSegment;
	TSib11DataCodingScheme *pDataCodingScheme;	// Optional
} TBlockType11;

//////////////////////
// SIB12 Structures:
//////////////////////

typedef struct SSib12DataCodingScheme
{
	uint32 num;
	uint8 data[1];
} TSib12DataCodingScheme;

typedef struct SBlockType12
{
	TBitString messageIdentifier;
	TBitString serialNumber;
	uint32 warningMessageSegmentType;
	uint8 warningMessageSegmentNumber;
	TByteArray warningMessageSegment;
	TSib12DataCodingScheme *pDataCodingScheme;	// Optional
	TByteArray *pLateR9NonCriticalExtension;	// Optional
} TBlockType12;

//////////////////////
// SIB13 Structures:
//////////////////////

typedef struct SMbsfnAreaInfoMcchConfig
{
	uint32 repetitionPeriod;
	uint8 offset;
	uint32 modificationPeriod;
	TBitString sfAllocInfo;
	uint32 signallingMcs;
} TMbsfnAreaInfoMcchConfig;

typedef struct SMbsfnAreaInfo
{
	uint8 mbsfnAreaId;
	uint32 nonMbsfnregionLength;
	uint8 notificationIndicator;
	TMbsfnAreaInfoMcchConfig mcchConfig;
} TMbsfnAreaInfo;

typedef struct SMbmsNotificationConfig
{
	uint32 notificationRepetitionCoeff;
	uint8 notificationOffset;
	uint8 notificationSfIndex;
} TMbmsNotificationConfig;

typedef struct SBlockType13
{
	uint32 numMbsfnAreas;	
	TMbsfnAreaInfo *pMbsfnAreaInfoList;		// List
	TMbmsNotificationConfig notificationConfig;
	TByteArray *pLateR9NonCriticalExtension;	// Optional
} TBlockType13;

//////////////////////
// SIB14 Structures:
//////////////////////

typedef struct SEabConfig
{
	uint32 eabCategory;
	TBitString eabBarringBitmap;
}TEabConfig;

typedef struct SEabConfigPLMN
{
	TEabConfig* pEabConfig;                     // Optional
}TEabConfigPLMN;

typedef struct SEabConfigPLMNList
{
	uint32 numEabConfigPLMNs;
	TEabConfigPLMN* pEabConfigPLMNs;
}TEabConfigPLMNList;

enum EabParamType
{
	eEabCommon = 1,
	eEabPerPLMN = 2
};

typedef struct SEabParam
{
	EabParamType type;
	union
	{
		TEabConfig* pEabCommon;
		TEabConfigPLMNList* pEabPerPLMNList;
	}eabParam;
}TEabParam;

typedef struct SBlockType14
{
	TEabParam* pEabParam;                       // Optional
	TByteArray* pLateR11NonCriticalExtension;	// Optional
}TBlockType14;

//////////////////////
// SIB15 Structures:
//////////////////////

typedef struct SMbmsSAI
{
	uint32 num;
	uint16 elem[64];
}TMbmsSAI;

typedef struct SMbmsSAIInterFreqR11
{
	uint32 dlCarrierFreq;
	TMbmsSAI mbmsSAI;
}TMbmsSAIInterFreqR11;

typedef struct SMultiBandInfo
{
	uint32 num;
	uint16 elem[8];
}TMultiBandInfo;

typedef struct SMbmsSAIInterFreqV1140
{
	TMultiBandInfo* pMultiBandInfo;                        // Optional
}TMbmsSAIInterFreqV1140;

typedef struct SBlockType15
{
	TMbmsSAI* pMbmsSAIIntraFreq;                           // Optional
	uint32 numMbmsSAIInterFreqsR11;                        // Optional List
	TMbmsSAIInterFreqR11* pMbmsSAIInterFreqR11List;
	uint32 numMbmsSAIInterFreqsV1140;                      // Optional List
	TMbmsSAIInterFreqV1140* pMbmsSAIInterFreqV1140List;
	TByteArray* pLateR11NonCriticalExtension;	           // Optional
}TBlockType15;

//////////////////////
// SIB16 Structures:
//////////////////////

typedef struct STimeInfo
{
    uint64 timeInfoUTC;
	TBitString* pDayLightSavingTime;                       // Optional
	int16* pLeapSeconds;								   // Optional
	int8* pLocalTimeOffset;								   // Optional
}TTimeInfo;

typedef struct SBlockType16
{
	TTimeInfo* pTimeInfo;                                  // Optional
	TByteArray* pLateR11NonCriticalExtension;	           // Optional
}TBlockType16;

//////////////////////
// SIB24 Structures:
//////////////////////

typedef struct SMTC_SSB_NR_r15_periodicityAndOffset_r15
{
      uint32 type;
      union {
         /* t = 1 */
         uint8 sf5_r15;
         /* t = 2 */
         uint8 sf10_r15;
         /* t = 3 */
         uint8 sf20_r15;
         /* t = 4 */
         uint8 sf40_r15;
         /* t = 5 */
         uint8 sf80_r15;
         /* t = 6 */
         uint8 sf160_r15;
	  } offset;
} TMTC_SSB_NR_r15_periodicityAndOffset_r15;

typedef struct SMTC_SSB_NR_r15
{
	TMTC_SSB_NR_r15_periodicityAndOffset_r15	periodicityAndOffset_r15;
    uint32										ssb_Duration_r15;

} TMTC_SSB_NR_r15;

typedef struct SSS_RSSI_Measurement_r15_measurementSlots_r15
{
	uint32	numbits;
    uint8	data[10];

} TSS_RSSI_Measurement_r15_measurementSlots_r15;

typedef struct SSS_RSSI_Measurement_r15
{
	TSS_RSSI_Measurement_r15_measurementSlots_r15	measurementSlots_r15;
    uint8											endSymbol_r15;
} TSS_RSSI_Measurement_r15;

typedef struct SCarrierFreqNR_r15_threshX_Q_r15
{
	uint8	threshX_HighQ_r15;
    uint8	threshX_LowQ_r15;

} TCarrierFreqNR_r15_threshX_Q_r15;

typedef struct SNS_PmaxValueNR_r15
{
	int8*	pAdditionalPmaxNR_r15;				// Optional
    uint8	additionalSpectrumEmissionNR_r15;
} TNS_PmaxValueNR_r15;

typedef struct SThresholdListNR_r15
{
	uint8*	nr_RSRP_r15;		// Optional
    uint8*	nr_RSRQ_r15;		// Optional
    uint8*	nr_SINR_r15;		// Optional

} TThresholdListNR_r15;

typedef struct SCarrierFreqNR_r15
{
	uint32								carrierFreq_r15;
	uint32								numMultiBandInfoList_r15;
	uint16*								pMultiBandInfoList_r15;				// Optional
	uint32								numMultiBandInfoListSUL_r15;
	uint16*								pMultiBandInfoListSUL_r15;			// Optional
    TMTC_SSB_NR_r15*					pMeasTimingConfig_r15;				// Optional
    uint32								subcarrierSpacingSSB_r15;
    TSS_RSSI_Measurement_r15*			pSs_RSSI_Measurement_r15;			// Optional
    uint8*								pCellReselectionPriority_r15;		// Optional
    uint32*								pCellReselectionSubPriority_r15;	// Optional
    uint8								threshX_High_r15;
    uint8								threshX_Low_r15;
    TCarrierFreqNR_r15_threshX_Q_r15*	pThreshX_Q_r15;						// Optional
    int8								q_RxLevMin_r15;
    int8*								pQ_RxLevMinSUL_r15;					// Optional
    int8								p_MaxNR_r15;
	uint32								numNs_PmaxListNR_r15;
	TNS_PmaxValueNR_r15*				pNs_PmaxListNR_r15;					// Optional
    int8*								pQ_QualMin_r15;						// Optional
    bool								deriveSSB_IndexFromCell_r15;
    int8*								pMaxRS_IndexCellQual_r15;			// Optional
    TThresholdListNR_r15*				pThreshRS_Index_r15;				// Optional

} TCarrierFreqNR_r15;

typedef struct SBlockType24
{
	uint32						numCarrierFreqListNR_r15;
	TCarrierFreqNR_r15*			pCarrierFreqListNR_r15;		// Optional
	uint8						pT_ReselectionNR_r15;
	TSpeedStateScaleFactors*	pT_ReselectionNR_SF_r15;	// Optional
	TByteArray*					pLateNonCriticalExtension;  // Optional
}TBlockType24;

//////////////////////
// SIB25 Structures:
//////////////////////

typedef struct SUAC_BarringPerCat_r15
{
	uint8		accessCategory_r15;
	uint8		uac_barringInfoSetIndex_r15;
} TUAC_BarringPerCat_r15;

typedef struct SUAC_BarringPerPLMN_r15_uac_AC_BarringListType_r15_uac_ImplicitAC_BarringList_r15
{
	uint8		elem[63];
} TUAC_BarringPerPLMN_r15_uac_AC_BarringListType_r15_uac_ImplicitAC_BarringList_r15;

typedef struct SUAC_BarringPerPLMN_r15_uac_AC_BarringListType_r15
{
      uint32	barringListType;
	  uint32	size; // number of elements (used for size of both types)
      union {
         /* t = 1 */
         TUAC_BarringPerPLMN_r15_uac_AC_BarringListType_r15_uac_ImplicitAC_BarringList_r15	*uac_ImplicitAC_BarringList_r15;
         /* t = 2 */
         TUAC_BarringPerCat_r15																*uac_ExplicitAC_BarringList_r15;
	  } barringList;
} TUAC_BarringPerPLMN_r15_uac_AC_BarringListType_r15;

typedef struct SUAC_BarringPerPLMN_r15
{
	uint8												plmn_IdentityIndex_r15;
    TUAC_BarringPerPLMN_r15_uac_AC_BarringListType_r15*	uac_AC_BarringListType_r15;
} TUAC_BarringPerPLMN_r15;

typedef struct SUAC_BarringInfoSet_r15
{
	uint32		uac_BarringFactor_r15;
    uint32		uac_BarringTime_r15;
    TBitString	uac_BarringForAccessIdentity_r15;
} TUAC_BarringInfoSet_r15;

typedef struct Suac_AC1_SelectAssistInfo_r15_individualPLMNList_r15
{
	uint32		n;
	uint32		elem[6];
} Tuac_AC1_SelectAssistInfo_r15_individualPLMNList_r15;

typedef struct SUac_AC1_SelectAssistInfo_r15
{
	uint32		assistInfoType;
    union {
         /* t = 1 */
         uint32													plmnCommon_r15;
         /* t = 2 */
         Tuac_AC1_SelectAssistInfo_r15_individualPLMNList_r15*	individualPLMNList_r15;
    } assistInfo;

} TUac_AC1_SelectAssistInfo_r15;

typedef struct SBlockType25
{
	uint32							numUac_BarringForCommon_r15;
	TUAC_BarringPerCat_r15*			pUac_BarringForCommon_r15;		// Optional
	uint32							numUac_BarringPerPLMN_r15;
    TUAC_BarringPerPLMN_r15*		pUac_BarringPerPLMN_List_r15;	// Optional
	uint32							numUac_BarringInfoSetList_r15;
    TUAC_BarringInfoSet_r15*		pUac_BarringInfoSetList_r15;
    TUac_AC1_SelectAssistInfo_r15*	pUac_AC1_SelectAssistInfo_r15;	// Optional
	TByteArray*						pLateNonCriticalExtension;		// Optional
}TBlockType25;

//////////////////////
// SIB32 Structures:
//////////////////////

enum Trunking_P_T
{
    dB_6 = 0,
    dB_4dot77 = 1,
    dB_3 = 2,
    dB_1dot77 = 3,
    dB0 = 4,
    dB1 = 5,
    dB2 = 6,
    dB3 = 7,
	Trunking_P_T_Unknown = -1
};

enum CellFailureInd
{
    CellFailureInd_True = 0,
	CellFailureInd_Unknown = -1
};

enum TrunkingBsrInd
{
    TrunkingBsrInd_True = 0,
	TrunkingBsrInd_Unknown = -1
};

typedef struct SBlockType32
{
	TPcchConfig		tpcchConfig;			
	CellFailureInd*	pCellFailureInd;	// Optional
	Trunking_P_T*	pPt;				// Optional
	TrunkingBsrInd*	pTrunkingBsrInd;	// Optional
}TBlockType32;

typedef struct SSibInfo
{
	eIblockType type;
	union
	{
		TBlockType2 *pSib2;
		TBlockType3 *pSib3;
		TBlockType4 *pSib4;
		TBlockType5 *pSib5;
		TBlockType6 *pSib6;
		TBlockType7 *pSib7;
		TBlockType8 *pSib8;
		TBlockType9 *pSib9;
		TBlockType10 *pSib10;
		TBlockType11 *pSib11;
		TBlockType12 *pSib12;
		TBlockType13 *pSib13;
		TBlockType14 *pSib14;
		TBlockType15 *pSib15;
		TBlockType16 *pSib16;
		TBlockType24 *pSib24;
		TBlockType25 *pSib25;
		TBlockType32 *pSib32;
	} iBlock;
} TSibInfo;

typedef struct SSibBlockList
{
	uint32 numSibs;	
	TSibInfo* pSibInfo;	// List of TSibInfo
} TSibBlockList;

typedef struct SLteBcchMsgInfo
{
	bool		status;	// true if able to decode, false otherwise
	eIblockType type;
	union
	{
		TMib			*pMib;
		TBlockType1		*pSib1;
		TSibBlockList	*pSibList;
	} l3Msg;
} TLteBcchMsgInfo;

////////////////////////
// NBIoT MIB Structures:
////////////////////////
enum eOperationModeType
{
	eOperationMode_Inband_SamePCI = 1,
	eOperationMode_Inband_DifferentPCI = 2,
	eOperationMode_Guardband = 3,
	eOperationMode_Standalone = 4
};

typedef struct SInband_SamePCI_NB
{
	byte eutra_CRS_SequenceInfo;
} TInband_SamePCI_NB;

typedef struct SInband_DifferentPCI_NB
{
	uint32		eutra_NumCRS_Ports;
    uint32		rasterOffset;
    TBitString	spare;
} TInband_DifferentPCI_NB;

typedef struct SGuardband_NB
{
	uint32		rasterOffset;
    TBitString	spare;
} TGuardband_NB;

typedef struct SStandalone_NB
{
    TBitString	spare;
} TStandalone_NB;

typedef struct SMasterInformationBlock_NB_operationModeInfo
{
	eOperationModeType omType;
	union
	{
		TInband_SamePCI_NB		*pInband_SamePCI;
		TInband_DifferentPCI_NB	*pInband_DifferentPCI;
		TGuardband_NB			*pGuardband;
		TStandalone_NB			*pStandalone;
	} operationModeInfo;
} TMasterInformationBlock_NB_operationModeInfo;

typedef struct SMibNB
{
	TBitString										systemFrameNumber_MSB;
	TBitString										hyperSFN_LSB;
	byte											schedulingInfoSIB1;
	byte											systemInfoValueTag;
	bool											ab_Enabled;
	TMasterInformationBlock_NB_operationModeInfo	operationModeInfo;
	TBitString										spare;
} TMibNB;

/////////////////////////
// NBIoT SIB1 Structures:
/////////////////////////
typedef struct SPLMN_IdentityInfo_NB
{
	TPlmnIdentity			plmnIdentity;
	uint32					cellReservedForOperatorUse;
	uint32*					attachWithoutPDN_Connectivity;	// Optional
} TPLMN_IdentityInfo_NB;

typedef struct SSib1NBCellAccessRelatedInfo
{
	uint32					plmnIdentityListCount;
	TPLMN_IdentityInfo_NB*	pPlmnIdentityList;
	TBitString				trackingAreaCode;
	TBitString				cellIdentity;
	uint32					cellBarred;
	uint32					intraFreqReselection;
} TSib1NBCellAccessRelatedInfo;

typedef struct SSib1NBCellSelectionInfo 
{
	int8				q_RxLevMin;
	int8				q_QualMin;
} TSib1NBCellSelectionInfo;

typedef struct SNS_PmaxValue_NB
{
	int8*	pAdditionalPmax;				// Optional
	uint8	additionalSpectrumEmission;	
} TNS_PmaxValue_NB;

typedef struct SMultiBandInfo_NB
{
	uint16*				pFreqBandIndicator;	// Optional
	uint32				numFreqBandInfo;	// Optional List
    TNS_PmaxValue_NB*	pFreqBandInfoList;	// Optional
} TMultiBandInfo_NB;

typedef struct SDL_Bitmap_NB_subframePattern40
{
	uint32	numbits;
    uint8	data[5];

} TDL_Bitmap_NB_subframePattern40;

typedef struct SDL_Bitmap_NB
{
	uint32	bitmapType;
	union
	{
		TBitString*							pSubframePattern10;
		TDL_Bitmap_NB_subframePattern40*	pSubframePattern40;
	} bitmap;
} TDL_Bitmap_NB;

typedef struct SSIB_MappingInfo_NB
{
	uint32	n;
    uint32	elem[31];
} TSIB_MappingInfo_NB;

typedef struct SSchedulingInfo_NB
{
	uint32					si_Periodicity;
    uint32					si_RepetitionPattern;
    TSIB_MappingInfo_NB		sib_MappingInfo;
    uint32					si_TB;
} TSchedulingInfo_NB;

typedef struct SSystemInfoValueTagList_NB
{
	uint32	n;
	uint8	elem[8];
} TSystemInfoValueTagList_NB;

typedef struct SCellSelectionInfo_NB_v1350
{
	int8 delta_RxLevMin;
} TCellSelectionInfo_NB_v1350;

typedef struct SCellSelectionInfo_NB_v1430
{
	uint32*	pPowerClass14dBm_Offset;		// Optional
    uint32* pCe_authorisationOffset;		// Optional
} TCellSelectionInfo_NB_v1430;

typedef struct SSystemInformationBlockType1_NB_v1450_nonCriticalExtension
{
	uint8	__dummy__;
} TSystemInformationBlockType1_NB_v1450_nonCriticalExtension;

typedef struct SSystemInformationBlockType1_NB_v1450
{
	uint32*														pNrs_CRS_PowerOffset_v1450; // Optional
    TSystemInformationBlockType1_NB_v1450_nonCriticalExtension* pNonCriticalExtension;		// Optional
} TSystemInformationBlockType1_NB_v1450;

typedef struct SSystemInformationBlockType1_NB_v1430
{
	TCellSelectionInfo_NB_v1430*			pCellSelectionInfo_v1430;	// Optional
    TSystemInformationBlockType1_NB_v1450*	pNonCriticalExtension;		// Optional
} TSystemInformationBlockType1_NB_v1430;

typedef struct SSib1_NB_v1350
{
	TCellSelectionInfo_NB_v1350*			pCellSelectionInfo_v1350;	// Optional
    TSystemInformationBlockType1_NB_v1430*	pNonCriticalExtension;		// Optional
} TSib1_NB_v1350;

typedef struct SBlockType1NB
{
	TBitString						hyperSFN_MSB;
	TSib1NBCellAccessRelatedInfo	cellAccessRelatedInfo;
	TSib1NBCellSelectionInfo		cellSelectionInfo;
	int8*							pP_Max;						// Optional
	uint16							freqBandIndicator;
	uint32							numFreqBandInfo;			// Optional List
	TNS_PmaxValue_NB*				pFreqBandInfo;				// Optional
	uint32							numMultiBandInfo;			// Optional List
	TMultiBandInfo_NB*				pMultiBandInfoList;			// Optional
	TDL_Bitmap_NB*					pDownlinkBitmap;			// Optional
	uint32*							pEutraControlRegionSize;	// Optional
	uint32*							pNrs_CRS_PowerOffset;		// Optional
	uint32							numSchedulingInfo;
	TSchedulingInfo_NB*				pSchedulingInfoList;
	uint32							si_WindowLength;
	uint8*							pSiRadioFrameOffset;		// Optional
	TSystemInfoValueTagList_NB*		pSystemInfoValueTagList;	// Optional
	TByteArray*						pLateNonCriticalExtension;	// Optional
	TSib1_NB_v1350*					pNonCriticalExtension;		// Optional
} TBlockType1NB;

///////////////////////////
// NBIoT Layer 3 Structure:
///////////////////////////

typedef struct SLteBcchMsgInfoNB
{
	bool		status;	// true if able to decode, false otherwise
	eIblockType type;
	union
	{
		TMibNB			*pMibNB;
		TBlockType1NB	*pSib1NB;
	} l3Msg;
} TLteBcchMsgInfoNB;

#ifdef __cplusplus
} // extern "C" {
#endif

#endif // __PCTEL_SGAPI_BCCH_LTE_TYPES_F270118F_BF69_2B08_584C_6C887F6B3C69_H__