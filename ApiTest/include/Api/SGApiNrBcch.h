#ifndef __PCTEL_SGAPI_BCCH_NR_TYPES_BA01E2FA_F825_496E_9020_57E25002645F_H__
#define __PCTEL_SGAPI_BCCH_NR_TYPES_BA01E2FA_F825_496E_9020_57E25002645F_H__

#ifdef __cplusplus
extern "C" 
{
#endif

//=============
// Common Types
//=============
typedef struct SDynOctStr
{
	uint32	numocts;
	uint8*	data;
} TDynOctStr;

//=========================
// Master Information Block
//=========================

typedef struct SNrPdcchConfigSib1
{
	uint8			controlResourceSetZero;
	uint8			searchSpaceZero;
} TNrPdcchConfigSib1;

typedef struct SNrMib
{
	uint32					msgType;		// Should be 1 (T_BCCH_BCH_MessageType_mib) for any of the other data to be valid
	TBitString				systemFrameNumber;
	uint32					subCarrierSpacingCommon;
	uint32					ssb_SubcarrierOffset;
	uint32					dmrs_TypeA_Position;
	TNrPdcchConfigSib1		pdcch_ConfigSIB1;
	uint32					cellBarred;
	uint32					intraFreqReselection;
	TBitString				spare;
} TNrMib;

//===========================
// System Information Block 1
//===========================

typedef struct SNrSIB1CellSelectionInfo
{
	int8	q_RxLevMin;
    uint8*	pQ_RxLevMinOffset;
    int8*	pQ_RxLevMinSUL;
    int8*	pQ_QualMin;
    uint8*	pQ_QualMinOffset;
} TNrSIB1CellSelectionInfo;

typedef struct SNrMCC
{
	uint32	n;
    uint8	elem[3];
} TNrMCC;

typedef struct SNrMNC
{
	uint32	n;
    uint8	elem[3];
} TNrMNC;

typedef struct SNrPLMN_Identity
{
	TNrMCC*		pMcc;
    TNrMNC		mnc;
} TNrPLMN_Identity;

typedef struct SNrCellIdentity
{
	uint32	numbits;
	uint8	data[5];
} TNrCellIdentity;

typedef struct SNrPLMN_IdentityInfo
{
    uint32					plmn_IdentityListCount;
    TNrPLMN_Identity*		pPlmn_IdentityList;
    TBitString*				pTrackingAreaCode;
    uint8*					pRanac;
    TNrCellIdentity			cellIdentity;
	uint32					cellReservedForOperatorUse;		// reserved(0), notReserved(1)
} TNrPLMN_IdentityInfo;

typedef struct SNrCellAccessRelatedInfo
{
    uint32						plmn_IdentityListCount;
    TNrPLMN_IdentityInfo*		pPlmn_IdentityList;
	uint32*						pCellReservedForOtherUse;	// true(0)
} TNrCellAccessRelatedInfo;

typedef struct SNrConnEstFailureControl
{
	uint32		connEstFailCount;			// n1(0), n2(1), n3(2), n4(3)
    uint32		connEstFailOffsetValidity;	// s30(0), s60(1), s120(2), s240(3), s300(4), s420(5), s600(6), s900(7)
	uint8*		pConnEstFailOffset;
} TNrConnEstFailureControl;

typedef struct SNrSIB_TypeInfo
{
	uint32	type;		// sibType2(0), sibType3(1), sibType4(2), sibType5(3), sibType6(4), sibType7(5), sibType8(6), sibType9(7), 
						// spare8(8), spare7(9), spare6(10), spare5(11), spare4(12), spare3(13), spare2(14), spare1(15), ... 
    int8*	pValueTag;
    uint32*	pAreaScope;	// true(0)
} TNrSIB_TypeInfo;

typedef struct SNrSchedulingInfo
{
    uint32				si_BroadcastStatus;	// broadcasting(0), notBroadcasting(1)
    uint32				si_Periodicity;		// rf8(0), rf16(1), rf32(2), rf64(3), rf128(4), rf256(5), rf512(6)
	uint32				sib_MappingInfoCount;
	TNrSIB_TypeInfo*	pSib_MappingInfo;
} TNrSchedulingInfo;

typedef struct SNrRACH_ConfigGeneric
{
	uint8	prach_ConfigurationIndex;
    uint32	msg1_FDM;						// one(0), two(1), four(2), eight(3)
    uint16	msg1_FrequencyStart;
    uint8	zeroCorrelationZoneConfig;
    int16	preambleReceivedTargetPower;
    uint32	preambleTransMax;				// n3(0), n4(1), n5(2), n6(3), n7(4), n8(5), n10(6), n20(7), n50(8), n100(9), n200(10)
    uint32	powerRampingStep;				// dB0(0), dB2(1), dB4(2), dB6(3)
    uint32	ra_ResponseWindow;				// sl1(0), sl2(1), sl4(2), sl8(3), sl10(4), sl20(5), sl40(6), sl80(7)
} TNrRACH_ConfigGeneric;

typedef struct SNrSI_RequestConfig_rach_OccasionsSI
{
    TNrRACH_ConfigGeneric	rach_ConfigSI;
	uint32					ssb_perRACH_Occasion;
} TNrSI_RequestConfig_rach_OccasionsSI;

typedef struct SNrSI_RequestResources
{
	uint8	ra_PreambleStartIndex;
    uint8*	pRa_AssociationPeriodIndex;
    uint8*	pRa_ssb_OccasionMaskIndex;
} TNrSI_RequestResources;

typedef struct SNrSI_RequestConfig
{
	TNrSI_RequestConfig_rach_OccasionsSI*	pRach_OccasionsSI;
    uint32*									pSi_RequestPeriod;
	uint32									si_RequestResourcesCount;
	TNrSI_RequestResources*					pSi_RequestResources;
} TNrSI_RequestConfig;

typedef struct SNrSI_SchedulingInfo
{
    uint32					schedulingInfoListCount;
    TNrSchedulingInfo*		pSchedulingInfoList;
    uint32					si_WindowLength;
    TNrSI_RequestConfig*	pSi_RequestConfig;
    TNrSI_RequestConfig*	pSi_RequestConfigSUL;
	TBitString*				pSystemInformationAreaID;
} TNrSI_SchedulingInfo;

typedef struct SNrBWP
{
	uint16	locationAndBandwidth;
    uint32	subcarrierSpacing;
    uint32*	pCyclicPrefix;			// extended(0)
} TNrBWP;

typedef struct SNrNS_PmaxValue
{
	int8*	pAdditionalPmax;
    uint8	additionalSpectrumEmission;
} TNrNS_PmaxValue;

typedef struct SNrMultiBandInfo
{
	uint16*				freqBandIndicatorNR;
	uint32				nr_NS_PmaxListCount;
    TNrNS_PmaxValue*	pNr_NS_PmaxList;
} TNrMultiBandInfo;

typedef struct SNrSCS_SpecificCarrier
{
	uint16	offsetToCarrier;
    uint32	subcarrierSpacing;
    uint16	carrierBandwidth;
    uint16*	pTxDirectCurrentLocation;
} TNrSCS_SpecificCarrier;

typedef struct SNrFrequencyInfoDL_SIB
{
    uint32								frequencyBandListCount;
    TNrMultiBandInfo*					pFrequencyBandList;
    uint16								offsetToPointA;
	uint32								scs_SpecificCarrierListCount;
	TNrSCS_SpecificCarrier*				pScs_SpecificCarrierList;
} TNrFrequencyInfoDL_SIB;

typedef struct SNrControlResourceSet_frequencyDomainResources
{
	uint32	numbits;
    uint8	data[6];
} TNrControlResourceSet_frequencyDomainResources;

typedef struct SNrControlResourceSet_cce_REG_MappingType_interleaved
{
	uint32	reg_BundleSize;
    uint32	interleaverSize;
    uint16*	pShiftIndex;
} TNrControlResourceSet_cce_REG_MappingType_interleaved;

typedef struct SNrControlResourceSet_cce_REG_MappingType
{
	int32 type; // 	interleaved = 1, nonInterleaved = 2

	union
	{
        /* t = 1 */
        TNrControlResourceSet_cce_REG_MappingType_interleaved *interleaved;
        /* t = 2 */
	} u;
} TNrControlResourceSet_cce_REG_MappingType;

typedef struct SNrControlResourceSet_tci_StatesPDCCH_ToAddList
{
	uint32	n;
    uint8	elem[64];
} TNrControlResourceSet_tci_StatesPDCCH_ToAddList;

typedef struct SNrControlResourceSet_tci_StatesPDCCH_ToReleaseList
{
	uint32	n;
    uint8	elem[64];
} TNrControlResourceSet_tci_StatesPDCCH_ToReleaseList;

typedef struct SNrControlResourceSet
{
	uint8													controlResourceSetId;
    TNrControlResourceSet_frequencyDomainResources			frequencyDomainResources;
    uint8													duration;
    TNrControlResourceSet_cce_REG_MappingType				cce_REG_MappingType;
    uint32													precoderGranularity;			// sameAsREG-bundle(0), allContiguousRBs(1)
    TNrControlResourceSet_tci_StatesPDCCH_ToAddList*		pTci_StatesPDCCH_ToAddList;
    TNrControlResourceSet_tci_StatesPDCCH_ToReleaseList*	pTci_StatesPDCCH_ToReleaseList;
    uint32*													pTci_PresentInDCI;				// enabled(0)
	uint16													pdcch_DMRS_ScramblingID;
} TNrControlResourceSet;

typedef struct SNrSearchSpace_monitoringSlotPeriodicityAndOffset
{
	int32 type;

	//	 sl1		= 1,
	//   sl2		= 2,
	//   sl4		= 3,
	//   sl5		= 4,
	//   sl8		= 5,
	//   sl10		= 6,
	//   sl16		= 7,
	//   sl20		= 8,
	//   sl40		= 9,
	//   sl80		= 10,
	//   sl160	= 11,
	//   sl320	= 12,
	//   sl640	= 13,
	//   sl1280	= 14,
	//   sl2560	= 15

	union
	{
		/* t = 1 */
        /* t = 2 */
        int8 sl2;
        /* t = 3 */
        int8 sl4;
        /* t = 4 */
        int8 sl5;
        /* t = 5 */
        int8 sl8;
        /* t = 6 */
        int8 sl10;
        /* t = 7 */
        int8 sl16;
        /* t = 8 */
        int8 sl20;
        /* t = 9 */
        int8 sl40;
        /* t = 10 */
        int8 sl80;
        /* t = 11 */
        int8 sl160;
        /* t = 12 */
        int16 sl320;
        /* t = 13 */
        int16 sl640;
        /* t = 14 */
        int16 sl1280;
        /* t = 15 */
        int16 sl2560;
      } u;
} TNrSearchSpace_monitoringSlotPeriodicityAndOffset;

typedef struct SNrSearchSpace_nrofCandidates
{
	uint32 aggregationLevel1;	// n0(0), n1(1), n2(2), n3(3), n4(4), n5(5), n6(6), n8(7)
    uint32 aggregationLevel2;	// n0(0), n1(1), n2(2), n3(3), n4(4), n5(5), n6(6), n8(7)
    uint32 aggregationLevel4;	// n0(0), n1(1), n2(2), n3(3), n4(4), n5(5), n6(6), n8(7)
    uint32 aggregationLevel8;	// n0(0), n1(1), n2(2), n3(3), n4(4), n5(5), n6(6), n8(7)
    uint32 aggregationLevel16;	// n0(0), n1(1), n2(2), n3(3), n4(4), n5(5), n6(6), n8(7)
} TNrSearchSpace_nrofCandidates;

typedef struct SNrSearchSpace_searchSpaceType_common_dci_Format0_0_AndFormat1_0
{
} TNrSearchSpace_searchSpaceType_common_dci_Format0_0_AndFormat1_0;

typedef struct SNrSearchSpace_searchSpaceType_common_dci_Format2_0_nrofCandidates_SFI
{
	uint32*	pAggregationLevel1;		// n1(0), n2(1)
    uint32*	pAggregationLevel2;		// n1(0), n2(1)
    uint32*	pAggregationLevel4;		// n1(0), n2(1)
    uint32*	pAggregationLevel8;		// n1(0), n2(1)
    uint32*	pAggregationLevel16;	// n1(0), n2(1)
} TNrSearchSpace_searchSpaceType_common_dci_Format2_0_nrofCandidates_SFI;

typedef struct SNrSearchSpace_searchSpaceType_common_dci_Format2_0
{
	TNrSearchSpace_searchSpaceType_common_dci_Format2_0_nrofCandidates_SFI nrofCandidates_SFI;
} TNrSearchSpace_searchSpaceType_common_dci_Format2_0;

typedef struct SNrSearchSpace_searchSpaceType_common_dci_Format2_1
{
} TNrSearchSpace_searchSpaceType_common_dci_Format2_1;

typedef struct SNrSearchSpace_searchSpaceType_common_dci_Format2_2
{
} TNrSearchSpace_searchSpaceType_common_dci_Format2_2;

typedef struct SNrSearchSpace_searchSpaceType_common_dci_Format2_3
{
	uint32*	pDummy1;	// sl1(0), sl2(1), sl4(2), sl5(3), sl8(4), sl10(5), sl16(6), sl20(7)
    uint32	dummy2;		// n1(0), n2(1)
} TNrSearchSpace_searchSpaceType_common_dci_Format2_3;

typedef struct SNrSearchSpace_searchSpaceType_common
{
	TNrSearchSpace_searchSpaceType_common_dci_Format0_0_AndFormat1_0*	pDci_Format0_0_AndFormat1_0;
    TNrSearchSpace_searchSpaceType_common_dci_Format2_0*				pDci_Format2_0;
    TNrSearchSpace_searchSpaceType_common_dci_Format2_1*				pDci_Format2_1;
    TNrSearchSpace_searchSpaceType_common_dci_Format2_2*				pDci_Format2_2;
    TNrSearchSpace_searchSpaceType_common_dci_Format2_3*				pDci_Format2_3;
} TNrSearchSpace_searchSpaceType_common;

typedef struct SNrSearchSpace_searchSpaceType_ue_Specific
{
	uint32	dci_Formats;	// formats0-0-And-1-0(0), formats0-1-And-1-1(1)
} TNrSearchSpace_searchSpaceType_ue_Specific;

typedef struct SNrSearchSpace_searchSpaceType
{
	int32 type; //	common = 1,	ue_specific = 2

	union
	{
        /* t = 1 */
        TNrSearchSpace_searchSpaceType_common *common;
        /* t = 2 */
        TNrSearchSpace_searchSpaceType_ue_Specific *ue_Specific;
	} u;
} TNrSearchSpace_searchSpaceType;

typedef struct SNrSearchSpace
{
	uint8												searchSpaceId;
    uint8*												pControlResourceSetId;
    TNrSearchSpace_monitoringSlotPeriodicityAndOffset*	pMonitoringSlotPeriodicityAndOffset;
    uint16*												pDuration;
    TBitString*											pMonitoringSymbolsWithinSlot;
    TNrSearchSpace_nrofCandidates*						pNrofCandidates;
    TNrSearchSpace_searchSpaceType*						pSearchSpaceType;
} TNrSearchSpace;

typedef struct SNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS15KHZoneT
{
	uint32	n;
    uint16	elem[4];
} TNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS15KHZoneT;

typedef struct SNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS30KHZoneT_SCS15KHZhalfT
{
	uint32	n;
    uint16	elem[4];
} TNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS30KHZoneT_SCS15KHZhalfT;

typedef struct SNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS60KHZoneT_SCS30KHZhalfT_SCS15KHZquarterT
{
	uint32	n;
    uint16	elem[4];
} TNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS60KHZoneT_SCS30KHZhalfT_SCS15KHZquarterT;

typedef struct SNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZoneT_SCS60KHZhalfT_SCS30KHZquarterT_SCS15KHZoneEighthT
{
	uint32	n;
    uint16	elem[4];
} TNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZoneT_SCS60KHZhalfT_SCS30KHZquarterT_SCS15KHZoneEighthT;

typedef struct SNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZhalfT_SCS60KHZquarterT_SCS30KHZoneEighthT_SCS15KHZoneSixteenthT
{
	uint32	n;
    uint16	elem[4];
} TNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZhalfT_SCS60KHZquarterT_SCS30KHZoneEighthT_SCS15KHZoneSixteenthT;

typedef struct SNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZquarterT_SCS60KHZoneEighthT_SCS30KHZoneSixteenthT
{
	uint32	n;
    uint16	elem[4];
} TNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZquarterT_SCS60KHZoneEighthT_SCS30KHZoneSixteenthT;

typedef struct SNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZoneEighthT_SCS60KHZoneSixteenthT
{
	uint32	n;
    uint16	elem[4];
} TNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZoneEighthT_SCS60KHZoneSixteenthT;

typedef struct SNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZoneSixteenthT
{
	uint32	n;
    uint16	elem[4];
} TNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZoneSixteenthT;

typedef struct SNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO
{
	int32 type;
//	sCS15KHZoneT = 1,
//	sCS30KHZoneT_SCS15KHZhalfT = 2,
//	sCS60KHZoneT_SCS30KHZhalfT_SCS15KHZquarterT = 3,
//	sCS120KHZoneT_SCS60KHZhalfT_SCS30KHZquarterT_SCS15KHZoneEighthT = 4,
//	sCS120KHZhalfT_SCS60KHZquarterT_SCS30KHZoneEighthT_SCS15KHZoneSixteenthT = 5,
//	sCS120KHZquarterT_SCS60KHZoneEighthT_SCS30KHZoneSixteenthT = 6,
//	sCS120KHZoneEighthT_SCS60KHZoneSixteenthT = 7,
//	sCS120KHZoneSixteenthT = 8
	union
	{
		/* t = 1 */
        TNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS15KHZoneT *sCS15KHZoneT;
        /* t = 2 */
        TNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS30KHZoneT_SCS15KHZhalfT *sCS30KHZoneT_SCS15KHZhalfT;
        /* t = 3 */
        TNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS60KHZoneT_SCS30KHZhalfT_SCS15KHZquarterT *sCS60KHZoneT_SCS30KHZhalfT_SCS15KHZquarterT;
        /* t = 4 */
        TNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZoneT_SCS60KHZhalfT_SCS30KHZquarterT_SCS15KHZoneEighthT *sCS120KHZoneT_SCS60KHZhalfT_SCS30KHZquarterT_SCS15KHZoneEighthT;
        /* t = 5 */
        TNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZhalfT_SCS60KHZquarterT_SCS30KHZoneEighthT_SCS15KHZoneSixteenthT *sCS120KHZhalfT_SCS60KHZquarterT_SCS30KHZoneEighthT_SCS15KHZoneSixteenthT;
        /* t = 6 */
        TNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZquarterT_SCS60KHZoneEighthT_SCS30KHZoneSixteenthT *sCS120KHZquarterT_SCS60KHZoneEighthT_SCS30KHZoneSixteenthT;
        /* t = 7 */
        TNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZoneEighthT_SCS60KHZoneSixteenthT *sCS120KHZoneEighthT_SCS60KHZoneSixteenthT;
        /* t = 8 */
        TNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZoneSixteenthT *sCS120KHZoneSixteenthT;
	} u;
} TNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO;

typedef struct SNrPDCCH_ConfigCommon
{
    uint8*														pControlResourceSetZero;
    TNrControlResourceSet*										pCommonControlResourceSet;
    uint8*														pSearchSpaceZero;
    uint32														commonSearchSpaceListCount;
    TNrSearchSpace*												pCommonSearchSpaceList;
    uint8*														pSearchSpaceSIB1;
    uint8*														pSearchSpaceOtherSystemInformation;
    uint8*														pPagingSearchSpace;
    uint8*														pRa_SearchSpace;
	TNrPDCCH_ConfigCommon_firstPDCCH_MonitoringOccasionOfPO*	pFirstPDCCH_MonitoringOccasionOfPO;
} TNrPDCCH_ConfigCommon;

typedef struct SNrBWP_DownlinkCommon_pdcch_ConfigCommon
{
	int32 type;
	union
	{
		/* t = 1 */
        /* t = 2 */
        TNrPDCCH_ConfigCommon *setup;
	} u;
} TNrBWP_DownlinkCommon_pdcch_ConfigCommon;

typedef struct SNrPDSCH_TimeDomainResourceAllocation
{
	uint8*	pK0;
    uint32	mappingType;	// typeA(0), typeB(1)
    uint8	startSymbolAndLength;
} TNrPDSCH_TimeDomainResourceAllocation;

typedef struct SNrPDSCH_ConfigCommon
{
	uint32									pdsch_TimeDomainAllocationListCount;
	TNrPDSCH_TimeDomainResourceAllocation*	pPdsch_TimeDomainAllocationList;
} TNrPDSCH_ConfigCommon;

typedef struct SNrBWP_DownlinkCommon_pdsch_ConfigCommon
{
	int32	type;
	union
	{
		/* t = 1 */
        /* t = 2 */
        TNrPDSCH_ConfigCommon *setup;
	} u;
} TNrBWP_DownlinkCommon_pdsch_ConfigCommon;

typedef struct SNrBWP_DownlinkCommon
{
	TNrBWP										genericParameters;
    TNrBWP_DownlinkCommon_pdcch_ConfigCommon*	pPdcch_ConfigCommon;
    TNrBWP_DownlinkCommon_pdsch_ConfigCommon*	pPdsch_ConfigCommon;
} TNrBWP_DownlinkCommon;

typedef struct SNrBCCH_Config
{
	uint32	modificationPeriodCoeff;	// n2(0), n4(1), n8(2), n16(3)
} TNrBCCH_Config;

typedef struct SNrPCCH_Config_nAndPagingFrameOffset
{
	int32 type;
//	oneT = 1,
//	halfT = 2,
//	quarterT = 3,
//	oneEighthT = 4,
//	oneSixteenthT = 5
	union
	{
		/* t = 1 */
        /* t = 2 */
        uint8 halfT;
        /* t = 3 */
        uint8 quarterT;
        /* t = 4 */
        uint8 oneEighthT;
        /* t = 5 */
        uint8 oneSixteenthT;
	} u;
} TNrPCCH_Config_nAndPagingFrameOffset;

typedef struct SNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS15KHZoneT
{
	uint32	n;
    uint16	elem[4];
} TNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS15KHZoneT;

typedef struct SNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS30KHZoneT_SCS15KHZhalfT
{
	uint32	n;
    uint16	elem[4];
} TNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS30KHZoneT_SCS15KHZhalfT;

typedef struct SNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS60KHZoneT_SCS30KHZhalfT_SCS15KHZquarterT
{
	uint32	n;
    uint16	elem[4];
} TNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS60KHZoneT_SCS30KHZhalfT_SCS15KHZquarterT;

typedef struct SNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZoneT_SCS60KHZhalfT_SCS30KHZquarterT_SCS15KHZoneEighthT
{
	uint32	n;
    uint16	elem[4];
} TNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZoneT_SCS60KHZhalfT_SCS30KHZquarterT_SCS15KHZoneEighthT;

typedef struct SNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZhalfT_SCS60KHZquarterT_SCS30KHZoneEighthT_SCS15KHZoneSixteenthT
{
	uint32	n;
    uint16	elem[4];
} TNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZhalfT_SCS60KHZquarterT_SCS30KHZoneEighthT_SCS15KHZoneSixteenthT;

typedef struct SNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZquarterT_SCS60KHZoneEighthT_SCS30KHZoneSixteenthT
{
	uint32	n;
    uint16	elem[4];
} TNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZquarterT_SCS60KHZoneEighthT_SCS30KHZoneSixteenthT;

typedef struct SNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZoneEighthT_SCS60KHZoneSixteenthT
{
	uint32	n;
    uint16	elem[4];
} TNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZoneEighthT_SCS60KHZoneSixteenthT;

typedef struct SNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZoneSixteenthT
{
	uint32	n;
    uint16	elem[4];
} TNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZoneSixteenthT;

typedef struct SNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO
{
	int32 type;
	union
	{
		/* t = 1 */
        TNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS15KHZoneT *sCS15KHZoneT;
        /* t = 2 */
        TNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS30KHZoneT_SCS15KHZhalfT *sCS30KHZoneT_SCS15KHZhalfT;
        /* t = 3 */
        TNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS60KHZoneT_SCS30KHZhalfT_SCS15KHZquarterT *sCS60KHZoneT_SCS30KHZhalfT_SCS15KHZquarterT;
        /* t = 4 */
        TNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZoneT_SCS60KHZhalfT_SCS30KHZquarterT_SCS15KHZoneEighthT *sCS120KHZoneT_SCS60KHZhalfT_SCS30KHZquarterT_SCS15KHZoneEighthT;
        /* t = 5 */
        TNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZhalfT_SCS60KHZquarterT_SCS30KHZoneEighthT_SCS15KHZoneSixteenthT *sCS120KHZhalfT_SCS60KHZquarterT_SCS30KHZoneEighthT_SCS15KHZoneSixteenthT;
        /* t = 6 */
        TNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZquarterT_SCS60KHZoneEighthT_SCS30KHZoneSixteenthT *sCS120KHZquarterT_SCS60KHZoneEighthT_SCS30KHZoneSixteenthT;
        /* t = 7 */
        TNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZoneEighthT_SCS60KHZoneSixteenthT *sCS120KHZoneEighthT_SCS60KHZoneSixteenthT;
        /* t = 8 */
        TNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO_sCS120KHZoneSixteenthT *sCS120KHZoneSixteenthT;
	} u;
} TNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO;

typedef struct SNrPCCH_Config
{
	uint32												defaultPagingCycle;
    TNrPCCH_Config_nAndPagingFrameOffset				nAndPagingFrameOffset;
    uint32												ns;									// four(0), two(1), one(2)
    TNrPCCH_Config_firstPDCCH_MonitoringOccasionOfPO*	pFirstPDCCH_MonitoringOccasionOfPO;
} TNrPCCH_Config;

typedef struct SNrDownlinkConfigCommonSIB
{
    TNrFrequencyInfoDL_SIB	frequencyInfoDL;
    TNrBWP_DownlinkCommon	initialDownlinkBWP;
    TNrBCCH_Config			bcch_Config;
	TNrPCCH_Config			pcch_Config;
} TNrDownlinkConfigCommonSIB;

typedef struct SNrFrequencyInfoUL_SIB_scs_SpecificCarrier
{
	uint16	offsetToCarrier;
    uint32	subcarrierSpacing;
    uint16	carrierBandwidth;
    uint16*	pTxDirectCurrentLocation;
} TNrFrequencyInfoUL_SIB_scs_SpecificCarrier;

typedef struct SNrFrequencyInfoUL_SIB
{
	uint32											frequencyBandListCount;
	TNrMultiBandInfo*								pFrequencyBandList;
    uint32*											pAbsoluteFrequencyPointA;
    uint32											scs_SpecificCarrierListCount;
    TNrFrequencyInfoUL_SIB_scs_SpecificCarrier*		pScs_SpecificCarrierList;
    uint8*											pP_Max;
	uint32*											pFrequencyShift7p5khz;	// true(0)
} TNrFrequencyInfoUL_SIB;

typedef struct SNrRACH_ConfigCommon_ssb_perRACH_OccasionAndCB_PreamblesPerSSB
{
	int type;
//   oneEighth = 1,
//   oneFourth = 2,
//   oneHalf = 3,
//   one = 4,
//   two = 5,
//   four = 6,
//   eight = 7,
//   sixteen = 8
	union
	{
		/* t = 1 */
		uint32	oneEighth;	// n4(0), n8(1), n12(2), n16(3), n20(4), n24(5), n28(6), n32(7), n36(8), n40(9), n44(10), n48(11), n52(12), n56(13), n60(14), n64(15)
        /* t = 2 */
        uint32	oneFourth;	// n4(0), n8(1), n12(2), n16(3), n20(4), n24(5), n28(6), n32(7), n36(8), n40(9), n44(10), n48(11), n52(12), n56(13), n60(14), n64(15)
        /* t = 3 */
        uint32	oneHalf;	// n4(0), n8(1), n12(2), n16(3), n20(4), n24(5), n28(6), n32(7), n36(8), n40(9), n44(10), n48(11), n52(12), n56(13), n60(14), n64(15)
        /* t = 4 */
        uint32	one;		// n4(0), n8(1), n12(2), n16(3), n20(4), n24(5), n28(6), n32(7), n36(8), n40(9), n44(10), n48(11), n52(12), n56(13), n60(14), n64(15)
        /* t = 5 */
        uint32	two;		// n4(0), n8(1), n12(2), n16(3), n20(4), n24(5), n28(6), n32(7)		
        /* t = 6 */
        uint8	four;
        /* t = 7 */
        uint8	eight;
        /* t = 8 */
        uint8	sixteen;
	} u;
} TNrRACH_ConfigCommon_ssb_perRACH_OccasionAndCB_PreamblesPerSSB;

typedef struct SNrRACH_ConfigCommon_groupBconfigured
{
	uint32	ra_Msg3SizeGroupA;				// b56(0), b144(1), b208(2), b256(3), b282(4), b480(5), b640(6), b800(7), b1000(8), 
											// b72(9), spare6(10), spare5(11), spare4(12), spare3(13), spare2(14), spare1(15)
    uint32	messagePowerOffsetGroupB;		// minusinfinity(0), dB0(1), dB5(2), dB8(3), dB10(4), dB12(5), dB15(6), dB18(7)
    uint8	numberOfRA_PreamblesGroupA;
} TNrRACH_ConfigCommon_groupBconfigured;

enum SNrRACH_ConfigCommon_prach_RootSequenceIndexEnum
{
	l839 = 1,
	l139 = 2
};

typedef struct SNrRACH_ConfigCommon_prach_RootSequenceIndex
{
	int32	type;
	union
	{
		/* t = 1 */
		uint16*	l839;
		/* t = 2 */
		uint8*	l139;
	} u;
} TNrRACH_ConfigCommon_prach_RootSequenceIndex;

typedef struct SNrRACH_ConfigCommon
{
	TNrRACH_ConfigGeneric											rach_ConfigGeneric;
    uint8															totalNumberOfRA_Preambles;
    TNrRACH_ConfigCommon_ssb_perRACH_OccasionAndCB_PreamblesPerSSB*	pSsb_perRACH_OccasionAndCB_PreamblesPerSSB;
    TNrRACH_ConfigCommon_groupBconfigured*							pGroupBconfigured;
    uint32															ra_ContentionResolutionTimer;
    uint8*															pRsrp_ThresholdSSB;
    uint8*															pRsrp_ThresholdSSB_SUL;
	TNrRACH_ConfigCommon_prach_RootSequenceIndex					prach_RootSequenceIndex;
	uint32*															pMsg1_SubcarrierSpacing;
    uint32															restrictedSetConfig;		// unrestrictedSet(0), restrictedSetTypeA(1), restrictedSetTypeB(2)
	uint32*															pMsg3_transformPrecoder;	// enabled(0)
} TNrRACH_ConfigCommon;

typedef struct SNrBWP_UplinkCommon_rach_ConfigCommon
{
	int32	type;
	union
	{
		TNrRACH_ConfigCommon				*setup;
	} u;
} TNrBWP_UplinkCommon_rach_ConfigCommon;

typedef struct SNrPUSCH_TimeDomainResourceAllocation
{
	int8*		k2;
	uint32		mappingType;			// typeA(0), typeB(1)
	uint8		startSymbolAndLength;
} TNrPUSCH_TimeDomainResourceAllocation;

typedef struct SNrPUSCH_ConfigCommon
{
	uint32*									pGroupHoppingEnabledTransformPrecoding;	// enabled(0)
	uint32									pusch_TimeDomainAllocationListCount;
	TNrPUSCH_TimeDomainResourceAllocation*	pPusch_TimeDomainAllocationList;
	int8*									pMsg3_DeltaPreamble;
    int16*									pP0_NominalWithGrant;
} TNrPUSCH_ConfigCommon;

typedef struct SNrBWP_UplinkCommon_pusch_ConfigCommon
{
	int32	type;
// release 1
// setup 2
	union
	{
		TNrPUSCH_ConfigCommon				*setup;
	} u;
} TNrBWP_UplinkCommon_pusch_ConfigCommon;

typedef struct SNrPUCCH_ConfigCommon
{
	uint8*	pPucch_ResourceCommon;
    uint32	pucch_GroupHopping;		// neither(0), enable(1), disable(2)
    uint16*	pHoppingId;
    int16*	pP0_nominal;
} TNrPUCCH_ConfigCommon;

typedef struct SNrBWP_UplinkCommon_pucch_ConfigCommon
{
	int32	type;
//	release 1
//  setup 2

	union
	{
         /* t = 1 */
         /* t = 2 */
		TNrPUCCH_ConfigCommon				*setup;
	} u;
} TNrBWP_UplinkCommon_pucch_ConfigCommon;

typedef struct SNrBWP_UplinkCommon
{
	TNrBWP									genericParameters;
	TNrBWP_UplinkCommon_rach_ConfigCommon*	pRach_ConfigCommon;
	TNrBWP_UplinkCommon_pusch_ConfigCommon*	pPusch_ConfigCommon;
	TNrBWP_UplinkCommon_pucch_ConfigCommon*	pPucch_ConfigCommon;
} TNrBWP_UplinkCommon;

typedef struct SNrUplinkConfigCommonSIB
{
	TNrFrequencyInfoUL_SIB	frequencyInfoUL;
	TNrBWP_UplinkCommon		initialUplinkBWP;
    uint32					timeAlignmentTimerCommon;
} TNrUplinkConfigCommonSIB;

typedef struct SNrServingCellConfigCommonSIB_ssb_PositionsInBurst
{
	TBitString	inOneGroup;
	TBitString*	pGroupPresence;
} TNrServingCellConfigCommonSIB_ssb_PositionsInBurst;

typedef struct SNrTDD_UL_DL_Pattern
{
	uint32	dl_UL_TransmissionPeriodicity;			// ms0p5(0), ms0p625(1), ms1(2), ms1p25(3), ms2(4), ms2p5(5), ms5(6), ms10(7)
    uint16	nrofDownlinkSlots;
    uint8	nrofDownlinkSymbols;
    uint16	nrofUplinkSlots;
    uint8	nrofUplinkSymbols;
	uint32*	pDl_UL_TransmissionPeriodicity_v1530;	// ms3(0), ms4(1)
} TNrTDD_UL_DL_Pattern;

typedef struct SNrTDD_UL_DL_ConfigCommon
{
	uint32					referenceSubcarrierSpacing;
	TNrTDD_UL_DL_Pattern	pattern1;
    TNrTDD_UL_DL_Pattern*	pPattern2;
} TNrTDD_UL_DL_ConfigCommon;

typedef struct SNrServingCellConfigCommonSIB
{
	TNrDownlinkConfigCommonSIB								downlinkConfigCommon;
	TNrUplinkConfigCommonSIB*								pUplinkConfigCommon;
	TNrUplinkConfigCommonSIB*								pSupplementaryUplink;
	uint32*													pN_TimingAdvanceOffset;		// n0(0), n25600(1), n39936(2)
    TNrServingCellConfigCommonSIB_ssb_PositionsInBurst		ssb_PositionsInBurst;
    uint32													ssb_PeriodicityServingCell;	// ms5(0), ms10(1), ms20(2), ms40(3), ms80(4), ms160(5)
	TNrTDD_UL_DL_ConfigCommon*								pTdd_UL_DL_ConfigurationCommon;
    uint8													ss_PBCH_BlockPower;
} TNrServingCellConfigCommonSIB;

typedef struct SNrUE_TimersAndConstants
{
	uint32		t300;	// ms100(0), ms200(1), ms300(2), ms400(3), ms600(4), ms1000(5), ms1500(6), ms2000(7)
    uint32		t301;	// ms100(0), ms200(1), ms300(2), ms400(3), ms600(4), ms1000(5), ms1500(6), ms2000(7)
	uint32		t310;	// ms0(0), ms50(1), ms100(2), ms200(3), ms500(4), ms1000(5), ms2000(6)
	uint32		n310;	// n1(0), n2(1), n3(2), n4(3), n6(4), n8(5), n10(6), n20(7)
	uint32		t311;	// ms1000(0), ms3000(1), ms5000(2), ms10000(3), ms15000(4), ms20000(5), ms30000(6)
	uint32		n311;	// n1(0), n2(1), n3(2), n4(3), n5(4), n6(5), n8(6), n10(7)
	uint32		t319;	// ms100(0), ms200(1), ms300(2), ms400(3), ms600(4), ms1000(5), ms1500(6), ms2000(7)
} TNrUE_TimersAndConstants;

typedef struct SNrUAC_BarringPerCat
{
	uint8	accessCategory;
	uint8	uac_barringInfoSetIndex;
} TNrUAC_BarringPerCat;

typedef struct SNrUAC_BarringPerPLMN_uac_ACBarringListType_uac_ImplicitACBarringList
{
	uint32	n;
    uint8	elem[63];
} TNrUAC_BarringPerPLMN_uac_ACBarringListType_uac_ImplicitACBarringList;

typedef struct SNrUAC_BarringPerPLMN_uac_ACBarringListType
{
	uint32	type;
// uac_ImplicitACBarringList 1
// uac_ExplicitACBarringList 2
	TNrUAC_BarringPerPLMN_uac_ACBarringListType_uac_ImplicitACBarringList*	pUac_ImplicitACBarringList;
	uint32																	uac_ExplicitACBarringListCount;
	TNrUAC_BarringPerCat*													pUac_ExplicitACBarringList;
} TNrUAC_BarringPerPLMN_uac_ACBarringListType;

typedef struct SNrUAC_BarringPerPLMN
{
	uint8											plmn_IdentityIndex;
	TNrUAC_BarringPerPLMN_uac_ACBarringListType*	pUac_ACBarringListType;
} TNrUAC_BarringPerPLMN;

typedef struct SNrUAC_BarringInfoSet
{
	uint32		uac_BarringFactor;				// p00(0), p05(1), p10(2), p15(3), p20(4), p25(5), p30(6), p40(7), p50(8), p60(9), p70(10), p75(11), p80(12), p85(13), p90(14), p95(15)
	uint32		uac_BarringTime;				// s4(0), s8(1), s16(2), s32(3), s64(4), s128(5), s256(6), s512(7)
	TBitString	uac_BarringForAccessIdentity;
} TNrUAC_BarringInfoSet;

typedef struct SNrSIB1_uac_BarringInfo_uac_AccessCategory1_SelectionAssistanceInfo_individualPLMNList
{
	uint32		n;
	uint32		elem[12];
} TNrSIB1_uac_BarringInfo_uac_AccessCategory1_SelectionAssistanceInfo_individualPLMNList;

typedef struct SNrSIB1_uac_BarringInfo_uac_AccessCategory1_SelectionAssistanceInfo
{
	int32	type;
// plmnCommon 1
// individualPLMNList 2
	union
	{
		uint32*																					pPlmnCommon;			// a = 0, b = 1, c = 2
		TNrSIB1_uac_BarringInfo_uac_AccessCategory1_SelectionAssistanceInfo_individualPLMNList*	pindividualPLMNList;
	} u;
} TNrSIB1_uac_BarringInfo_uac_AccessCategory1_SelectionAssistanceInfo;

typedef struct SNrSIB1_uac_BarringInfo
{
	uint32																	uac_BarringForCommonCount;
	TNrUAC_BarringPerCat*													pUac_BarringForCommon;
    uint32																	uac_BarringPerPLMN_ListCount;
    TNrUAC_BarringPerPLMN*													pUac_BarringPerPLMN_List;
    uint32																	uac_BarringInfoSetListCount;
    TNrUAC_BarringInfoSet*													pUac_BarringInfoSetList;
    TNrSIB1_uac_BarringInfo_uac_AccessCategory1_SelectionAssistanceInfo*	pUac_AccessCategory1_SelectionAssistanceInfo;
} TNrSIB1_uac_BarringInfo;

typedef struct SSIB1_nonCriticalExtension
{
	uint8	__dummy__;
} TSIB1_nonCriticalExtension;

typedef struct SNrSib1
{
	TNrSIB1CellSelectionInfo*		pCellSelectionInfo;
    TNrCellAccessRelatedInfo		cellAccessRelatedInfo;
    TNrConnEstFailureControl*		pConnEstFailureControl;
    TNrSI_SchedulingInfo*			pSi_SchedulingInfo;
    TNrServingCellConfigCommonSIB*	pServingCellConfigCommon;
    uint32*							pIms_EmergencySupport;		// 0 = true
    uint32*							pECallOverIMS_Support;		// 0 = true
    TNrUE_TimersAndConstants*		pUe_TimersAndConstants;
    TNrSIB1_uac_BarringInfo*		pUac_BarringInfo;
    uint32*							pUseFullResumeID;			// 0 = true
	TDynOctStr*						pLateNonCriticalExtension;
	TSIB1_nonCriticalExtension*		pNonCriticalExtension;
} TNrSib1;

//==========================================
// System Information Block 1 Decoding Block
//==========================================
typedef struct SNrSib1Decode
{
	uint8			blockLength;
	uint8			k_ssb;
	uint8			AL;
	uint8			Candidate;
	uint8			DCI_type;
	uint8			DCI_length;
	uint8   		DCI[6];
} TNrSib1Decode;

typedef struct SNrLayer3Info
{
	bool		status;	// true if able to decode, false otherwise
	eIblockType type;
	union
	{
		TNrMib			*pMib;
		TNrSib1			*pSib1;
		TNrSib1Decode	*pSib1Decode;
	} l3Msg;
} TNrLayer3Info;



#ifdef __cplusplus
} // extern "C" {
#endif

#endif // __PCTEL_SGAPI_BCCH_NR_TYPES_BA01E2FA_F825_496E_9020_57E25002645F_H__
