#ifndef __BCH_L3_SIB5_TYPES_H__B28E4520_5F3B_4ADD_8709_BFEC52E7F166__
#define __BCH_L3_SIB5_TYPES_H__B28E4520_5F3B_4ADD_8709_BFEC52E7F166__

#include "BCHL3CommonTypes.h"

#pragma pack(push)
#pragma pack(1)

#ifdef __cplusplus
extern "C" {
#endif

	typedef char int8;
	typedef unsigned char uint8;
	typedef short int int16;
	typedef unsigned short int uint16;
	typedef int int32;
	typedef unsigned int uint32;
	typedef unsigned __int64 uint64;

	////////////////////////////
	// Full SIB5 Structures:
	////////////////////////////
	enum eDivisionDuplesMode
	{
		eFDD = 1,
		eTDD = 2
	};

	typedef struct tSecondaryCpichInfo 
	{
	  uint8* pSsecondaryDlScramblingCode;	// Optional
	  uint8 channelisationCode;
   } sSecondaryCpichInfo;

	enum eSF256AndCodeNumber
	{
		eSF256AndCodeNumberSf4 = 1,
		eSF256AndCodeNumberSf8 = 2,
		eSF256AndCodeNumberSf16 = 3,
		eSF256AndCodeNumberSf32 = 4,
		eSF256AndCodeNumberSf64  = 5,
		eSF256AndCodeNumberSf128 = 6,
		eSF256AndCodeNumberSf256 = 7
	};

	typedef struct tSF256AndCodeNumber 
	{
		eSF256AndCodeNumber type;
		union 
		{
			uint8 sf4;		/* type = 1 */
			uint8 sf8;		/* type = 2 */
			uint8 sf16;		/* type = 3 */
			uint8 sf32;		/* type = 4 */
			uint8 sf64;		/* type = 5 */
			uint8 sf128;	/* type = 6 */
			uint8 sf256;	/* type = 7 */
		} info;
	} sSF256AndCodeNumber;

	enum eRepetitionPeriod
	{
		eRPlengthAndOffset1 = 1,
		eRPlengthAndOffset2 = 2,
		eRPlengthAndOffset4 = 3,
		eRPlengthAndOffset8 = 4,
		eRPlengthAndOffset16 = 5,
		eRPlengthAndOffset32 = 6,
		eRPlengthAndOffset64 = 7
	};

	typedef struct tRepetitionPeriodLengthAndOffsetRepetitionPeriod
	{
		uint8 length;
		uint8 offset;
	} sRepetitionPeriodLengthAndOffsetRepetitionPeriod;

	typedef struct tRepetitionPeriodLengthAndOffset 
	{
		eRepetitionPeriod type;
		union 
		{
			uint8 repetitionPeriod2;												/* type = 2 */
			sRepetitionPeriodLengthAndOffsetRepetitionPeriod* pRepetitionPeriod4;	/* type = 3 */
			sRepetitionPeriodLengthAndOffsetRepetitionPeriod* pRepetitionPeriod8;	/* type = 4 */
			sRepetitionPeriodLengthAndOffsetRepetitionPeriod* pRepetitionPeriod16;	/* type = 5 */
			sRepetitionPeriodLengthAndOffsetRepetitionPeriod* pRepetitionPeriod32;	/* type = 6 */
			sRepetitionPeriodLengthAndOffsetRepetitionPeriod* pRepetitionPeriod64;	/* type = 7 */
		} data;
	} sRepetitionPeriodLengthAndOffset;

	typedef struct tCommonTimeslotInfoSCCPCH
	{
		uint32 secondInterleavingMode;
		uint32* pTfciCoding;												// Optional
		uint32 puncturingLimit;
		sRepetitionPeriodLengthAndOffset* pRepetitionPeriodLengthAndOffset;	// Optional
	} sCommonTimeslotInfoSCCPCH;

	enum eBurstType
	{
		eBurstType1 = 1,
		eBurstType2 = 2,
		eBurstType3 = 3
	};

	enum eMidambleAllocationMode
	{
		eDefaultMidamble = 1,
		eCommonMidamble = 2,
		eUeSpecificMidamble = 3
	};

	typedef struct tMidambleAllocationMode
	{
		eMidambleAllocationMode type;
		union
		{
			uint8 ueSpecificMidamble; // type 3 only
		} allocationMode;
	} sMidambleAllocationMode;
	
	typedef struct tMidambleShiftAndBurstType1
	{
		uint32 midambleConfigurationBurstType1and3;
		sMidambleAllocationMode midambleAllocationMode;
	} sMidambleShiftAndBurstType1;

   typedef struct tMidambleShiftAndBurstType2
	{
		uint32 midambleConfigurationBurstType2;
		sMidambleAllocationMode midambleAllocationMode;
	} sMidambleShiftAndBurstType2;

	enum eType3MidAllocationMode
	{
		eType3DefaultMidamble = 1,
		eType3UeSpecificMidamble = 2
	};

	typedef struct tType3MidambleAllocationMode 
	{
		eType3MidAllocationMode type;
		union 
		{
			uint8 ueSpecificMidamble; // type 2 only
		} allocationMode;
	} sType3MidambleAllocationMode;

   typedef struct tMidambleShiftAndBurstType3
	{
		uint32 midambleConfigurationBurstType1and3;
		sType3MidambleAllocationMode midambleAllocationMode;
	} sMidambleShiftAndBurstType3;

	typedef struct tMidambleShiftAndBurstType
	{
		eBurstType type;
		union
		{
			sMidambleShiftAndBurstType1* pType1;
			sMidambleShiftAndBurstType2* pType2;
			sMidambleShiftAndBurstType3* pType3;
		} burstType;
	} sMidambleShiftAndBurstType;

   typedef struct tIndividualTimeslotInfo
	{
		  uint8 timeslotNumber;
		  bool tfciExistence;
		  sMidambleShiftAndBurstType midambleShiftAndBurstType;
	} sIndividualTimeslotInfo;

	typedef struct tSccphChannelisationCodeList
	{
		uint32 n;	// init to zero before using
		uint32 elem[16];
	} sSccphChannelisationCodeList;

	enum eSysInfoType5ModeSpecificInfo
	{
		eSysInfoType5ModeSpecificInfoFDD = 1,
		eSysInfoType5ModeSpecificInfoTDD = 2
	};

	typedef struct tSysInfoType5ModeSpecificInfoFDD
	{
		int8 aichPowerOffset;
	} sSysInfoType5ModeSpecificInfoFDD;

	enum eCommonDynamicTfInfoRlcSizeTDDcommon
	{
		eCommonDynamicTfInfoRlcSizeTDDcommonBitModeRlcSizeInfo = 1,
		eCommonDynamicTfInfoRlcSizeTDDcommonOctetModeRlcSizeInfoType1 = 2
	};

	enum eBitModeRlcSizeInfo
	{
		eBitModeRlcSizeInfosizeType1 = 1,
		eBitModeRlcSizeInfosizeType2 = 2,
		eBitModeRlcSizeInfosizeType3 = 3, 
		eBitModeRlcSizeInfosizeType4 = 4
	};
		
	typedef struct tBitModeRLCSizeInfoSizeType
	{
		uint8 part1;
		uint8* pPart2;		// Optional
	} sBitModeRLCSizeInfoSizeType;

	typedef struct tBitModeRlcSizeInfo
	{
		eBitModeRlcSizeInfo type;
		union 
		{
			uint8 sizeType1;							/* type = 1 */
			sBitModeRLCSizeInfoSizeType* pSizeType2;	/* type = 2 */
			sBitModeRLCSizeInfoSizeType* pSizeType3;	/* type = 3 */
			sBitModeRLCSizeInfoSizeType* pSizeType4;	/* type = 4 */
		} bitModeRLC;
	} sBitModeRlcSizeInfo;

	enum eOctetModeRlcSizeInfoType1
	{
		eOctetModeRlcSizeInfoType1sizeType1 = 1,
		eOctetModeRlcSizeInfoType1sizeType2 = 2,
		eOctetModeRlcSizeInfoType1sizeType3 = 3
	};

	typedef struct tOctetModeRlcSizeInfoType1
	{
		eOctetModeRlcSizeInfoType1 type;
		union 
		{
			uint8 sizeType1;							/* type = 1 */
			sBitModeRLCSizeInfoSizeType* pSizeType2;	/* type = 2 */
			sBitModeRLCSizeInfoSizeType* pSizeType3;	/* type = 3 */
		} rlcSize;
	} sOctetModeRlcSizeInfoType1;

	typedef struct tCommonDynamicTfInfoRlcSizeTDDcommon
	{
		eCommonDynamicTfInfoRlcSizeTDDcommon type;
		union
		{
			sBitModeRlcSizeInfo* pBitModeRlcSizeInfo;				/* type = 1 */
			sOctetModeRlcSizeInfoType1* pOctetModeRlcSizeInfoType1;	/* type = 2 */
		} info;
	} sCommonDynamicTfInfoRlcSizeTDDcommon;

	enum eCommonDynamicTfInfoRlcSize
	{
		eCommonDynamicTfInfoRlcSizeFDD = 1,
		eCommonDynamicTfInfoRlcSizeTDD = 2
	};

	enum eOctetModeRlcSizeInfoType2
	{
		eOctetModeRlcSizeInfoType2sizeType1 = 1,
		eOctetModeRlcSizeInfoType2sizeType2 = 2,
		eOctetModeRlcSizeInfoType2sizeType3 = 3
	};

	typedef struct tOctetModeRlcSizeInfoType2
	{
		eOctetModeRlcSizeInfoType2 type;
		union 
		{
			uint8 sizeType1;	/* type = 1 */
			uint8 sizeType2;	/* type = 2 */
			uint8 sizeType3;	/* type = 3 */
		} info;
	} sOctetModeRlcSizeInfoType2;

	typedef struct tCommonDynamicTfInfoRlcSize
	{
		eCommonDynamicTfInfoRlcSize type;
		union 
		{
			sOctetModeRlcSizeInfoType2* pFdd;			/* type = 1 */
			sCommonDynamicTfInfoRlcSizeTDDcommon* pTdd;	/* type = 2 */
		} mode;
	} sCommonDynamicTfInfoRlcSize;


	enum eNumberOfTransportBlocks
	{
		eNumberOfTransportBlocksZero = 1,	// not used
		eNumberOfTransportBlocksOne = 2,	// not used
		eNumberOfTransportBlocksSmall = 3,
		eNumberOfTransportBlocksLarge = 4
	};

	typedef struct tNumberOfTransportBlocks
	{
		eNumberOfTransportBlocks type;
		union 
		{
			uint8 _small;	/* type = 3 - need underscore to avoid name conflict with rpcndr.h */
			uint16 _large;	/* type = 4 */
		} numBlocks;
	} sNumberOfTransportBlocks;

	typedef struct tNumberOfTransportBlocksList
	{
		uint32 numElem;
		sNumberOfTransportBlocks* pList;
	} sNumberOfTransportBlocksList;

	typedef struct tLogicalChannelByRB
	{
		uint8 rbIdentity;
		uint8* pLogChOfRb;		// Optional
	} sLogicalChannelByRB;

	typedef struct tLogicalChannelByRBList
	{
		uint32 numElem;
		sLogicalChannelByRB* pList;
	} sLogicalChannelByRBList;

	enum eLogicalChannelList
	{
		eLogicalChannelListAllSizes = 1,	// not used
		eLogicalChannelListConfigured = 2,	// not used
		eLogicalChannelListExpliciitList = 3
	};

	typedef struct tLogicalChannelList 
	{
		eLogicalChannelList type;
		union 
		{
			sLogicalChannelByRBList* pExplicitList;	/* type = 3 */
		} chanList;
	} sLogicalChannelList;

	typedef struct tCommonDynamicTfInfo
	{
		sCommonDynamicTfInfoRlcSize rlcSize;
		sNumberOfTransportBlocksList numberOfTbSizeList;
		sLogicalChannelList logicalChannelList;
	} sCommonDynamicTfInfo;

	typedef struct tCommonDynamicTfInfoList
	{
		uint32 numElem;
		sCommonDynamicTfInfo* pList;
	} sCommonDynamicTfInfoList;

	typedef struct tNumberOfTbSizeAndTTI 
	{
		sNumberOfTransportBlocks numberOfTransportBlocks;
		uint32 transmissionTimeInterval;
	} sNumberOfTbSizeAndTTI;

	typedef struct tNumberOfTbSizeAndTTIList
	{
		uint32 numElem;
		sNumberOfTbSizeAndTTI* pList;
	} sNumberOfTbSizeAndTTIList;

	typedef struct tCommonDynamicTfInfoDynamicTTI
	{
		sCommonDynamicTfInfoRlcSizeTDDcommon commonTDD;
		sNumberOfTbSizeAndTTIList numberOfTbSizeAndTTIList;
		sLogicalChannelList logicalChannelList;
	} sCommonDynamicTfInfoDynamicTTI;

	typedef struct tCommonDynamicTfInfoDynamicTTIList
	{
		uint32 numElem;
		sCommonDynamicTfInfoDynamicTTI* pList;
	} sCommonDynamicTfInfoDynamicTTIList;

	enum eCommonTransChTFStti
	{
		eCommonTransChTFStti10 = 1,
		eCommonTransChTFStti20 = 2,
		eCommonTransChTFStti40 = 3,
		eCommonTransChTFStti80 = 4,
		eCommonTransChTFSttiDynamic = 5
	};

	typedef struct tCommonTransChTFStti
	{
		eCommonTransChTFStti type;
		union 
		{
			sCommonDynamicTfInfoList* pTti10;				/* type = 1 */
			sCommonDynamicTfInfoList* pTti20;				/* type = 2 */
			sCommonDynamicTfInfoList* pTti40;				/* type = 3 */
			sCommonDynamicTfInfoList* pTti80;				/* type = 4 */
			sCommonDynamicTfInfoDynamicTTIList* pDynamic;	/* type = 5 */
		} info;
	} sCommonTransChTFStti;

	enum eChannelCodingType
	{
		eChannelCodingTypeNoCoding = 1,		// not used
		eChannelCodingTypeConvolutional = 2,
		eChannelCodingTypeTurbo = 3			// not used
	};

	typedef struct tChannelCodingType
	{
		eChannelCodingType type;
		union 
		{
			uint32 convolutional;		/* type = 2 */
		} channelCoding;
	} sChannelCodingType;

	typedef struct tSemistaticTfInformation
	{
		sChannelCodingType channelCodingType;
		uint16 rateMatchingAttribute;
		uint32 crcSize;
	} sSemistaticTfInformation;

	typedef struct tFullCommonTransChTFS 
	{
		sCommonTransChTFStti tti;
		sSemistaticTfInformation semistaticTfInformation;
	} sFullCommonTransChTFS;

	enum eTransportFormatSet
	{
		eTransportFormatSetDedicatedTransChTFS = 1,
		eTransportFormatSetCommonTransChTFS = 2
	};


	enum eDedicatedTransChTFStti
	{
		eDedicatedTransChTFStti10 = 1,
		eDedicatedTransChTFStti20 = 2,
		eDedicatedTransChTFStti40 = 3,
		eDedicatedTransChTFStti80 = 4,
		eDedicatedTransChTFSttiDynamic = 5,
	};

	enum eDedicatedDynamicTfInfoRlcSize
	{
		eDedicatedDynamicTfInfoRlcSizeBitMode = 1,
		eDedicatedDynamicTfInfoRlcSizeOctetModeType1 = 2
	};

	typedef struct tDedicatedDynamicTfInfoRlcSize
	{
		eDedicatedDynamicTfInfoRlcSize type;
		union 
		{
			sBitModeRlcSizeInfo* pBitMode;					/* type = 1 */
			sOctetModeRlcSizeInfoType1* pOctetModeType1;	/* type = 2 */
		} sizeInfo;
	} sDedicatedDynamicTfInfoRlcSize;

	typedef struct tDedicatedDynamicTfInfo
	{
		sDedicatedDynamicTfInfoRlcSize rlcSize;
		sNumberOfTransportBlocksList numberOfTbSizeList;
		sLogicalChannelList logicalChannelList;
	} sDedicatedDynamicTfInfo;

	typedef struct tDedicatedDynamicTfInfoList
	{
		uint32 numElem;
		sDedicatedDynamicTfInfo* pList;
	} sDedicatedDynamicTfInfoList;

	typedef struct tDedicatedDynamicTfInfoDynamicTTI
	{
		sDedicatedDynamicTfInfoRlcSize rlcSize;
		sNumberOfTbSizeAndTTIList numberOfTbSizeAndTTIList;
		sLogicalChannelList logicalChannelList;
	} sDedicatedDynamicTfInfoDynamicTTI;

	typedef struct tDedicatedDynamicTfInfoDynamicTTIList
	{
		uint32 numElem;
		sDedicatedDynamicTfInfoDynamicTTI* pList;
	} sDedicatedDynamicTfInfoDynamicTTIList;

	typedef struct tDedicatedTransChTFStti 
	{
		eDedicatedTransChTFStti type;
		union 
		{
			sDedicatedDynamicTfInfoList* pTti10;	/* type = 1 */
			sDedicatedDynamicTfInfoList* pTti20;	/* type = 2 */
			sDedicatedDynamicTfInfoList* pTti40;	/* type = 3 */
			sDedicatedDynamicTfInfoList* pTti80;	/* type = 4 */
			sDedicatedDynamicTfInfoDynamicTTIList* pDynamic;	/* type = 5 */
		} tfInfo;
	} sDedicatedTransChTFStti;

	typedef struct tFullDedicatedTransChTFS 
	{
		sDedicatedTransChTFStti tti;
		sSemistaticTfInformation semistaticTfInformation;
	} sFullDedicatedTransChTFS;

	typedef struct tTransportFormatSet
	{
		eTransportFormatSet type;
		union 
		{
			sFullDedicatedTransChTFS* pDedicatedTransChTFS;	/* type = 1 */
			sFullCommonTransChTFS* pCommonTransChTFS;		/* type = 2 */
		} formatSet;
	} sTransportFormatSet;

	enum eCommonTransChTfsLcrTti
	{
		eFullCommonTransChTFSLcrTti5  = 1,
		eFullCommonTransChTFSLcrTti10 = 2,
		eFullCommonTransChTFSLcrTti20 = 3,
		eFullCommonTransChTFSLcrTti40 = 4,
		eFullCommonTransChTFSLcrTti80 = 5,
		eFullCommonTransChTFSLcrDynamic = 6
	};

	typedef struct tCommonTransChTfsLcrTti
	{
		eCommonTransChTfsLcrTti type;
		union
		{
			sCommonDynamicTfInfoList* pTti5;				/* type = 1 */
			sCommonDynamicTfInfoList* pTti10;				/* type = 2 */
			sCommonDynamicTfInfoList* pTti20;				/* type = 3 */
			sCommonDynamicTfInfoList* pTti40;				/* type = 4 */
			sCommonDynamicTfInfoList* pTti80;				/* type = 5 */
			sCommonDynamicTfInfoDynamicTTIList* pDynamic;	/* type = 6 */
		} tfInfo;
	} sCommonTransChTfsLcrTti;

	typedef struct tFullCommonTransChTFSLcr
	{
		sCommonTransChTfsLcrTti tti;
		sSemistaticTfInformation semistaticTfInformation;
	} sFullCommonTransChTFSLcr;
	
	enum eTransportFormatSetLcr
	{
		eTransportFormatSetLcrDedicatedTransChTFS = 1,
		eTransportFormatSetLcrCommonTransChTFSLcr = 2
	};

	typedef struct tTransportFormatSetLcr
	{
		eTransportFormatSetLcr type;
		union 
		{
			sFullDedicatedTransChTFS* pDedicatedTransChTFS;	/* type = 1 */
			sFullCommonTransChTFSLcr* pCommonTransChTFS;	/* type = 2 */
		} formatSet;
	} sTransportFormatSetLcr;
	
	enum eExplicitTFCSConfiguration
	{
		eExplicitTFCSConfigurationComplete = 1,
		eExplicitTFCSConfigurationAddition = 2,
		eExplicitTFCSConfigurationRemoval = 3,
		eExplicitTFCSConfigurationReplacement = 4
	};

	enum eTFCSReconfAddCtfcSize
	{
		eTFCSReconfAddCtfcSize2Bit = 1,
		eTFCSReconfAddCtfcSize4Bit = 2,
		eTFCSReconfAddCtfcSize6Bit = 3,
		eTFCSReconfAddCtfcSize8Bit = 4,
		eTFCSReconfAddCtfcSize12Bit = 5,
		eTFCSReconfAddCtfcSize16Bit = 6,
		eTFCSReconfAddCtfcSize24Bit = 7
	};

	enum eGainFactorInformation
	{
		eGainFactorInformationSignalledGainFactors = 1,
		eGainFactorInformationComputedGainFactors = 2
	};

	enum eSignalledGainFactorsModeSpecificInfo
	{
		eSignalledGainFactorsModeSpecificInfoFDD = 1,
		eSignalledGainFactorsModeSpecificInfoTDD = 2	// not used
	};

	typedef struct tSignalledGainFactorsModeSpecificInfo 
	{
		eSignalledGainFactorsModeSpecificInfo type;
		union 
		{
			uint8 fddGainFactorBetaC;		/* type = 1 */
		} factor;
	} sSignalledGainFactorsModeSpecificInfo;

	typedef struct tFullSignalledGainFactors 
	{
		sSignalledGainFactorsModeSpecificInfo modeSpecificInfo;
		uint8 gainFactorBetaD;
		uint8* pReferenceTfcId;	// Optional
	} sFullSignalledGainFactors;

	typedef struct tGainFactorInformation 
	{
		eGainFactorInformation type;
		union
		{
			sFullSignalledGainFactors* pSignalledGainFactors;	/* type = 1 */
			uint8 computedGainFactors;							/* type = 2 */
		} gainFactor;
	} sGainFactorInformation;

	typedef struct tFullPowerOffsetInformation 
	{
		sGainFactorInformation gainFactorInformation;
		int8* pPowerOffsetPpm;	// Optional
	} sFullPowerOffsetInformation;

	typedef struct tTFCSReconfAddCtfcSize
	{
		uint32 ctfc;
		sFullPowerOffsetInformation* pPowerOffsetInformation;	// Optional
	} sTFCSReconfAddCtfcSize;

	typedef struct tTFCSReconfAddCtfcSizeList
	{
		uint32 numElem;
		sTFCSReconfAddCtfcSize* pList;
	} sTFCSReconfAddCtfcSizeList;

	typedef struct tFullTFCSReconfAdd
	{
		eTFCSReconfAddCtfcSize type;
		union
		{
			sTFCSReconfAddCtfcSizeList* pCtfc2Bit;	/* type = 1 */
			sTFCSReconfAddCtfcSizeList* pCtfc4Bit;	/* type = 2 */
			sTFCSReconfAddCtfcSizeList* pCtfc6Bit;	/* type = 3 */
			sTFCSReconfAddCtfcSizeList* pCtfc8Bit;	/* type = 4 */
			sTFCSReconfAddCtfcSizeList* pCtfc12Bit;	/* type = 5 */
			sTFCSReconfAddCtfcSizeList* pCtfc16Bit;	/* type = 6 */
			sTFCSReconfAddCtfcSizeList* pCtfc24Bit;	/* type = 7 */
		} reconfAddCtfcSize;
	} sFullTFCSReconfAdd;

	typedef struct tFullTFCSRemovalList
	{
		uint32 numElem;
		uint16* pList;		// list of tfci
	} sFullTFCSRemovalList;

	enum eFullExplicitTFCSConfiguration
	{
		eFullExplicitTFCSConfigurationComplete = 1,
		eFullExplicitTFCSConfigurationAddition = 2,
		eFullExplicitTFCSConfigurationRemoval = 3,
		eFullExplicitTFCSConfigurationReplacement = 4
	};

	typedef struct tExplicitTFCSConfigurationReplacement 
	{
		sFullTFCSRemovalList tfcsRemoval;
		sFullTFCSReconfAdd tfcsAdd;
	} sExplicitTFCSConfigurationReplacement;

	typedef struct tFullExplicitTFCSConfiguration
	{
		eFullExplicitTFCSConfiguration type;
		union
		{
			sFullTFCSReconfAdd* pComplete;	/* type = 1 */
			sFullTFCSReconfAdd* pAddition;	/* type = 2 */
			sFullTFCSRemovalList* pRemoval;	/* type = 3 */
			sExplicitTFCSConfigurationReplacement* pReplacement;	/* type = 4 */
		} tfcsConfiguration;
	} sFullExplicitTFCSConfiguration;

	enum eTFCIField2Info
	{
		eTFCIField2InfoTfciRange = 1,
		eTFCIField2InfoExplicitConfig = 2
	};

	enum eTFCSinfoForDSCH
	{
		eTFCSinfoForDSCHctfc2bit = 1,
		eTFCSinfoForDSCHctfc4bit = 2,
		eTFCSinfoForDSCHctfc6bit = 3,
		eTFCSinfoForDSCHctfc8bit = 4,
		eTFCSinfoForDSCHctfc12bit = 5,
		eTFCSinfoForDSCHctfc16bit = 6,
		eTFCSinfoForDSCHctfc24bit = 7
	};

	typedef struct tTFCSInfoForDSCH 
	{
		eTFCSinfoForDSCH type;
		union 
		{
			uint8 ctfc2bit;		/* type = 1 */
			uint8 ctfc4bit;		/* type = 2 */
			uint8 ctfc6bit;		/* type = 3 */
			uint8 ctfc8bit;		/* type = 4 */
			uint16 ctfc12bit;	/* type = 5 */
			uint16 ctfc16bit;	/* type = 6 */
			uint32 ctfc24bit;	/* type = 7 */
		} info;
	} sTFCSInfoForDSCH;

	typedef struct tTFCIRange
	{
		uint16 maxTFCIField2Value;
		sTFCSInfoForDSCH tfcsInfoForDSCH;
	} sTFCIRange;

	typedef struct tTFCIRangeList
	{
		uint32 numElem;
		sTFCIRange* pList;
	} sTFCIRangeList;

	typedef struct tTFCIField2Information 
	{
		eTFCIField2Info type;
		union
		{
			sTFCIRangeList* pTfciRange;							/* type = 1 */
			sFullExplicitTFCSConfiguration* pExplicitConfig;	/* type = 2 */
		} tfciField2Info;
	} sTFCIField2Information;

	typedef struct tFullSplitTFCISignalling
	{
		uint32* pSplitType;										// Optional
		uint8* pTfciField2Length;								// Optional
		sFullExplicitTFCSConfiguration* pTfciField1Information;	// Optional
		sTFCIField2Information* pTfciField2Information;			// Optional
	} sFullSplitTFCISignalling;

	enum eTFCS
	{
		eTFCSNormalTFCISignalling = 1,
		eTFCSDummy = 2
	};

	typedef struct tTfcs
	{
		eTFCS type;
		union
		{
			sFullExplicitTFCSConfiguration* pNormalTFCISignalling;	/* type = 1 */
			sFullSplitTFCISignalling* pDummy;						/* type = 2 */
		} tfcs;
	} sTfcs;

	enum eRepetitionPeriodAndLength
	{
		eRepetitionPeriodAndLengthRp1 = 1,	// not used
		eRepetitionPeriodAndLengthRp2 = 2,
		eRepetitionPeriodAndLengthRp3 = 3,
		eRepetitionPeriodAndLengthRp4 = 4,
		eRepetitionPeriodAndLengthRp5 = 5,
		eRepetitionPeriodAndLengthRp6 = 6,
		eRepetitionPeriodAndLengthRp7 = 7
	};

	typedef struct tRepetitionPeriodAndLength
	{
		eRepetitionPeriodAndLength type;
		union 
		{
			uint8 repPeriod2;	/* type = 2 */
			uint8 repPeriod4;	/* type = 3 */
			uint8 repPeriod8;	/* type = 4 */
			uint8 repPeriod16;	/* type = 5 */
			uint8 repPeriod32;	/* type = 6 */
			uint8 repPeriod64;	/* type = 7 */
		} rpl;
	} sRepetitionPeriodAndLength;

	typedef struct tCommonTimeslotInfo
	{
		uint32 secondInterleavingMode;
		uint32* pTfciCoding;						// Optional
		uint32 puncturingLimit;
		sRepetitionPeriodAndLength* pRepetitionPeriodAndLength;	// Optional
	} sCommonTimeslotInfo;

	enum eMidambleShiftAndBurstTypeLCRr4MidambleAllocationMode
	{
		eMidambleShiftAndBurstTypeLCRr4MidambleAllocationModeDefault = 1,	// not used
		eMidambleShiftAndBurstTypeLCRr4MidambleAllocationModeCommon = 2,	// not used
		eMidambleShiftAndBurstTypeLCRr4MidambleAllocationModeUeSpecific = 3
	};

	typedef struct tMidambleShiftAndBurstTypeLCRr4MidambleAllocationMode
	{
		eMidambleShiftAndBurstTypeLCRr4MidambleAllocationMode type;
		union 
		{
			uint8 ueSpecific_MidambleShift;	/* type = 3 */
		} mode;
	} sMidambleShiftAndBurstTypeLCRr4MidambleAllocationMode;

	typedef struct tMidambleShiftAndBurstTypeLCRr4
	{
		sMidambleShiftAndBurstTypeLCRr4MidambleAllocationMode midambleAllocationMode;
		uint8 midambleConfiguration;
	} sMidambleShiftAndBurstTypeLCRr4;

	typedef struct tIndividualTimeslotInfoLCRr4
	{
		uint8 timeslotNumber;
		bool tfciExistence;
		sMidambleShiftAndBurstTypeLCRr4 midambleShiftAndBurstType;
		uint32 modulation;
		uint32 ssTpcSymbols;
		uint8* pAdditionalSSTpcSymbols;		// Optional
	} sIndividualTimeslotInfoLCRr4;

	typedef struct tUlTsChannelisationCodeList
	{
		uint32 n;
		uint32 elem[2];
	} sUlTsChannelisationCodeList;

	enum eUplinkTimeslotsCodesLCRr4MoreTimeslots
	{
		eUplinkTimeslotsCodesLCRr4MoreTimeslotsNoMore = 1,	// not used
		eUplinkTimeslotsCodesLCRr4MoreTimeslotsAdditionalTimeslots = 2
	};

	enum eUplinkTimeslotsCodesLCRr4MoreTimeslotsAdditionalTimeslots
	{
		eUplinkTimeslotsCodesLCRr4MoreTimeslotsAdditionalTimeslotsConsecutive = 1,
		eUplinkTimeslotsCodesLCRr4MoreTimeslotsAdditionalTimeslotsTimeSlotList = 2
	};
	
	enum eUplinkAdditionalTimeslotsLCRr4Parameters
	{
		eUplinkAdditionalTimeslotsLCRr4ParametersSameAsLast = 1,
		eUplinkAdditionalTimeslotsLCRr4ParametersNewParameters= 2
	};

	typedef struct tUplinkAdditionalTimeslotsLCRr4ParametersNewParameters
	{
		sIndividualTimeslotInfoLCRr4 individualTimeslotInfo;
		sUlTsChannelisationCodeList ulTcChannelisationCodeList;
	} sUplinkAdditionalTimeslotsLCRr4ParametersNewParameters;

	typedef struct tUplinkAdditionalTimeslotsLCRr4Parameters
	{
		eUplinkAdditionalTimeslotsLCRr4Parameters type;
		union
		{
			uint8 sameAsLast_timeslotNumber;			/* type = 1 */
			sUplinkAdditionalTimeslotsLCRr4ParametersNewParameters* pNewParameters;	/* type = 2 */
		} params;
	} sUplinkAdditionalTimeslotsLCRr4Parameters;

	typedef struct tUplinkAdditionalTimeslotsLCRr4ParametersList
	{
		uint32 numElem;
		sUplinkAdditionalTimeslotsLCRr4Parameters* pList;
	} sUplinkAdditionalTimeslotsLCRr4ParametersList;

	typedef struct tUplinkTimeslotsCodesLCRr4MoreTimeslotsAdditionalTimeslots
	{
		eUplinkTimeslotsCodesLCRr4MoreTimeslots type;
		union 
		{
			uint8 consecutive_numAdditionalTimeslots;						/* type = 1 */
			sUplinkAdditionalTimeslotsLCRr4ParametersList* pTimeslotList;	/* type = 2 */
		} addionalSlots;
	} sUplinkTimeslotsCodesLCRr4MoreTimeslotsAdditionalTimeslots;

	typedef struct tUplinkTimeslotsCodesLCRr4MoreTimeslots
	{
		eUplinkTimeslotsCodesLCRr4MoreTimeslots type;
		union 
		{
			sUplinkTimeslotsCodesLCRr4MoreTimeslotsAdditionalTimeslots* pAadditionalTimeslots;	/* type = 2 */
		} moreSlots;
	} sUplinkTimeslotsCodesLCRr4MoreTimeslots;

	typedef struct tUplinkTimeslotsCodesLCRr4
	{
		bool dynamicSFusage;
		sIndividualTimeslotInfoLCRr4 firstIndividualTimeslotInfo;
		sUlTsChannelisationCodeList ulTsChannelisationCodeList;
		sUplinkTimeslotsCodesLCRr4MoreTimeslots moreTimeslots;
	} sUplinkTimeslotsCodesLCRr4;

	typedef struct tPuschInfoLCRr4
	{
		uint8 tfcsID;
		sCommonTimeslotInfo* pCommonTimeslotInfo;			// Optional
		sUplinkTimeslotsCodesLCRr4* pPuschTimeslotsCodes;	// Optional
	} sPuschInfoLCRr4;

	typedef struct tPuschSysInfoLCRr4 
	{
		uint8 puschIdentity;
		sPuschInfoLCRr4 puschInfo;
		sTransportFormatSet* pUschTFS;	// Optional
		sTfcs* pUschTFCS;				// Optional
	} sPuschSysInfoLCRr4;

	typedef struct tSfnTimeInfo 
	{
		uint16 activationTimeSFN;
		uint16 physChDuration;
	} sSfnTimeInfo;

	typedef struct tPuschSysInfoListSfnLCRr4
	{
		sPuschSysInfoLCRr4 puschSysInfo;
		sSfnTimeInfo* pSfnTimeInfo;		// Optional
	} sPuschSysInfoListSfnLCRr4;

	typedef struct ttPuschSysInfoListSfnLCRr4List
	{
		uint32 numElem;
		sPuschSysInfoListSfnLCRr4* pList;
	} sPuschSysInfoListSfnLCRr4List;

	enum eDlTsChannelisationCodesShortCodesRepresentation
	{
		eDlTsChannelisationCodesShortCodesRepresentationConsecutive = 1,
		eDlTsChannelisationCodesShortCodesRepresentationBitmap = 2
	};

	typedef struct tDlTsChannelisationCodesShortCodesRepresentationConsecutive
	{
		uint32 firstChannelisationCode;
		uint32 lastChannelisationCode;
	} sDlTsChannelisationCodesShortCodesRepresentationConsecutive;

	typedef struct tDlTsChannelisationCodesShortCodesRepresentationBitmap
	{
		uint32 numbits;
		uint8 data[2];
	} sDlTsChannelisationCodesShortCodesRepresentationBitmap;

	typedef struct tDlTsChannelisationCodesShortCodesRepresentation
	{
		eDlTsChannelisationCodesShortCodesRepresentation type;
		union 
		{
			sDlTsChannelisationCodesShortCodesRepresentationConsecutive* pConsecutive;	/* type = 1 */
			sDlTsChannelisationCodesShortCodesRepresentationBitmap* pBitmap;			/* type = 2 */
		} codeRep;
	} sDlTsChannelisationCodesShortCodesRepresentation;

	enum eDlTsCodesLCRr4MoreTimeslots
	{
		eDlTsCodesLCRr4MoreTimeslotsNoMore = 1,	// not used
		eDlTsCodesLCRr4MoreTimeslotsAdditionalTs = 2
	};

	enum eDlTsCodesLCRr4MoreTimeslotsAdditionalTimeslots
	{
		eDlTsCodesLCRr4MoreTimeslotsAdditionalTimeslotsConsecutive = 1,
		eDlTsCodesLCRr4MoreTimeslotsAdditionalTimeslotsTimeslotList = 2
	};

	enum eDownlinkAdditionalTimeslotsLcrR4Parameters
	{
		eDownlinkAdditionalTimeslotsLcrR4ParametersSameAsLast = 1,
		eDownlinkAdditionalTimeslotsLcrR4ParametersNewParameters = 2
	};

	typedef struct tDownlinkAdditionalTimeslotsLCRr4ParametersNewParameters
	{
		sIndividualTimeslotInfoLCRr4 individualTimeslotInfo;
		sDlTsChannelisationCodesShortCodesRepresentation dlTsChannelisationCodesShort;
	} sDownlinkAdditionalTimeslotsLCRr4ParametersNewParameters;

	typedef struct tDownlinkAdditionalTimeslotsLcrR4Parameters
	{
		eDownlinkAdditionalTimeslotsLcrR4Parameters type;
		union
		{
			uint8 sameAsLast_timeslotNumber;											/* type = 1 */
			sDownlinkAdditionalTimeslotsLCRr4ParametersNewParameters* pNewParameters;	/* type = 2 */
		} params;
	} sDownlinkAdditionalTimeslotsLcrR4Parameters;

	typedef struct tDownlinkAdditionalTimeslotsLcrR4ParametersList
	{
		uint32 nunElem;
		sDownlinkAdditionalTimeslotsLcrR4Parameters* pList;
	} sDownlinkAdditionalTimeslotsLcrR4ParametersList;

	typedef struct tDownlinkTimeslotsCodesLCRr4MoreTimeslotsAdditionalTimeslots
	{
		eDlTsCodesLCRr4MoreTimeslotsAdditionalTimeslots type;
		union 
		{
			uint8 consecutive;	/* type = 1 */
			sDownlinkAdditionalTimeslotsLcrR4ParametersList* pTimeslotList;	/* type = 2 */
		} moreTs;
	} sDownlinkTimeslotsCodesLCRr4MoreTimeslotsAdditionalTimeslots;

	typedef struct tDownlinkTimeslotsCodesLCRr4MoreTimeslots
	{
		eDlTsCodesLCRr4MoreTimeslots type;
		union 
		{
			sDownlinkTimeslotsCodesLCRr4MoreTimeslotsAdditionalTimeslots* pAdditionalTimeslots;	/* type = 2 */
		} ts;
	} sDownlinkTimeslotsCodesLCRr4MoreTimeslots;

	typedef struct tDownlinkTimeslotsCodesLcrR4
	{
		sIndividualTimeslotInfoLCRr4 firstIndividualTimeslotInfo;
		sDlTsChannelisationCodesShortCodesRepresentation dlTsChannelisationCodesShort;
		sDownlinkTimeslotsCodesLCRr4MoreTimeslots moreTimeslots;
	} sDownlinkTimeslotsCodesLcrR4;

	typedef struct tPdschInfoLcrR4
	{
		uint8 tfcsID;
		sCommonTimeslotInfo* pCommonTimeslotInfo;			// Optional
		sDownlinkTimeslotsCodesLcrR4* pPdschTimeslotsCodes;	// Optional
	} sPdschInfoLcrR4;

	typedef struct tPdschSysInfoLcrR4
	{
		uint8 pdschIdentity;
		sPdschInfoLcrR4 pdschInfo;
		sTransportFormatSet* pDschTFS;		// Optional
		sTfcs* pDschTFCS;					// Optional
	} sPdschSysInfoLcrR4;

	typedef struct tPdschSysInfoListSfnLcrR4
	{
		sPdschSysInfoLcrR4 pdschSysInfo;
		sSfnTimeInfo* pSfnTimeInfo;		// Optional
	} sPdschSysInfoListSfnLcrR4;

	typedef struct tPdschSysInfoListSfnLcrR4List
	{
		uint32 numElem;
		sPdschSysInfoListSfnLcrR4* pList;
	} sPdschSysInfoListSfnLcrR4List;

	typedef struct tPrimaryCcpchInfoLCRr4Ext 
	{
		bool tstdIndicator;
	} sPrimaryCcpchInfoLCRr4Ext;

	typedef struct tIndividualTimeslotInfoLCRr4Ext 
	{
		sMidambleShiftAndBurstTypeLCRr4 midambleShiftAndBurstType;
		uint32 modulation;
		uint32 ssTpcSymbols;
	} sIndividualTimeslotInfoLCRr4Ext;

	typedef struct tPichChannelisationCodeListLCRr4 
	{
		uint32 n;
		uint32 elem[2];
	} sPichChannelisationCodeListLCRr4;

	enum eRepPerLengthOffsetPich
	{
		eRepPerLengthOffsetPichRpp4_2  = 1,
		eRepPerLengthOffsetPichRpp8_2  = 2, 
		eRepPerLengthOffsetPichRpp8_4  = 3, 
		eRepPerLengthOffsetPichRpp16_2 = 4, 
		eRepPerLengthOffsetPichRpp16_4 = 5,
		eRepPerLengthOffsetPichRpp32_2 = 6,
		eRepPerLengthOffsetPichRpp32_4 = 7,
		eRepPerLengthOffsetPichRpp64_2 = 8,
		eRepPerLengthOffsetPichRpp64_4 = 9
	};

	typedef struct tRepPerLengthOffsetPich
	{
		eRepPerLengthOffsetPich type;
		union
		{
			uint8 rpp4_2;	/* type = 1 */
			uint8 rpp8_2;	/* type = 2 */
			uint8 rpp8_4;	/* type = 3 */
			uint8 rpp16_2;	/* type = 4 */
			uint8 rpp16_4;	/* type = 5 */
			uint8 rpp32_2;	/* type = 6 */
			uint8 rpp32_4;	/* type = 7 */
			uint8 rpp64_2;	/* type = 8 */
			uint8 rpp64_4;	/* type = 9 */
		} rpp;
	} sRepPerLengthOffsetPich;

	typedef struct tPichInfoLCRr4 
	{
		uint8* pTimeslot;		// Optional
		sPichChannelisationCodeListLCRr4 pichChannelisationCodeListLCRr4;
		sMidambleShiftAndBurstTypeLCRr4 midambleShiftAndBurstType;
		sRepPerLengthOffsetPich* pRepetitionPeriodLengthOffset;	// Optional
		uint32 pagingIndicatorLength;
		uint32 nGAP;
		uint8 nPCH;
	} sPichInfoLCRr4;

	typedef struct tSccpchSystemInformationLCRr4ext
	{
		sIndividualTimeslotInfoLCRr4Ext individualTimeslotLCRext;
		sPichInfoLCRr4* pPichInfo;		// Optional
	} sSccpchSystemInformationLCRr4ext;

	typedef struct tSccpchSystemInformationLCRr4extList
	{
		uint32 numElem;
		sSccpchSystemInformationLCRr4ext* pList;
	} sSccpchSystemInformationLCRr4extList;

	typedef struct tSysInfoType5v4b0extIEsTDD128SpecificInfo
	{
		sPuschSysInfoListSfnLCRr4List* pPuschSysInfoListSFN;	// Optional
		sPdschSysInfoListSfnLcrR4List* pPdschSysInfoListSFN;	// Optional
		sPrimaryCcpchInfoLCRr4Ext* pPrimaryCcpchLcrExtensions;	// Optional
		sSccpchSystemInformationLCRr4extList sCcpchLcrExtensionsList;
	} sSysInfoType5v4b0extIEsTDD128SpecificInfo;

	typedef struct tOpenLoopPowerControlIpdlTDDr4 
	{
		uint8 ipdlAlpha;
		uint8 maxPowerIncrease;
	} sOpenLoopPowerControlIpdlTDDr4;

	typedef struct tAccessServiceClassTDDlcrR4AvailableSyncUlCodesIndics
	{
		uint32 numbits;
		uint8 data[1];
	} sAccessServiceClassTDDlcrR4AvailableSyncUlCodesIndics;

	enum eAccessServiceClassTDDlcrR4SubChannelSize
	{
		eAccessServiceClassTDDlcrR4SubChannelSize1 = 1,	// not used
		eAccessServiceClassTDDlcrR4SubChannelSize2 = 2,
		eAccessServiceClassTDDlcrR4SubChannelSize4 = 3,
		eAccessServiceClassTDDlcrR4SubChannelSize8 = 4
	};

	typedef struct tAccessServiceClassTDDlcrR4SubChannelSize_size2
	{
		uint32* pSubchannels;	// Optional
	} sAccessServiceClassTDDlcrR4SubChannelSize_size2;

	typedef struct tAccessServiceClassTDDlcrR4SubChannelSize_size4_8_subchannels 
	{
		uint32 numbits;
		uint8 data[1];
	} sAccessServiceClassTDDlcrR4SubChannelSize_size4_8_subchannels;

	typedef struct tAccessServiceClassTDDlcrR4SubChannelSize_size4_8
	{
		sAccessServiceClassTDDlcrR4SubChannelSize_size4_8_subchannels* pSubchannels;	// Optional
	} sAccessServiceClassTDDlcrR4SubChannelSize_size4_8;

	typedef struct tAccessServiceClassTDDlcrR4SubChannelSize
	{
		eAccessServiceClassTDDlcrR4SubChannelSize type;
		union 
		{
			sAccessServiceClassTDDlcrR4SubChannelSize_size2*   pSize2;	/* type = 2 */
			sAccessServiceClassTDDlcrR4SubChannelSize_size4_8* pSize4;	/* type = 3 */
			sAccessServiceClassTDDlcrR4SubChannelSize_size4_8* pSize8;	/* type = 4 */
		} subChSize;
	} sAccessServiceClassTDDlcrR4SubChannelSize;

	typedef struct tAccessServiceClassTDDlcrR4
	{
		sAccessServiceClassTDDlcrR4AvailableSyncUlCodesIndics* pAvailableSyncUlCodesIndics; // Optional
		sAccessServiceClassTDDlcrR4SubChannelSize subchannelSize;
	} sAccessServiceClassTDDlcrR4;

	typedef struct tAscSettingTDDlcrR4 
	{
		sAccessServiceClassTDDlcrR4* pAccessServiceClassTDDlcr;	// Optional
	} sAscSettingTDDlcrR4;

	typedef struct tAscSettingTDDlcrR4List
	{
		uint32 numElem;
		sAscSettingTDDlcrR4* pList;
	} sAscSettingTDDlcrR4List;

	typedef struct tFpachInfoR4
	{
		uint8 timeslot;
		uint32 channelisationCode;
		sMidambleShiftAndBurstTypeLCRr4 midambleShiftAndBurstType;
		uint8 wi;
	} sFpachInfoR4;

	typedef struct tPrachChanCodesLCRr4 
	{
		uint32 n;
		uint32 elem[4];
	} sPrachChanCodesLCRr4;

	typedef struct tPrachDefinitionLCRr4
	{
		uint8 timeslot;
		sPrachChanCodesLCRr4 prachChanCodesLCR;
		sMidambleShiftAndBurstTypeLCRr4 midambleShiftAndBurstType;
		sFpachInfoR4 fpachInfo;
	} sPrachDefinitionLCRr4;

   typedef struct tPrachDefinitionLCRr4List
   {
	   uint32 numElem;
	   sPrachDefinitionLCRr4* pList;
   } sPrachDefinitionLCRr4List;

	typedef struct tSyncUlCodesBitmap
	{
		uint32 numbits;
		uint8 data[1];
	} sSyncUlCodesBitmap;

	typedef struct tSyncUlInfoR4
	{
		sSyncUlCodesBitmap syncUlCodesBitmap;
		uint8 prxUpPCHdes;
		uint8 powerRampStep;
		uint32 maxSyncUlTransmissions;
		uint8 mmax;
	} sSyncUlInfoR4;

	typedef struct tPrachRachInfoLCRr4
	{
		sSyncUlInfoR4 syncUlInfo;
		sPrachDefinitionLCRr4List prachDefinitionList;
	} sPrachRachInfoLCRr4;

	typedef struct tPrachSystemInformationLCRr4
	{
		sPrachRachInfoLCRr4 prachRachInfoLCR;
		sTransportFormatSetLcr* pRachTransportFormatSetLCR;	// Optional
		sAscSettingTDDlcrR4List* pPrachPartitioningLCR;		// Optional
	} sPrachSystemInformationLCRr4;

	typedef struct tPrachSystemInformationLCRr4List
	{
		uint32 numElem;
		sPrachSystemInformationLCRr4* pList;
	} sPrachSystemInformationLCRr4List;

	typedef struct tSysInfoType5v4b0extIEs
	{
		uint32* pPNBSCHallocationR4;										// Optional
		sOpenLoopPowerControlIpdlTDDr4* pOpenLoopPowerControlIpdlTDD;		// Optional
		sPrachSystemInformationLCRr4List* pPrachSystemInformationListLCRr4;	// Optional
		sSysInfoType5v4b0extIEsTDD128SpecificInfo* pTDD128SpecificInfo;		// Optional
		uint32* pFrequencyBandIndicator;									// Optional
	} sSysInfoType5v4b0extIEs;

	enum eUplinkTimeslotsCodesMoreTimeslots
	{
		eUplinkTimeslotsCodesMoreTimeslotsNoMore = 1,		// not used
		eUplinkTimeslotsCodesMoreTimeslotsAdditionalTimeslots = 2
	};

	enum eUplinkTimeslotsCodesAdditionalTimeslots
	{
		eUplinkTimeslotsCodesAdditionalTimeslotsConsecutive = 1,
		eUplinkTimeslotsCodesAdditionalTimeslotsTimeslotList = 2
	};

	enum eUplinkAdditionalTimeslotsParameters
	{
		eUplinkAdditionalTimeslotsParametersSameAsLast = 1,
		eUplinkAdditionalTimeslotsParametersNewParameters = 2
	};

	typedef struct tUplinkAdditionalTimeslotParametersNewParameters
	{
		sIndividualTimeslotInfo individualTimeslotInfo;
		sUlTsChannelisationCodeList ulTsChannelisationCodeList;
	} sUplinkAdditionalTimeslotParametersNewParameters;

	typedef struct tUplinkAdditionalTimeslotsParameters
	{
		eUplinkAdditionalTimeslotsParameters type;
		union
		{
			uint8 sameAsLast_timeslotNumber;									/* type = 1 */
			sUplinkAdditionalTimeslotParametersNewParameters* pNewParameters;	/* type = 2 */
		} params;
	} sUplinkAdditionalTimeslotsParameters;

	typedef struct tUplinkAdditionalTimeslotsParametersList
	{
		uint32 numElem;
		sUplinkAdditionalTimeslotsParameters* pList;
	} sUplinkAdditionalTimeslotsParametersList;

	typedef struct tUplinkTimeslotsCodesMoreTimeslotsAdditionalTimeslots
	{
		eUplinkTimeslotsCodesAdditionalTimeslots type;
		union
		{
			uint8 consecutive_numAdditionalTimeslots;					/* type = 1 */
			sUplinkAdditionalTimeslotsParametersList* pTimeslotList;	/* type = 2 */
		} additionalSlots;
	} sUplinkTimeslotsCodesMoreTimeslotsAdditionalTimeslots;

	typedef struct tUplinkTimeslotsCodesMoreTimeslots
	{
		eUplinkTimeslotsCodesMoreTimeslots type;
		union
		{
			sUplinkTimeslotsCodesMoreTimeslotsAdditionalTimeslots* pAdditionalTimeslots;	/* type = 2 */
		} moreSlots;
	} sUplinkTimeslotsCodesMoreTimeslots;

	typedef struct tUplinkTimeslotsCodes
	{
		bool dynamicSFusage;
		sIndividualTimeslotInfo firstIndividualTimeslotInfo;
		sUlTsChannelisationCodeList ulTsChannelisationCodeList;
		sUplinkTimeslotsCodesMoreTimeslots moreTimeslots;
	} sUplinkTimeslotsCodes;

	typedef struct tPuschInfo
	{
		uint8 tfcsID;
		sCommonTimeslotInfo* pCommonTimeslotInfo;		// Optional
		sUplinkTimeslotsCodes* pPuschTimeslotsCodes;	// Optional
	} sPuschInfo;

	typedef struct tPuschSysInfo
	{
		uint8 puschIdentity;
		sPuschInfo puschInfo;
		sTransportFormatSet* pUschTFS;	// Optional
		sTfcs* pUschTFCS;				// Optional
	} sPuschSysInfo;

	typedef struct tPuschSysInfoListSfn
	{
		sPuschSysInfo puschSysInfo;
		sSfnTimeInfo* pSfnTimeInfo;	// Optional
	} sPuschSysInfoListSfn;

	typedef struct tPuschSysInfoListSfnList
	{
		uint32 numElem;
		sPuschSysInfoListSfn* pList;
	} sPuschSysInfoListSfnList;

	typedef struct tDownlinkAdditionalTimeslotsParametersNewParameters
	{
		sIndividualTimeslotInfo individualTimeslotInfo;
		sDlTsChannelisationCodesShortCodesRepresentation dlTsChannelisationCodesShort;
	} sDownlinkAdditionalTimeslotsParametersNewParameters;

	enum eDownlinkAdditionalTimeslotsParameters
	{
		eDownlinkAdditionalTimeslotsParametersSameAsLast = 1,
		eDownlinkAdditionalTimeslotsParametersNewParameters = 2
	};

	typedef struct tDownlinkAdditionalTimeslotsParameters
	{
		eDownlinkAdditionalTimeslotsParameters type;
		union
		{
			uint8 sameAsLast_timeslotNumber;										/* type = 1 */
			sDownlinkAdditionalTimeslotsParametersNewParameters* pNewParameters;	/* type = 2 */
		} tslots;
	} sDownlinkAdditionalTimeslotsParameters;

	typedef struct tDownlinkAdditionalTimeslotsParametersList
	{
		uint32 numElem;
		sDownlinkAdditionalTimeslotsParameters* pList;
	} sDownlinkAdditionalTimeslotsParametersList;

	enum eDownlinkTimeslotsCodesMoreTimeslotsAdditionalTimeslots
	{
		eDownlinkTimeslotsCodesMoreTimeslotsAdditionalTimeslotsConsecutive = 1,
		eDownlinkTimeslotsCodesMoreTimeslotsAdditionalTimeslotsTimeslotList = 2
	};

	typedef struct tDownlinkTimeslotsCodesMoreTimeslotsAdditionalTimeslots
	{
		eDownlinkTimeslotsCodesMoreTimeslotsAdditionalTimeslots type;
		union
		{
			uint8 consecutive;											/* type = 1 */
			sDownlinkAdditionalTimeslotsParametersList* pTimeslotList;	/* type = 2 */
		} additionalSlots;
	} sDownlinkTimeslotsCodesMoreTimeslotsAdditionalTimeslots;

	enum eDownlinkTimeslotsCodesMoreTimeslots
	{
		eDownlinkTimeslotsCodesMoreTimeslotsNoMore = 1,	// not used
		eDownlinkTimeslotsCodesMoreTimeslotsAdditional = 2
	};

	typedef struct tDownlinkTimeslotsCodesMoreTimeslots
	{
		eDownlinkTimeslotsCodesMoreTimeslots type;
		union
		{
			sDownlinkTimeslotsCodesMoreTimeslotsAdditionalTimeslots* pAdditionalTimeslots;	/* type = 2 */
		} tslots;
	} sDownlinkTimeslotsCodesMoreTimeslots;

	typedef struct tDownlinkTimeslotsCodes
	{
		sIndividualTimeslotInfo firstIndividualTimeslotInfo;
		sDlTsChannelisationCodesShortCodesRepresentation dlTsChannelisationCodesShort;
		sDownlinkTimeslotsCodesMoreTimeslots moreTimeslots;
	} sDownlinkTimeslotsCodes;

	typedef struct tPdschInfo
	{
		uint8 tfcsID;
		sCommonTimeslotInfo* pCommonTimeslotInfo;		// Optional
		sDownlinkTimeslotsCodes* pPdschTimeslotsCodes;	// Optional
	} sPdschInfo;

	typedef struct tPdschSysInfo
	{
		uint8 pdschIdentity;
		sPdschInfo pdschInfo;
		sTransportFormatSet* pDschTFS;	// Optional
		sTfcs* pDschTFCS;				// Optional
	} sPdschSysInfo;

	typedef struct tPdschSysInfoListSfn 
	{
		sPdschSysInfo pdschSysInfo;
		sSfnTimeInfo* pSfnTimeInfo;	// Optional
	} sPdschSysInfoListSfn;

	typedef struct tPdschSysInfoListSfnList
	{
		uint32 numElem;
		sPdschSysInfoListSfn* pList;
	} sPdschSysInfoListSfnList;

	typedef struct tOpenLoopPowerControlTDD
	{
		uint8 primaryCcpchTxPower;
		uint8* pAlpha;				// Opitonal
		int8 prachConstantValue;	
		int8 dpchConstantValue;
		int8* pPuschConstantValue;	// Optional
	} sOpenLoopPowerControlTDD;

	typedef struct tSysInfoType5ModeSpecificInfoTDD
	{
		sPuschSysInfoListSfnList* pPuschSysInfoListSFN;	// Optional
		sPdschSysInfoListSfnList* pPdschSysInfoListSFN;	// Optional
		sOpenLoopPowerControlTDD openLoopPowerControlTDD;
	} sSysInfoType5ModeSpecificInfoTDD;

	typedef struct tSysInfoType5ModeSpecificInfo
	{
		eSysInfoType5ModeSpecificInfo type;
		union
		{
			sSysInfoType5ModeSpecificInfoFDD* pFdd;
			sSysInfoType5ModeSpecificInfoTDD* pTdd;
		} mode;
	} sSysInfoType5ModeSpecificInfo;

	enum eCommonDynamicTfInfoRlcSizeCommonTDD
	{
		eCommonDynamicTfInfoRlcSizeCommonTDDbitModeRlcSizeInfo = 1,
		eCommonDynamicTfInfoRlcSizeCommonTDDoctetModeRlcSizeInfoType1 = 2
	};

	enum ePrachRachModeSpecificInfo
	{
		ePrachRachModeSpecificInfoFDD = 1,
		ePrachRachModeSpecificInfoTDD = 2
	};

	typedef struct tAvailableSignatures 
	{
		uint32 numbits;
		uint8 data[2];
	} sAvailableSignatures;

	typedef struct tAvailableSubChannelNumbers 
	{
		uint32 numbits;
		uint8 data[2];
	} sAvailableSubChannelNumbers;

	typedef struct tPrachRachModeSpecificInfoFDD 
	{
		sAvailableSignatures availableSignatures;
		uint32 availableSF;
		uint8 preambleScramblingCodeWordNumber;
		uint32 puncturingLimit;
		sAvailableSubChannelNumbers availableSubChannelNumbers;
	} sPrachRachModeSpecificInfoFDD;

	enum eTddPrachCCodeList
	{
		eTddPrachCCodeListSf8 = 1,
		TddPrachCCodeListSf16 = 2
	};

	typedef struct tTDDPrachCCodeListSF
	{
		uint32 numElem;
		uint32 elem[8];
	} sTDDPrachCCodeListSF;

	typedef struct tTDDPrachCCodeList
	{
		eTddPrachCCodeList type;
		union
		{
			sTDDPrachCCodeListSF* pSf8;		/* type = 1 */
			sTDDPrachCCodeListSF* pSf16;	/* type = 2 */
		} prachCCodeList;
	} sTDDPrachCCodeList;

	typedef struct tPrachRachModeSpecificInfoTDD
	{
		uint8 timeslot;
		sTDDPrachCCodeList channelisationCodeList;
		uint32 prachMidamble;	// 0 - direct, 1 - direct inverted
	} sPrachRachModeSpecificInfoTDD;

	typedef struct tPrachRachModeSpecificInfo
	{
		ePrachRachModeSpecificInfo type;
		union 
		{
			sPrachRachModeSpecificInfoFDD* pFdd;	/* type = 1 */
			sPrachRachModeSpecificInfoTDD* pTdd;	/* type = 2 */
		} mode;
	} sPrachRachModeSpecificInfo;

	enum ePrachPartitioning
	{
		ePrachPartitioningFDD = 1,
		ePrachPartitioningTDD = 2
	};

	typedef struct tAccessServiceClassFDDassignedSubChannelNumber 
	{
		uint32 numbits;
		uint8 data[1];
	} sAccessServiceClassFDDassignedSubChannelNumber;

	typedef struct tFullAccessServiceClassFDD
	{
		uint8 availableSignatureStartIndex;
		uint8 availableSignatureEndIndex;
		sAccessServiceClassFDDassignedSubChannelNumber assignedSubChannelNumber;
	} sFullAccessServiceClassFDD;

	typedef struct tASCSettingFDD
	{
		sFullAccessServiceClassFDD* pAccessServiceClassFDD;	// Optional
	} sASCSettingFDD;

	typedef struct tASCSettingFDDList
	{
		uint32 nunElem;
		sASCSettingFDD* pList;
	} sASCSettingFDDList;

	typedef struct tAccessServiceClassTDDchannelisationCodeIndices
	{
		uint32 numbits;
		uint8 data[1];
	} sAccessServiceClassTDDchannelisationCodeIndices;

	enum eAccessServiceClassTDDsubchannelSize
	{
		eAccessServiceClassTDDsubchannelSize1 = 1,	// not used
		eAccessServiceClassTDDsubchannelSize2 = 2,
		eAccessServiceClassTDDsubchannelSize4 = 3,
		eAccessServiceClassTDDsubchannelSize8 = 4
	};

	typedef struct tAccessServiceClassTDDsubchannelSizes2
	{
		uint32* pSubchannels;	// Optional, not a list
	} sAccessServiceClassTDDsubchannelSizes2;

	typedef struct tAccessServiceClassTDDsubchannelSizeSize4Subchannels
	{
		uint32 numbits;
		uint8 data[1];
	} sAccessServiceClassTDDsubchannelSizeSubchannels;

	typedef struct tAccessServiceClassTDDsubchannelSizes4and8
	{
		sAccessServiceClassTDDsubchannelSizeSubchannels* pSubchannels; // Optional	
	} sAccessServiceClassTDDsubchannelSizes4and8;

	typedef struct tAccessServiceClassTDDsubchannelSize
	{
		eAccessServiceClassTDDsubchannelSize type;
		union 
		{
			sAccessServiceClassTDDsubchannelSizes2* pSize2;		/* type = 2 */
			sAccessServiceClassTDDsubchannelSizes4and8* pSize4;	/* type = 3 */
			sAccessServiceClassTDDsubchannelSizes4and8* pSize8;	/* type = 4 */
		} scSize;
	} sAccessServiceClassTDDsubchannelSize;

	typedef struct tAccessServiceClassTDD 
	{
		sAccessServiceClassTDDchannelisationCodeIndices* pChannelisationCodeIndices;	// Optional
		sAccessServiceClassTDDsubchannelSize subchannelSize;
	} sAccessServiceClassTDD;

	typedef struct tASCSettingTDD 
	{
		sAccessServiceClassTDD* pAccessServiceClassTDD;	// Optional
	} sASCSettingTDD;

	typedef struct tASCSettingTDDList
	{
		uint32 numElem;
		sASCSettingTDD* pList;
	} sASCSettingTDDList;

	typedef struct tFullPrachPartitioning 
	{
		ePrachPartitioning type;
		union 
		{
			sASCSettingFDDList* pFdd;	/* type = 1 */
			sASCSettingTDDList* pTdd;	/* type = 2 */
		} mode;
	} sFullPrachPartitioning;

	typedef struct tPersistenceScalingFactorList
	{
		uint32 n;
		uint32 elem[6];
	} sPersistenceScalingFactorList;

	typedef struct tACtoASCMappingTable
	{
		uint32 n;
		uint8 elem[7];
	} sACtoASCMappingTable;

	enum ePrachSysInfoModeSpecific
	{
		ePrachSysInfoModeSpecificFDD = 1,
		ePrachSysInfoModeSpecificTDD = 2	// not used
	};

	typedef struct tFullPrachPowerOffset 
	{
		uint8 powerRampStep;
		uint8 preambleRetransMax;
	} sFullPrachPowerOffset;

	typedef struct tFullRachTransmissionParameters 
	{
		uint8 mmax;
		uint8 nb01Min;
		uint8 nb01Max;
	} sFullRachTransmissionParameters;

	typedef struct tFullAichInfo
	{
		uint8 channelisationCode256;
		bool sttdIndicator;
		uint32 aichTransmissionTiming;
	} sFullAichInfo;

	typedef struct tPrachSystemInformationModeSpecificInfoFDD 
	{
		int8* pPrimaryCpichTxPower;										// Optional
		int8* pConstantValue;											// Optional
		sFullPrachPowerOffset* pPrachPowerOffset;						// Optional
		sFullRachTransmissionParameters* pRachTransmissionParameters;	// Optional
		sFullAichInfo* pAichInfo;										// Optional
	} sPrachSystemInformationModeSpecificInfoFDD;

	typedef struct tPrachSystemInformationModeSpecificInfo
	{
		ePrachSysInfoModeSpecific type;
		union 
		{
			sPrachSystemInformationModeSpecificInfoFDD* pFdd;	/* type = 1 */
		} mode;
	} sPrachSystemInformationModeSpecificInfo;

	typedef struct tPrachSystemInformation
	{
		sPrachRachModeSpecificInfo prachRACHInfo;
		uint8 transportChannelIdentity;
		sTransportFormatSet* pRachTransportFormatSet;					// Optional
		sTfcs* pRachTFCS;												// Optional
		sFullPrachPartitioning* pPrachPartitioning;						// Optional
		sPersistenceScalingFactorList* pPersistenceScalingFactorList;	// Optional
		sACtoASCMappingTable* pAcToAscMappingTable;						// Optional
		sPrachSystemInformationModeSpecificInfo modeSpecificInfo;
	} sPrachSystemInformation;

	enum eSecondaryCcpchModeSpecificInfo
	{
		eSecondaryCcpchModeSpecificInfoFDD = 1,
		eSecondaryCcpchModeSpecificInfoTDD = 2
	};

	typedef struct tSecondaryCcpchModeSpecificInfoFDD
	{
		uint32 dummy1;
		sSecondaryCpichInfo* pDummy2;		// Optional
		uint8* pSecondaryScramblingCode;	// Optional
		bool sttdIndicator;
		sSF256AndCodeNumber sfAndCodeNumber;
		bool pilotSymbolExistence;
		bool tfciExistence;
		uint32 positionFixedOrFlexible;
		uint8 timingOffset;
	} sSecondaryCcpchModeSpecificInfoFDD;

	typedef struct tSCcpchChannelisationCodeList
	{
		uint32 n;
		uint32 elem[16];
	} sSCcpchChannelisationCodeList;

	typedef struct tSecondaryCcpchModeSpecificInfoTDD 
	{
		sCommonTimeslotInfoSCCPCH commonTimeslotInfo;
		sIndividualTimeslotInfo individualTimeslotInfo;
		sSCcpchChannelisationCodeList channelisationCode;
	} sSecondaryCcpchModeSpecificInfoTDD;

	typedef struct tSecondaryCcpchModeSpecificInfo
	{
		eSecondaryCcpchModeSpecificInfo type;
		union
		{
			sSecondaryCcpchModeSpecificInfoFDD* pFdd;	/* type = 1 */
			sSecondaryCcpchModeSpecificInfoTDD* pTdd;	/* type = 2 */
		} mode;
	} sSecondaryCcpchModeSpecificInfo;

	typedef struct tFachPchInformation
	{
		sTransportFormatSet transportFormatSet;
		uint8 transportChannelIdentity;
		bool ctchIndicator;
	} sFachPchInformation;

	typedef struct tFachPchInformationList
	{
		uint32 numElem;
		sFachPchInformation* pList;
	} sFachPchInformationList;

	enum ePichInfo
	{
		ePichInfoFDD = 1,
		ePichInfoTDD = 2
	};

	typedef struct tPichInfoFDD
	{
		uint8 channelisationCode256;
		uint32 piCountPerFrame;
		bool sttdIndicator;
	} sPichInfoFDD;

	typedef struct tPichInfoTDD
	{
		uint32* pChannelisationCode;							// Optional
		uint8* pTimeslot;										// Optional
		sMidambleShiftAndBurstType midambleShiftAndBurstType;
		sRepPerLengthOffsetPich* pRepetitionPeriodLengthOffset;	// Optional
		uint32 pagingIndicatorLength;
		uint32 nGAP;
		uint8 nPCH;
	} sPichInfoTDD;

	typedef struct tFullPichInfo
	{
		ePichInfo type;
		union 
		{
			sPichInfoFDD* pFdd;	/* type = 1 */
			sPichInfoTDD* pTdd;	/* type = 2 */
		} info;
	} sFullPichInfo;

	typedef struct tSccpchSystemInformation
	{
		sSecondaryCcpchModeSpecificInfo secondaryCcpchInfo;
		sTfcs* pTfcs;										// Optional
		sFachPchInformationList* pFachPchInformationList;	// Optional
		sFullPichInfo* pPichInfo;							// Optional
	} sSccpchSystemInformation;

	typedef struct tSccpchSystemInformationList
	{
		uint32 numElem;
		sSccpchSystemInformation* pList;
	} sSccpchSystemInformationList;

	typedef struct tCbsDrxLevel1Information
	{
		uint16 ctchAllocationPeriod;
		uint8 cbsFrameOffset;
	} sCbsDrxLevel1Information;

	typedef struct tUschTransportChannelsInfo
	{
		uint8 uschTransportChannelIdentity;
		sTransportFormatSet uschTFS;
	} sUschTransportChannelsInfo;

	typedef struct tUschTransportChannelsInfoList
	{
		uint32 numElem;
		sUschTransportChannelsInfo* pList;
	} sUschTransportChannelsInfoList;

	typedef struct tPuschSysInfoHCRr5
	{
		uint8 puschIdentity;
		sPuschInfo puschInfo;
		sUschTransportChannelsInfoList* pUschTransportChannelsInfo;	// Optional
		sTfcs* pUschTFCS;											// Optional
	} sPuschSysInfoHCRr5;

	typedef struct tPuschSysInfoListSfnHCRr5 
	{
		sPuschSysInfoHCRr5 puschSysInfo;
		sSfnTimeInfo* pSfnTimeInfo;	// Optional
	} sPuschSysInfoListSfnHCRr5;

	typedef struct tPuschSysInfoListSfnHCRr5List
	{
		uint32 numElem;
		sPuschSysInfoListSfnHCRr5* pList;
	} sPuschSysInfoListSfnHCRr5List;

	typedef struct tDschTransportChannelsInfo
	{
		uint8 dschTransportChannelIdentity;
		sTransportFormatSet dschTFS;
	} sDschTransportChannelsInfo;

	typedef struct tDschTransportChannelsInfoList
	{
		uint32 numElem;
		sDschTransportChannelsInfo* pList;
	} sDschTransportChannelsInfoList;

	typedef struct tPdschSysInfoHCRr5
	{
		uint8 pdschIdentity;
		sPdschInfo pdschInfo;
		sDschTransportChannelsInfoList* pDschTransportChannelsInfo;	// Optional
		sTfcs* pDschTFCS;	// Optional
	} sPdschSysInfoHCRr5;

	typedef struct tPdschSysInfoListSfnHCRr5
	{
		sPdschSysInfoHCRr5 pdschSysInfo;
		sSfnTimeInfo* pSfnTimeInfo;	// Optional
	} sPdschSysInfoListSfnHCRr5;

	typedef struct tPdschSysInfoListSfnHCRr5List
	{
		uint32 numElem;
		sPdschSysInfoListSfnHCRr5* pList;
	} sPdschSysInfoListSfnHCRr5List;

	typedef struct tSysInfoType5v590extIEsHCRr5SpecificInfo
	{
		sPuschSysInfoListSfnHCRr5List* pPuschSysInfoListSFN;	// Optional
		sPdschSysInfoListSfnHCRr5List* pPdschSysInfoListSFN;	// Optional
	} sSysInfoType5v590extIEsHCRr5SpecificInfo;

	typedef struct tSysInfoType5v590extIEs 
	{
		sSysInfoType5v590extIEsHCRr5SpecificInfo* pHcrR5SpecificInfo;	// Optional
	} sSysInfoType5v590extIEs;

	typedef struct tSysInfoType5v680extIEs
	{
		uint32* pHsdpaCellIndicator;	// Optional
	} sSysInfoType5v680extIEs;

	enum eSysInfoType5V690extIEsSccpchSystemInformationMBMS
	{
		eSysInfoType5V690extIEsSccpchSystemInformationMBMSmcchOnSCCPCHusedForNonMBMS = 1,
		eSysInfoType5V690extIEsSccpchSystemInformationMBMSmcchOnSCCPCHusedOnlyForMBMS = 2
	};

	typedef struct tUmRlcOutOSeqDeliveryInfoR6
	{
		uint32* pTimerOSD;	// Optional
		uint32 windowSizeOSD;
	} sUmRlcOutOSeqDeliveryInfoR6;

	typedef struct tRlcInfoMCCHr6 
	{
		uint32 dlUmRlcLiSize;
		sUmRlcOutOSeqDeliveryInfoR6* pDlUmRlcOutOSeqDeliveryInfo;	// Optional
	} sRlcInfoMCCHr6;

	typedef struct tMbmsMcchConfigurationInfoR6
	{
		uint8 accessInfoPeriodCoefficient;
		uint8 repetitionPeriodCoefficient;
		uint8 modificationPeriodCoefficient;
		sRlcInfoMCCHr6 rlcInfo;
		uint32* pTctfPresence;	// Optional
	} sMbmsMcchConfigurationInfoR6;

	enum eSecondaryCCPCHInfoMBMSr6ModeSpecificInfo
	{
		eSecondaryCCPCHInfoMBMSr6ModeSpecificInfoFDD = 1,
		eSecondaryCCPCHInfoMBMSr6ModeSpecificInfoTDD384 = 2,
		eSecondaryCCPCHInfoMBMSr6ModeSpecificInfoTDD128 = 3
	};

	typedef struct tSecondaryCCPCHInfoMBMSr6ModeSpecificInfoFDD
	{
		uint8* pSecondaryScramblingCode;	// Optional
		bool sttdIndicator;
		sSF256AndCodeNumber sfAndCodeNumber;
		uint8 timingOffset;
	} sSecondaryCCPCHInfoMBMSr6ModeSpecificInfoFDD;

	typedef struct tCommonTimeslotInfoMBMS
	{
		uint32 secondInterleavingMode;
		uint32* pTfciCoding;		// Optional
		uint32 puncturingLimit;
	} sCommonTimeslotInfoMBMS;

	typedef struct tSecondaryCCPCHInfoMBMSr6ModeSpecificInfoTDD384
	{
		sCommonTimeslotInfoMBMS commonTimeslotInfoMBMS;
		sDownlinkTimeslotsCodes downlinkTimeslotsCodes;
	} sSecondaryCCPCHInfoMBMSr6ModeSpecificInfoTDD384;

	typedef struct tDownlinkTimeslotsCodesLCRr4
	{
		sIndividualTimeslotInfoLCRr4 firstIndividualTimeslotInfo;
		sDlTsChannelisationCodesShortCodesRepresentation dlTsChannelisationCodesShort;
		sDownlinkTimeslotsCodesLCRr4MoreTimeslots moreTimeslots;
	} sDownlinkTimeslotsCodesLCRr4;

	typedef struct tSecondaryCCPCHInfoMBMSr6ModeSpecificInfoTDD128
	{
		sCommonTimeslotInfoMBMS commonTimeslotInfoMBMS;
		sDownlinkTimeslotsCodesLCRr4 downlinkTimeslotsCodes;
	} sSecondaryCCPCHInfoMBMSr6ModeSpecificInfoTDD128;

	typedef struct tSecondaryCCPCHInfoMBMSr6ModeSpecificInfo
	{
		eSecondaryCCPCHInfoMBMSr6ModeSpecificInfo type;
		union
		{
			sSecondaryCCPCHInfoMBMSr6ModeSpecificInfoFDD* pFdd;			/* type = 1 */
			sSecondaryCCPCHInfoMBMSr6ModeSpecificInfoTDD384* pTdd384;	/* type = 2 */
			sSecondaryCCPCHInfoMBMSr6ModeSpecificInfoTDD128* pTdd128;	/* type = 3 */
		} mode;
	} sSecondaryCCPCHInfoMBMSr6ModeSpecificInfo;

	typedef struct tSccpchSystemInformationMBMSr6FachCarryingMCCH
	{
		sTransportFormatSet mcchTransportFormatSet;
		sMbmsMcchConfigurationInfoR6 mcchConfigurationInfo;
	} sSccpchSystemInformationMBMSr6FachCarryingMCCH;

	typedef struct tTransportFormatSetList
	{
		uint32 numElem;
		sTransportFormatSet* pList;
	} sTransportFormatSetList;

	enum eBmsMschSchedulingInfo
	{
		ebmsMschSchedulingInfoSchedulingPeriod32 = 1,
		ebmsMschSchedulingInfoSchedulingPeriod64 = 2,
		ebmsMschSchedulingInfoSchedulingPeriod128 = 3,
		ebmsMschSchedulingInfoSchedulingPeriod256 = 4,
		ebmsMschSchedulingInfoSchedulingPeriod512 = 5,
		ebmsMschSchedulingInfoSchedulingPeriod1024 = 6
	};

	typedef struct tBmsMschSchedulingInfo
	{
		eBmsMschSchedulingInfo type;
		union
		{
			uint8 schedulingPeriod32;	/* type = 1 */
			uint8 schedulingPeriod64;	/* type = 2 */
			uint8 schedulingPeriod128;	/* type = 3 */
			uint8 schedulingPeriod256;	/* type = 4 */
			uint16 schedulingPeriod512;	/* type = 5 */
			uint16 schedulingPeriod1024;/* type = 6 */
		} info;
	} sBmsMschSchedulingInfo;

	typedef struct tMbmsMschConfigurationInfoR6
	{
		sBmsMschSchedulingInfo* pMschShedulingInfo;	// Optional
		uint32* pRlcInfo_dlUmRlcLIsize;				// Optional
		uint32* pTctfPresence;						// Optional
	} sMbmsMschConfigurationInfoR6;

	typedef struct tSccpchSystemInformationMBMSr6FachCarryingMSCH
	{
		sTransportFormatSet mschtransportFormatSet;
		sMbmsMschConfigurationInfoR6 dummy;
	} sSccpchSystemInformationMBMSr6FachCarryingMSCH;

	typedef struct tSccpchSystemInformationMBMSr6
	{
		sSecondaryCCPCHInfoMBMSr6ModeSpecificInfo secondaryCCPCHInfoMBMS;
		sTfcs transportFormatCombinationSet;
		sSccpchSystemInformationMBMSr6FachCarryingMCCH fachCarryingMCCH;
		sTransportFormatSetList* pFachCarryingMtchList;						// Optional
		sSccpchSystemInformationMBMSr6FachCarryingMSCH* pFachCarryingMSCH;	// Optional
	} sSccpchSystemInformationMBMSr6;

	typedef struct tSysInfoType5V690extIEsSccpchSystemInformationMBMS
	{
		eSysInfoType5V690extIEsSccpchSystemInformationMBMS type;
		union
		{
			sMbmsMcchConfigurationInfoR6* pMcchOnSCCPCHusedForNonMBMS;		/* type = 1 */
			sSccpchSystemInformationMBMSr6* pMcchOnSCCPCHusedOnlyForMBMS;	/* type = 2 */
		} info;
	} sSysInfoType5V690extIEsSccpchSystemInformationMBMS;

	typedef struct tAdditionalPrachTFandTfcsCcchIEs
	{
		sFullPowerOffsetInformation powerOffsetInformation;
		sOctetModeRlcSizeInfoType2 dynamicTFInformationCCCH;
	} sAdditionalPrachTFandTfcsCcchIEs;

	typedef struct tAdditionalPrachTFandTfcsCcch
	{
		sAdditionalPrachTFandTfcsCcchIEs* pAdditionalPrachTFandTfcsCcchIEs;	// Optional
	} sAdditionalPrachTFandTfcsCcch;

	typedef struct tAdditionalPrachTFandTfcsCcchList
	{
		uint32 numElem;
		sAdditionalPrachTFandTfcsCcch* pList;
	} sAdditionalPrachTFandTfcsCcchList;

	typedef struct tSysInfoType5v690extIEs
	{
		uint32* pEdchCellIndicator;															// Optional
		sSysInfoType5V690extIEsSccpchSystemInformationMBMS* pSccpchSystemInformationMBMS;	// Optional
		sAdditionalPrachTFandTfcsCcchList* pAdditionalPrachTFandTfcsCcchList;				// Optional
		uint32* pCbsDrxLevel1InformationExtension;											// Optional
	} sSysInfoType5v690extIEs;

	enum eSysInfoType5v770extIEsModeSpecificInfo
	{
		eSysInfoType5v770extIEsModeSpecificInfoFDD = 1,
		eSysInfoType5v770extIEsModeSpecificInfoTDD768 = 2, 
		eSysInfoType5v770extIEsModeSpecificInfoTDD123 = 3
	};

	typedef struct tCommonRBMappingInfo
	{
		uint8 logicalChannelIdentity;
		uint8 macEhsQueueId;
	} sCommonRBMappingInfo;

	typedef struct tCommonMACehsReorderingQueue
	{
		uint8 macEhsQueueId;
		uint32 t1ReleaseTimer;
		uint32* pReorderingResetTimer;	// Optional
		uint32 macEhsWindowSize;
	} sCommonMACehsReorderingQueue;

	typedef struct tCommonMACehsReorderingQueueList
	{
		uint32 numElem;
		sCommonMACehsReorderingQueue* pList;
	} sCommonMACehsReorderingQueueList;

	typedef struct tHsScchSystemInfoHsScchChannelisationCodeInfo
	{
		uint32 n;
		uint8 elem[4];
	} sHsScchSystemInfoHsScchChannelisationCodeInfo;

	typedef struct tHsScchSystemInfo
	{
		uint8* pDlScramblingCode;	// Optional
		sHsScchSystemInfoHsScchChannelisationCodeInfo hSScchChannelisationCodeInfo;
	} sHsScchSystemInfo;

	enum eHarqInfoMemoryPartitioning
	{
		eHarqInfoMemoryPartitioningImplicit = 1,	// not used
		eHarqInfoMemoryPartitioningExplicit = 2
	};

	typedef struct tHarqInfoMemoryPartitioningExplicit
	{
		uint32 n;
		uint32 elem[8];
	} sHarqInfoMemoryPartitioningExplicit;

	typedef struct tHarqInfoMemoryPartitioning
	{
		eHarqInfoMemoryPartitioning type;
		union
		{
			sHarqInfoMemoryPartitioningExplicit* pExplicit;	/* tYPE = 2 */
		} particion;
	} sHarqInfoMemoryPartitioning;

	typedef struct tHarqInfo
	{
		uint8 numberOfProcesses;
		sHarqInfoMemoryPartitioning memoryPartitioning;
	} sHarqInfo;

	typedef struct tHsDschCommonSystemInformationCommonHrntiInformation
	{
		uint32 n;
		sBitString32 elem[4];
	} sHsDschCommonSystemInformationCommonHrntiInformation;

	typedef struct tHsDschCommonSystemInformation
	{
		sCommonRBMappingInfo ccchMappingInfo;
		sCommonRBMappingInfo* pSrb1MappingInfo;	// Optional
		sCommonMACehsReorderingQueueList commonMACehsReorderingQueueList;
		sHsScchSystemInfo hsScchSystemInfo;
		sHarqInfo harqSystemInfo;
		sHsDschCommonSystemInformationCommonHrntiInformation commonHrntiInformation;
		sBitString32 bcchSpecificHrnti;
	} sHsDschCommonSystemInformation;

	typedef struct tPichForHsdpsSupportedPaging
	{
		sFullPichInfo hsdpaAssociatedPichInfo;
		uint8 hsPdschChannelisationCode;
	} sPichForHsdpsSupportedPaging;

	typedef struct tPichForHsdpsSupportedPagingList
	{
		uint32 numElem;
		sPichForHsdpsSupportedPaging* pList;
	} sPichForHsdpsSupportedPagingList;

	typedef struct tHsDschPagingSystemInformationTransportBlockSizeList
	{
		uint32 n;
		uint8 elem[2];
	} sHsDschPagingSystemInformationTransportBlockSizeList;

	typedef struct tHsDschPagingSystemInformation
	{
		uint8* pDlScramblingCode;	// Optional
		sPichForHsdpsSupportedPagingList pichForHSDPASupportedPagingList;
		uint8 numberOfPcchTransmissions;
		sHsDschPagingSystemInformationTransportBlockSizeList transportBlockSizeList;
	} sHsDschPagingSystemInformation;

	typedef struct tSysInfoType5v770extIEsModeSpecificInfoFDD
	{
		sHsDschCommonSystemInformation hsDschCommonSystemInformation;
		sHsDschPagingSystemInformation* pHsDschPagingSystemInformation;	// Optional
	} sSysInfoType5v770extIEsModeSpecificInfoFDD;

	enum eMidambleShiftAndBurstTypeVHCRburstType
	{
		eMidambleShiftAndBurstTypeVHCRburstType1 = 1,
		eMidambleShiftAndBurstTypeVHCRburstType2 = 2,
		eMidambleShiftAndBurstTypeVHCRburstType3 = 3,
		eMidambleShiftAndBurstTypeVHCRburstTypeMbsfnBurstType4 = 4	// not used
	};

	enum eMidambleShiftAndBurstTypeVHCRburstTypeMidambleAllocationMode
	{
		eMidambleShiftAndBurstTypeVHCRburstTypeMidambleAllocationModeDefault = 1,	// not used
		eMidambleShiftAndBurstTypeVHCRburstTypeMidambleAllocationModeCommon = 2,	// not used
		eMidambleShiftAndBurstTypeVHCRburstTypeMidambleAllocationModeUeSpecific = 3
	};

   typedef struct tMidambleShiftAndBurstTypeVHCRburstTypeMidambleAllocationMode
   {
      eMidambleShiftAndBurstTypeVHCRburstTypeMidambleAllocationMode type;
      union
	  {
         uint8 ueSpecificMidamble_midambleShift;	/* type = 3 */
      } allocMode;
   } sMidambleShiftAndBurstTypeVHCRburstTypeMidambleAllocationMode;

	typedef struct tMidambleShiftAndBurstTypeVHCRburstTypetypes 
	{
		uint32 midambleConfigurationBurstType1and3;
		sMidambleShiftAndBurstTypeVHCRburstTypeMidambleAllocationMode midambleAllocationMode;
	} sMidambleShiftAndBurstTypeVHCRburstTypetypes;

	typedef struct tMidambleShiftAndBurstTypeVHCRburstType
	{
		eMidambleShiftAndBurstTypeVHCRburstType type;
		union
		{
			sMidambleShiftAndBurstTypeVHCRburstTypetypes *type1;	/* type = 1 */
			sMidambleShiftAndBurstTypeVHCRburstTypetypes *type2;	/* type = 2 */
			sMidambleShiftAndBurstTypeVHCRburstTypetypes *type3;	/* type = 3 */
		} burst;
	} sMidambleShiftAndBurstTypeVHCRburstType;

	typedef struct tIndividualTimeslotInfoVHCR
	{
		uint8 timeslotNumber;
		bool tfciExistence;
		sMidambleShiftAndBurstTypeVHCRburstType midambleShiftAndBurstTypeVHCRburstType;
	} sIndividualTimeslotInfoVHCR;

	typedef struct tUlTsChannelisationCodeListVHCR
	{
		uint32 n;
		uint32 elem[2];
	} sUlTsChannelisationCodeListVHCR;

	enum eUplinkTimeslotsCodesVHCRMoreTimeslots
	{
		eUplinkTimeslotsCodesVHCRMoreTimeslotsNoMore = 1,	// not used
		eUplinkTimeslotsCodesVHCRMoreTimeslotsAdditionalTimeslots = 2
	};

	enum eUplinkTimeslotsCodesVHCRmoreTimeslotsAdditionalTimeslots
	{
		eUplinkTimeslotsCodesVHCRmoreTimeslotsAdditionalTimeslotsConsecutive = 1,
		eUplinkTimeslotsCodesVHCRmoreTimeslotsAdditionalTimeslotsTimeslotList = 2
	};

	enum eUplinkAdditionalTimeslotsVHCRparameters
	{
		eUplinkAdditionalTimeslotsVHCRparametersSameAsLast = 1,
		eUplinkAdditionalTimeslotsVHCRparametersNewParameters = 2
	};

	typedef struct tUplinkAdditionalTimeslotsVhcrParametersNewParameters 
	{
		sIndividualTimeslotInfoVHCR individualTimeslotInfo;
		sUlTsChannelisationCodeList ulTsChannelisationCodeList;
	} sUplinkAdditionalTimeslotsVhcrParametersNewParameters;

	typedef struct tUplinkAdditionalTimeslotsVHCRparameters
	{
		eUplinkAdditionalTimeslotsVHCRparameters type;
		union
		{
			uint8 sameAsLast_timeslotNumber;										/* type = 1 */
			sUplinkAdditionalTimeslotsVhcrParametersNewParameters* pNewParameters;	/* type = 2 */
		} params;
	} sUplinkAdditionalTimeslotsVHCRparameters;

	typedef struct tUplinkAdditionalTimeslotsVHCRparametersList
	{
		uint32 numElem;
		sUplinkAdditionalTimeslotsVHCRparameters* pList;
	} sUplinkAdditionalTimeslotsVHCRparametersList;

	typedef struct tUplinkTimeslotsCodesVHCRmoreTimeslotsAdditionalTimeslots
	{
		eUplinkTimeslotsCodesVHCRmoreTimeslotsAdditionalTimeslots type;
		union
		{
			uint8 consecutive_numAdditionalTimeslots;						/* type = 1 */
			sUplinkAdditionalTimeslotsVHCRparametersList* pTimeslotList;	/* type = 2 */
		} additionalSlots;
	} sUplinkTimeslotsCodesVHCRmoreTimeslotsAdditionalTimeslots;

	typedef struct tUplinkTimeslotsCodesVHCRMoreTimeslots
	{
		eUplinkTimeslotsCodesVHCRMoreTimeslots type;
		union
		{
			sUplinkTimeslotsCodesVHCRmoreTimeslotsAdditionalTimeslots* pAdditionalTimeslots;	/* type = 2 */
		} tslots;
	} sUplinkTimeslotsCodesVHCRMoreTimeslots;

	typedef struct tUplinkTimeslotsCodesVHCR
	{
		bool dynamicSFusage;
		sIndividualTimeslotInfoVHCR firstIndividualTimeslotInfo;
		sUlTsChannelisationCodeListVHCR ulTsChannelisationCodeList;
		sUplinkTimeslotsCodesVHCRMoreTimeslots moreTimeslots;
	} sUplinkTimeslotsCodesVHCR;

	typedef struct tPuschInfoVHCR
	{
		uint8 tfcsID;
		sCommonTimeslotInfo* pCommonTimeslotInfo;				// Optional
		sUplinkTimeslotsCodesVHCR* pPuschTimeslotsCodesVHCR;	// Opitonal
	} sPuschInfoVHCR;

	typedef struct tPuschSysInfoVHCR
	{
		uint8 puschIdentity;
		sPuschInfoVHCR puschInfoVHCR;
		sUschTransportChannelsInfoList* pUschTransportChannelsInfo;	// Optional
		sTfcs* pUschTFCS;											// Optional
	} sPuschSysInfoVHCR;

	typedef struct tPuschSysInfoListSfnVHCR
	{
		sPuschSysInfoVHCR puschSysInfoVHCR;
		sSfnTimeInfo* pSfnTimeInfo;	// Optional
	} sPuschSysInfoListSfnVHCR;

	typedef struct tPuschSysInfoListSfnVHCRList
	{
		uint32 numElem;
		sPuschSysInfoListSfnVHCR* pList;
	} sPuschSysInfoListSfnVHCRList;

	enum ePdschInfoR7TDDoption
	{
		ePdschInfoR7TDDoptionTDD384 = 1,
		ePdschInfoR7TDDoptionTDD768 = 2,
		ePdschInfoR7TDDoptionTDD128 = 3
	};

	typedef struct tPdschInfoR7TDDoptionTDD384
	{
		sDownlinkTimeslotsCodes* pPdschTimeslotsCodes;	// Optional
	} sPdschInfoR7TDDoptionTDD384;

	enum eDlTsChannelisationCodesShortVHCRcodesRepresentation
	{
		eDlTsChannelisationCodesShortVHCRcodesRepresentationConsecutive = 1,
		eDlTsChannelisationCodesShortVHCRcodesRepresentationBitMap = 2
	};

	typedef struct tDlTsChannelisationCodesShortVHCRcodesRepresentationConsecutive
	{
		uint32 firstChannelisationCode;
		uint32 lastChannelisationCode;
	} sDlTsChannelisationCodesShortVHCRcodesRepresentationConsecutive;

	typedef struct tDlTsChannelisationCodesShortVHCRcodesRepresentationBitmap
	{
		uint32 numbits;
		uint8 data[4];
	} sDlTsChannelisationCodesShortVHCRcodesRepresentationBitmap;

	typedef struct tDlTsChannelisationCodesShortVHCRcodesRepresentation
	{
		eDlTsChannelisationCodesShortVHCRcodesRepresentation type;
		union
		{
			sDlTsChannelisationCodesShortVHCRcodesRepresentationConsecutive* pCconsecutive;	/* type = 1 */
			sDlTsChannelisationCodesShortVHCRcodesRepresentationBitmap* pBitmap;			/* type = 2 */
		} codesRepresentation;
	} sDlTsChannelisationCodesShortVHCRcodesRepresentation;

	enum eDownlinkTimeslotsCodesVHCRmoreTimeslots
	{
		eDownlinkTimeslotsCodesVHCRmoreTimeslotsNoMore = 1, // not used
		eDownlinkTimeslotsCodesVHCRmoreTimeslotsAdditionalTimeslots = 2
	};

	enum eDownlinkTimeslotsCodesHcrMoreTimeslotsAdditionalTimeslots
	{
		eDownlinkTimeslotsCodesHcrMoreTimeslotsAdditionalTimeslotsConsecutive = 1,
		eDownlinkTimeslotsCodesHcrMoreTimeslotsAdditionalTimeslotsTimeslotList = 2
	};

	enum eDownlinkAdditionalTimeslotsVHCRparameters
	{
		eDownlinkAdditionalTimeslotsVHCRparametersSameAsLast = 1,
		eDownlinkAdditionalTimeslotsVHCRparametersNewParameters = 2
	};

	typedef struct tDownlinkAdditionalTimeslotsVHCRparametersNewParameters
	{
		sIndividualTimeslotInfoVHCR individualTimeslotInfo;
		sDlTsChannelisationCodesShortVHCRcodesRepresentation dlTsChannelisationCodesShort;
	} sDownlinkAdditionalTimeslotsVHCRparametersNewParameters;

	typedef struct tDownlinkAdditionalTimeslotsVHCRparameters
	{
		eDownlinkAdditionalTimeslotsVHCRparameters type;
		union
		{
			uint8 sameAsLast_timeslotNumber;											/* type = 1 */
			sDownlinkAdditionalTimeslotsVHCRparametersNewParameters* pNewParameters;	/* type = 2 */
		} params;
	} sDownlinkAdditionalTimeslotsVHCRparameters;

	typedef struct tDownlinkAdditionalTimeslotsVHCRparametersList
	{
		uint32 numElem;
		sDownlinkAdditionalTimeslotsVHCRparameters* pList;
	} sDownlinkAdditionalTimeslotsVHCRparametersList;

	typedef struct tDownlinkTimeslotsCodesHcrMoreTimeslotsAdditionalTimeslots
	{
		eDownlinkTimeslotsCodesHcrMoreTimeslotsAdditionalTimeslots type;
		union
		{
			uint8 consecutive;												/* type = 1 */
			sDownlinkAdditionalTimeslotsVHCRparametersList* pTimeslotList;	/* type = 2 */
		} tslots;
	} sDownlinkTimeslotsCodesHcrMoreTimeslotsAdditionalTimeslots;

	typedef struct tDownlinkTimeslotsCodesVHCRmoreTimeslots
	{
		eDownlinkTimeslotsCodesVHCRmoreTimeslots type;
		union
		{
			sDownlinkTimeslotsCodesHcrMoreTimeslotsAdditionalTimeslots* pAdditionalTimeslots;	/* type = 2 */
		} tslots;
	} sDownlinkTimeslotsCodesVHCRmoreTimeslots;

	typedef struct tDownlinkTimeslotsCodesVHCR
	{
		sIndividualTimeslotInfoVHCR firstIndividualTimeslotInfo;
		sDlTsChannelisationCodesShortVHCRcodesRepresentation dlTsChannelisationCodesShort;
		sDownlinkTimeslotsCodesVHCRmoreTimeslots moreTimeslots;
	} sDownlinkTimeslotsCodesVHCR;

	typedef struct tPdschInfoR7TDDoptionTDD768
	{
		sDownlinkTimeslotsCodesVHCR* pPdschTimeslotsCodes;	// Optional
	} sPdschInfoR7TDDoptionTDD768;

	typedef struct tPdcshInfoR7TDDoptionTDD128
	{
		sDownlinkTimeslotsCodesLCRr4* pPdschTimeslotsCodes;	// Optional
	} sPdcshInfoR7TDDoptionTDD128;

	typedef struct tPdschInfoR7TDDoption
	{
		ePdschInfoR7TDDoption type;
		union
		{
			sPdschInfoR7TDDoptionTDD384* pTdd384;	/* type = 1 */
			sPdschInfoR7TDDoptionTDD768* pTdd768;	/* type = 2 */
			sPdcshInfoR7TDDoptionTDD128* pTdd128;	/* type = 3 */
		} option;
	} sPdschInfoR7TDDoption;

	typedef struct tPdschInfoR7 
	{
		uint8 tfcsID;
		sCommonTimeslotInfo* pCmmonTimeslotInfo;	// Optional
		sPdschInfoR7TDDoption tddOption;
	} sPdschInfoR7;

	typedef struct tPdschSysInfoVHCRr7
	{
		uint8 pdschIdentity;
		sPdschInfoR7 pdschInfo;
		sDschTransportChannelsInfoList* pDschTransportChannelsInfo;	// Optional
		sTfcs* pDschTFCS;	// Optional
	} sPdschSysInfoVHCRr7;

	typedef struct tPdschSysInfoVHCRr7List
	{
		uint32 numElem;
		sPdschSysInfoVHCRr7* pList;
	} sPdschSysInfoVHCRr7List;

	enum eTDD768PrachCcodeList
	{
		eTDD768PrachCcodeListSF32 = 1,
		eTDD768PrachCcodeListSF16 = 2
	};

	typedef struct tTDD768PrachCcodeListtype
	{
		uint32 n;
		uint32 elem[16];
	} sTDD768PrachCcodeListtype;

	typedef struct tTDD768PrachCcodeList
	{
		eTDD768PrachCcodeList type;
		union
		{
			sTDD768PrachCcodeListtype *sf32;	/* type = 1 */
			sTDD768PrachCcodeListtype *sf16;	/* type = 2 */
		} ccodelist;
	} sTDD768PrachCcodeList;

	typedef struct tPrachRachInfoVHCRr7
	{
		uint8 timeslot;
		sTDD768PrachCcodeList channelisationCodeList;
		uint32 prachMidamble;
	} sPrachRachInfoVHCRr7;

	typedef struct tPrachSystemInformationVHCRr7
	{
		sPrachRachInfoVHCRr7 prachRachInfo;
		uint32* pPrachPartitioning;	// Optional
	} sPrachSystemInformationVHCRr7;

	typedef struct tPrachSystemInformationVHCRr7List
	{
		uint32 numElem;
		sPrachSystemInformationVHCRr7* pList;
	} sPrachSystemInformationVHCRr7List;

	typedef struct tSysInfoType5v770extIEsModeSpecificInfoTDD768 
	{
		sPuschSysInfoListSfnVHCRList* pPuschSysInfoListSFN;				// Optional
		sPdschSysInfoVHCRr7List* pPdschSysInfoListSFN;					// Optional
		sPrachSystemInformationVHCRr7List* pPrachSystemInformationList;	// Optional
	} sSysInfoType5v770extIEsModeSpecificInfoTDD768;

	typedef struct tSyncUlCodesBitmapList
	{
		uint32 numElem;
		sSyncUlCodesBitmap* pList;
	} sSyncUlCodesBitmapList;

	typedef struct tSysInfoType5v770extIEsModeSpecificInfoTDD128
	{
		sSyncUlCodesBitmapList* pPprachSystemInformationList;	// Optional
	} sSysInfoType5v770extIEsModeSpecificInfoTDD128;

	typedef struct tSysInfoType5v770extIEsModeSpecificInfo
	{
		eSysInfoType5v770extIEsModeSpecificInfo type;
		union
		{
			sSysInfoType5v770extIEsModeSpecificInfoFDD* pFdd;		/* type = 1 */
			sSysInfoType5v770extIEsModeSpecificInfoTDD768* pTdd768;	/* type = 2 */
			sSysInfoType5v770extIEsModeSpecificInfoTDD128* pTdd128;	/* type = 3 */
		} mode;
	} sSysInfoType5v770extIEsModeSpecificInfo;

	enum eSecondaryCcpchInfoHcrVHCRr7modeSpecificInfo
	{
		eSecondaryCcpchInfoHcrVHCRr7modeSpecificInfoTDD384 = 1,
		eSecondaryCcpchInfoHcrVHCRr7modeSpecificInfoTDD768 = 2
	};

	enum eMidambleShiftAndBurstTypeR7
	{
		eMidambleShiftAndBurstTypeR71 = 1,
		eMidambleShiftAndBurstTypeR72 = 2,
		eMidambleShiftAndBurstTypeR73 = 3,
		eMidambleShiftAndBurstTypeR7MbsfnBurstType4 = 4	// not used
	};

	enum eMidambleShiftAndBurstTypeR7MidambleAllocationMode
	{
		eMidambleShiftAndBurstTypeR7MidambleAllocationModeDefault = 1,	// not used
		eMidambleShiftAndBurstTypeR7MidambleAllocationModeCommon = 2,	// not used
		eMidambleShiftAndBurstTypeR7MidambleAllocationModeUeSpecific = 3
	};

	typedef struct tMidambleShiftAndBurstTypeR7MidambleAllocationMode
	{
		eMidambleShiftAndBurstTypeR7MidambleAllocationMode type;
		union
		{
			uint8 ueSpecificMidamble_midambleShift;	/* type = 3 */
		} mode;
	} sMidambleShiftAndBurstTypeR7MidambleAllocationMode;

   typedef struct tMidambleShiftAndBurstTypeR7BurstTypetype
   {
      uint32 midambleConfigurationBurstType;
      sMidambleShiftAndBurstTypeR7MidambleAllocationMode midambleAllocationMode;
   } sMidambleShiftAndBurstTypeR7BurstTypetype;

	typedef struct tMidambleShiftAndBurstTypeR7BurstType
	{
		eMidambleShiftAndBurstTypeR7 type;
		union
		{
			sMidambleShiftAndBurstTypeR7BurstTypetype *type1;	/* type = 1 */
			sMidambleShiftAndBurstTypeR7BurstTypetype *type2;	/* type = 2 */
			sMidambleShiftAndBurstTypeR7BurstTypetype *type3;	/* type = 3 */
		} burstType;
	} sMidambleShiftAndBurstTypeR7;

	typedef struct tIndividualTimeslotInfoR7
	{
		uint8 timeslotNumber;
		bool tfciExistence;
		sMidambleShiftAndBurstTypeR7 midambleShiftAndBurstType;
	} sIndividualTimeslotInfoR7;

	typedef struct tSccpchChannelisationCodeList
	{
		uint32 n;
		uint32 elem[16];
	} sSccpchChannelisationCodeList;

	typedef struct tSecondaryCcpchInfoHcrVhcrR7ModeSpecificInfoTDD384
	{
		sIndividualTimeslotInfoR7 individualTimeslotInfo;
		sSccpchChannelisationCodeList channelisationCode;
	} sSecondaryCcpchInfoHcrVhcrR7ModeSpecificInfoTDD384;

	typedef struct tSccpchChannelisationCodeListVHCR
	{
		uint32 n;
		uint32 elem[32];
	} sSccpchChannelisationCodeListVHCR;

	typedef struct tSecondaryCcpchInfoHcrVhcrR7ModeSpecificInfoTDD768
	{
		sIndividualTimeslotInfoVHCR individualTimeslotInfo;
		sSccpchChannelisationCodeListVHCR channelisationCode;
	} sSecondaryCcpchInfoHcrVhcrR7ModeSpecificInfoTDD768;

	typedef struct tSecondaryCcpchInfoHcrVHCRr7modeSpecificInfo
	{
		eSecondaryCcpchInfoHcrVHCRr7modeSpecificInfo type;
		union
		{
			sSecondaryCcpchInfoHcrVhcrR7ModeSpecificInfoTDD384 *tdd384;	/* type = 1 */
			sSecondaryCcpchInfoHcrVhcrR7ModeSpecificInfoTDD768 *tdd768;	/* tupe = 2 */
		} mode;
	} sSecondaryCcpchInfoHcrVHCRr7modeSpecificInfo;

	enum ePichInfoHcrVhcrR7ChannelisationCode
	{
		ePichInfoHcrVhcrR7ChannelisationCodeTDD384 = 1,
		ePichInfoHcrVhcrR7ChannelisationCodeTDD768 = 2
	};

	typedef struct tPichInfoHcrVhcrR7ChannelisationCode
	{
		ePichInfoHcrVhcrR7ChannelisationCode type;
		union
		{
			uint32 tdd384;	/* type = 1 */
			uint32 tdd768;	/* type = 2 */
		} code;
	} sPichInfoHcrVhcrR7ChannelisationCode;

	typedef struct tPichInfoHcrVhcrR7
	{
		sPichInfoHcrVhcrR7ChannelisationCode*  pChannelisationCode;	// Optional
		uint8* pTimeslot;		// Optional
		sMidambleShiftAndBurstType midambleShiftAndBurstType;
		sRepPerLengthOffsetPich* pRepetitionPeriodLengthOffset;		// Optional
		uint32 pagingIndicatorLength;
		uint32 nGAP;
		uint8 nPCH;
	} sPichInfoHcrVhcrR7;

	typedef struct tSccpchSystemInformationHcrVHCRr7
	{
		sSecondaryCcpchInfoHcrVHCRr7modeSpecificInfo secondaryCcpchInfo_modeSpecificInfo;
		sTfcs* pTfcs;										// Optional
		sFachPchInformationList* pFachPchInformationList;	// Optional
		sPichInfoHcrVhcrR7* pPichInfo;						// Optional
	} sSccpchSystemInformationHcrVHCRr7;

	typedef struct tSccpchSystemInformationHcrVHCRr7List
	{
		uint32 numElem;
		sSccpchSystemInformationHcrVHCRr7* pList;
	} sSccpchSystemInformationHcrVHCRr7List;

	enum eSysInfoType5v770extIEsSccpchSystemInformationMBMS
	{
		eSysInfoType5v770extIEsSccpchSystemInformationMBMSmcchOnSCCPCHusedOnlyForMBMS = 1
	};

	enum eSecondaryCcpchInfoMBMSr7ModeSpecificInfo
	{
		eSecondaryCcpchInfoMBMSr7ModeSpecificInfoFDD = 1,
		eSecondaryCcpchInfoMBMSr7ModeSpecificInfoTDD384 = 2,
		eSecondaryCcpchInfoMBMSr7ModeSpecificInfoTDD768 = 3,
		eSecondaryCcpchInfoMBMSr7ModeSpecificInfoTDD128 = 4
	};

	enum eSecondaryCcpchInfoMBMSr7ModeSpecificInfoFDDmodulation
	{
		eSecondaryCcpchInfoMBMSr7ModeSpecificInfoFDDmodulationModQPS = 1,	// not used
		eSecondaryCcpchInfoMBMSr7ModeSpecificInfoFDDmodulationMod16QAM = 2
	};

   typedef struct tSecondaryCcpchInfoMBMSr7ModeSpecificInfoFDDmodulation
   {
      eSecondaryCcpchInfoMBMSr7ModeSpecificInfoFDDmodulation type;
      union
	  {
         uint8 mod16QAM;	/* type = 2 */
      } mod;
   } sSecondaryCcpchInfoMBMSr7ModeSpecificInfoFDDmodulation;

	typedef struct tSecondaryCCPCHInfoMBMSr7ModeSpecificInfoFDD
	{
		uint8* pSecondaryScramblingCode;	// Optional
		bool sttdIndicator;
		sSF256AndCodeNumber sfAndCodeNumber;
		uint8 timingOffset;
		sSecondaryCcpchInfoMBMSr7ModeSpecificInfoFDDmodulation* pModulation;	// Optional
	} sSecondaryCCPCHInfoMBMSr7ModeSpecificInfoFDD;

	enum eDownlinkTimeslotsCodesR7MoreTimeslots
	{
		eDownlinkTimeslotsCodesR7MoreTimeslotsNoMore = 1,	// not used
		eDownlinkTimeslotsCodesR7MoreTimeslotsAdditionalTimeslots = 2,
	};

	enum eDownlinkTimeslotsCodesr7MoreTimeslotsAdditionalTimeslots
	{
		eDownlinkTimeslotsCodesr7MoreTimeslotsAdditionalTimeslotsConsecutive = 1,
		eDownlinkTimeslotsCodesr7MoreTimeslotsAdditionalTimeslotsTimeslotList = 2
	};

	enum eDownlinkAdditionalTimeslotsR7Parameters
	{
		eDownlinkAdditionalTimeslotsR7ParametersSameAsLast = 1,
		eDownlinkAdditionalTimeslotsR7ParametersNewParameters = 2
	};

	typedef struct tDownlinkAdditionalTimeslotsR7ParametersNewParameters
	{
		sIndividualTimeslotInfoR7 individualTimeslotInfo;
		sDlTsChannelisationCodesShortCodesRepresentation dlTsChannelisationCodesShort;
	} sDownlinkAdditionalTimeslotsR7ParametersNewParameters;

	typedef struct tDownlinkAdditionalTimeslotsR7Parameters
	{
		eDownlinkAdditionalTimeslotsR7Parameters type;
		union
		{
			uint8 sameAsLast_timeslotNumber;										/* type = 1 */
			sDownlinkAdditionalTimeslotsR7ParametersNewParameters* pNewParameters;	/* type = 2 */
		} params;
	} sDownlinkAdditionalTimeslotsR7Parameters;

	typedef struct tDownlinkAdditionalTimeslotsR7ParametersList
	{
		uint32 numElem;
		sDownlinkAdditionalTimeslotsR7Parameters* pList; 
	} sDownlinkAdditionalTimeslotsR7ParametersList;

	typedef struct tDownlinkTimeslotsCodesr7MoreTimeslotsAdditionalTimeslots
	{
		eDownlinkTimeslotsCodesr7MoreTimeslotsAdditionalTimeslots type;
		union
		{
			uint8 consecutive;											/* type = 1 */
			sDownlinkAdditionalTimeslotsR7ParametersList *timeslotList;	/* type = 2 */
		} additionalSlots;
	} sDownlinkTimeslotsCodesr7MoreTimeslotsAdditionalTimeslots;

	typedef struct tDownlinkTimeslotsCodesR7MoreTimeslots
	{
		eDownlinkTimeslotsCodesR7MoreTimeslots type;
		union
		{
			sDownlinkTimeslotsCodesr7MoreTimeslotsAdditionalTimeslots* pAdditionalTimeslots;	/* type = 2 */
		} tslots;
	} sDownlinkTimeslotsCodesR7MoreTimeslots;

	typedef struct tDownlinkTimeslotsCodesR7
	{
		sIndividualTimeslotInfoR7 firstIndividualTimeslotInfo;
		sDlTsChannelisationCodesShortCodesRepresentation dlTsChannelisationCodesShort;
		sDownlinkTimeslotsCodesR7MoreTimeslots moreTimeslots;
	} sDownlinkTimeslotsCodesR7;

	typedef struct tSecondaryCcpchInfoMBMSr7ModeSpecificInfoTDD384
	{
		sCommonTimeslotInfoMBMS commonTimeslotInfoMBMS;
		sDownlinkTimeslotsCodesR7 downlinkTimeslotsCodes;
		uint32 modulation;
	} sSecondaryCcpchInfoMBMSr7ModeSpecificInfoTDD384;

	typedef struct tSecondaryCcpchInfoMBMSr7ModeSpecificInfoTDD768
	{
		sCommonTimeslotInfoMBMS commonTimeslotInfoMBMS;
		sDownlinkTimeslotsCodesVHCR downlinkTimeslotsCodes;
		uint32 modulation;
	} sSecondaryCcpchInfoMBMSr7ModeSpecificInfoTDD768;

	typedef struct tSecondaryCcpchInfoMBMSr7ModeSpecificInfoTDD128
	{
		sCommonTimeslotInfoMBMS commonTimeslotInfoMBMS;
		sDownlinkTimeslotsCodesLCRr4 downlinkTimeslotsCodes;
		uint32* pMbsfnSpecialTimeSlot;		// Optional
		uint32 modulation;
	} sSecondaryCcpchInfoMBMSr7ModeSpecificInfoTDD128;

	typedef struct tSecondaryCcpchInfoMBMSr7ModeSpecificInfo
	{
		eSecondaryCcpchInfoMBMSr7ModeSpecificInfo type;
		union
		{
			sSecondaryCCPCHInfoMBMSr7ModeSpecificInfoFDD* pFfdd;		/* type = 1 */
			sSecondaryCcpchInfoMBMSr7ModeSpecificInfoTDD384* pTdd384;	/* type = 2 */
			sSecondaryCcpchInfoMBMSr7ModeSpecificInfoTDD768* pTdd768;	/* type = 3 */
			sSecondaryCcpchInfoMBMSr7ModeSpecificInfoTDD128* pTdd128;	/* type = 4 */
		} mode;
	} sSecondaryCcpchInfoMBMSr7ModeSpecificInfo;

	typedef struct tSccpchSystemInformationMBMSr7FachCarryingMCCH
	{
		sTransportFormatSet mcchTransportFormatSet;
		sMbmsMcchConfigurationInfoR6 mcchConfigurationInfo;
	} sSccpchSystemInformationMBMSr7FachCarryingMCCH;

	typedef struct sSccpchSystemInformationMBMSr7
	{
		sSecondaryCcpchInfoMBMSr7ModeSpecificInfo secondaryCcpchInfoMBMS;
		sTfcs transportFormatCombinationSet;
		sSccpchSystemInformationMBMSr7FachCarryingMCCH fachCarryingMCCH;
		sTransportFormatSetList* pFachCarryingMtchList;				// Optional
		sTransportFormatSet* pFachCarryingMSCHTransportFormatSet;	// Optional
	} sSccpchSystemInformationMBMSr7;

	typedef struct tSysInfoType5v770extIEsSccpchSystemInformationMBMS
	{
		eSysInfoType5v770extIEsSccpchSystemInformationMBMS type;
		union
		{
			sSccpchSystemInformationMBMSr7* pMcchOnSCCPCHusedOnlyForMBMS; /* type = 1 */
		} info;
	} sSysInfoType5v770extIEsSccpchSystemInformationMBMS;

	typedef struct tTDmbsFnTSlotInfo
	{
		uint8 timeSlotNumber;
		uint8 cellParametersID;
	} sTDmbsFnTSlotInfo;

	typedef struct tTDmbsFnTSlotInfoList
	{
		uint32 numElem;
		sTDmbsFnTSlotInfo* pList;
	} sTDmbsFnTSlotInfoList;

	typedef struct tSysInfoType5v770extIEs
	{
		sSysInfoType5v770extIEsModeSpecificInfo* pModeSpecificInfo;							// Optional
		sSccpchSystemInformationHcrVHCRr7List* pSccpchSystemInformationList;				// Optional
		sSysInfoType5v770extIEsSccpchSystemInformationMBMS* pSccpchSystemInformationMBMS;	// Optional
		sTDmbsFnTSlotInfoList* pTDDmbsFnInformation;										// Optional
	} sSysInfoType5v770extIEs;

	typedef struct tCommonEdchMACdFlow
	{
		uint8 macDflowIdentity;
		uint8 macDflowPowerOffset;
		uint8 macDflowMaxRetrans;
		sBitString32* pMacDflowMultiplexingList;	// Optional
		uint32* pEdchMacDflowRetransmissionTimer;	// Optional
	} sCommonEdchMACdFlow;

	typedef struct tCommonEdchMACdFlowList
	{
		uint32 numElem;
		sCommonEdchMACdFlow* pList;
	} sCommonEdchMACdFlowList;

	enum eCommonEdchSystemInfoModeSpecificInfo
	{
		eCommonEdchSystemInfoModeSpecificInfoDummy = 1,
		eCommonEdchSystemInfoModeSpecificInfoTDD = 2
	};

	enum eCommonEdchSystemInfoModeSpecificInfoTdd
	{
		eCommonEdchSystemInfoModeSpecificInfoTdd768 = 1,	// not used
		eCommonEdchSystemInfoModeSpecificInfoTdd384 = 2,	// not used
		eCommonEdchSystemInfoModeSpecificInfoTdd123 = 3
	};

	typedef struct tSyncUlInfoForErucch
	{
		uint8* pPrxUpPCHdes;				// Optional
		uint8* pPowerRampStep;				// Optional
		uint32* pMaxSyncUlTransmissions;	// Optional
		sSyncUlCodesBitmap eRucchSyncUlCodesBitmap;
		uint8 mmax;
	} sSyncUlInfoForErucch;

	typedef struct tPrachChanCodesListLCR
	{
		uint32 n;
		uint32 elem[2];
	} sPrachChanCodesListLCR;

	typedef struct tPrachInformationLcr
	{
		uint8 timeslot;
		sPrachChanCodesListLCR prachChanCodesListLCR;
		sMidambleShiftAndBurstTypeLCRr4 midambleShiftAndBurstType;
		sFpachInfoR4* pFpachInfo;		// Optional
	} sPrachInformationLcr;

	typedef struct tPrachInformationLcrList
	{
		uint32 numElem;
		sPrachInformationLcr *pList;
	} sPrachInformationLcrList;

	typedef struct tErucchInfoTDD128
	{
		uint32* pTrucch;												// Optional
		uint8* pNrucch;													// Optional
		uint32* pTWAIT;													// Optional
		uint32* pTSI;													// Optional
		uint8* pExtendedEstimationWindow;								// Optional
		sAscSettingTDDlcrR4List* pErucchAccessServiceClass;				// Optional
		sPersistenceScalingFactorList* pErucchPersistenceScalingFactor;	// Optional
		sSyncUlInfoForErucch* pSyncUlInfoForErucch;						// Optional
		sPrachInformationLcrList* pPrachInformation;					// Optional
	} sErucchInfoTDD128;

	typedef struct tUlSynchronisationParametersR4
	{
		uint8 stepSize;
		uint8 frequency;
	} sUlSynchronisationParametersR4;

	enum eEpuchTsSlotsLcrMidambleAllocationMode
	{
		eEpuchTsSlotsLcrMidambleAllocationModeDefault = 1,	// not used
		eEpuchTsSlotsLcrMidambleAllocationModeUeSpecific = 2
	};

	typedef struct tEpuchTsSlotsLcrMidambleAllocationMode
	{
		eEpuchTsSlotsLcrMidambleAllocationMode type;
		union
		{
			uint8 ueSpecificMidamble;	/* type = 2 */
		} mode;
	} sEpuchTsSlotsLcrMidambleAllocationMode;

	typedef struct tEpuchTsSlotsLcr
	{
		uint8 timeslotNumber;
		sEpuchTsSlotsLcrMidambleAllocationMode midambleAllocationMode;
		uint8 midambleConfiguration;
	} sEpuchTsSlotsLcr;

	typedef struct tEpuchTsSlotsLcrList
	{
		uint32 numElem;
		sEpuchTsSlotsLcr* pList;
	} sEpuchTsSlotsLcrList;

	typedef struct tReferenceBetaQpsk
	{
		uint8 referenceCodeRate;
		int8 referenceBeta;
	} sReferenceBetaQpsk;

	typedef struct tReferenceBetaQpskList
	{
		uint32 numElem;
		sReferenceBetaQpsk* pList;
	} sReferenceBetaQpskList;

	typedef struct tEtfcsInfo
	{
		sReferenceBetaQpskList referenceBetaQpskList;
		sReferenceBetaQpskList referenceBeta16QamList;
	} sEtfcsInfo;

	typedef struct tEpuchInfoTDD128
	{
		sEtfcsInfo eTfcsInfo;
		uint32* pSnplReportType;										// Optional
		int8 prxBASEdes;
		bool* pBeaconPlEst;												// Optional
		uint8 tpcStepSize;
		uint8* pPebasePowerControlGAP;									// Optional
		sUlSynchronisationParametersR4* pUlSynchronisationParameters;	// Optional
		sEpuchTsSlotsLcrList ePuchTsConfigurationList;
		uint8 minimum_AllowedCodeRate;
		uint8 maximum_AllowedCodeRate;
		uint8 maximumNumOfRetransSchedInfo;
		uint32 retransTimerForSchedInfo;
		uint8* pDummy;													// Optional
	} sEpuchInfoTDD128;

	enum eEhichInformationLcrMidambleAllocationMode
	{
		eEhichInformationLcrMidambleAllocationModeDefault = 1,	// not used 
		eEhichInformationLcrMidambleAllocationModeUeSpecfic = 2
	};

	typedef struct tEhichInformationLcrMidambleAllocationMode
	{
		eEhichInformationLcrMidambleAllocationMode type;
		union
		{
			uint8 ueSpecificMidamble;	/* type = 2 */
		} mode;
	} sEhichInformationLcrMidambleAllocationMode;

	typedef struct tEhichInformationLcr 
	{
		uint8 ei;
		uint8 timeslotNumber;
		uint32 channelisationCode;
		sEhichInformationLcrMidambleAllocationMode midambleAllocationMode;
		uint8 midambleConfiguration;
	} sEhichInformationLcr;


	typedef struct tEhichInformationLcrList
	{
		uint32 numElem;
		sEhichInformationLcr* pList;
	} sEhichInformationLcrList;

	typedef struct tEhichInformationTDD128
	{
		uint8 nEhich;
		sEhichInformationLcrList eHichInfoList;
	} sEhichInformationTDD128;

	enum eEagchIndividualLcrMidambleAllocationMode
	{
		eEagchIndividualLcrMidambleAllocationModeDefault = 1,	// not used
		eEagchIndividualLcrMidambleAllocationModeCommon = 2,	// not used	
		eEagchIndividualLcrMidambleAllocationModeUeSpecific = 3
	};

	typedef struct tEagchIndividualLcrMidambleAllocationMode
	{
		eEagchIndividualLcrMidambleAllocationMode type;
		union
		{
			uint8 ueSpecificMidamble;	/* type = 3 */
		} mode;
	} sEagchIndividualLcrMidambleAllocationMode;

	typedef struct tEagchIndividualLcr
	{
		uint8 timeslotNumber;
		uint32 firstChannelisationCode;
		uint32 secondChannelisationCode;
		sEagchIndividualLcrMidambleAllocationMode midambleAllocationMode;
		uint8 midambleConfiguration;
	} sEagchIndividualLcr;

	typedef struct tEagchIndividualLcrList
	{
		uint32 numElem;
		sEagchIndividualLcr* pList;
	} sEagchIndividualLcrList;

	typedef struct tEagchInformationTDD128
	{
		bool rdiIndicator;
		uint8 tpcStepSize;
		sEagchIndividualLcrList eAgchSetConfig;
		int8 eAgchBlerTarget;
	} sEagchInformationTDD128;

	typedef struct tCommonErntiInfo
	{
		sBitString32 startingErnti;
		uint8 numberOfGroup;
		uint8 numberOfErntiPerGroup;
	} sCommonErntiInfo;

	typedef struct yCommonErntiInfoList
	{
		uint32 numElem;
		sCommonErntiInfo* pList;
	} sCommonErntiInfoList;

	typedef struct tCommonEdchSystemInfoModeSpecificInfoTDD128ccchTransmissionInfo
	{
		sCommonErntiInfoList commonErntiInfo;
		uint8 harqMaximumNumberOfRetransmissions;
		uint32 harqRetransmissionTimer;
		uint8 harqPowerOffset;
	} sCommonEdchSystemInfoModeSpecificInfoTDD128ccchTransmissionInfo;

	typedef struct tCommonEdchSystemInfoModeSpecificInfoTDD128 
	{
		sErucchInfoTDD128 eRucchInfo;
		sEpuchInfoTDD128 ePuchInfo;
		sEhichInformationTDD128 eHichInformation;
		sEagchInformationTDD128 eAgchInformation;
		uint32 harqInfo;
		sCommonEdchSystemInfoModeSpecificInfoTDD128ccchTransmissionInfo ccchTransmissionInfo;
	} sCommonEdchSystemInfoModeSpecificInfoTDD128;

	typedef struct tCommonEdchSystemInfoModeSpecificInfoTDD
	{
		eCommonEdchSystemInfoModeSpecificInfoTdd type;
		union
		{
			sCommonEdchSystemInfoModeSpecificInfoTDD128 *tdd128;	/* type = 3 */
		} info;
	} sCommonEdchSystemInfoModeSpecificInfoTDD;

	typedef struct tCommonEdchSystemInfoModeSpecificInfo
	{
		eCommonEdchSystemInfoModeSpecificInfo type;
		union
		{
			uint8 dummy;									/* type = 1 */
			sCommonEdchSystemInfoModeSpecificInfoTDD* pTdd;	/* type = 2 */
		} info;
	} sCommonEdchSystemInfoModeSpecificInfo;

	typedef struct tCommonEDCHSystemInfo
	{
		int8* pUlInterferenceForCommonEDCH;		// Optional
		sCommonEdchMACdFlowList commonEdchMACdFlowList;
		sCommonEdchSystemInfoModeSpecificInfo modeSpecificInfo;
	} sCommonEDCHSystemInfo;

	typedef struct tSysInfoType5v890extIEs
	{
		uint16* pSecondFrequencyInfoUarfcnNt;			// Optional
		sCommonEDCHSystemInfo* pCommonEDCHSystemInfo;	// Optional
	} sSysInfoType5v890extIEs;

	typedef struct tSysInfoType5v8b0extIEs
	{
		uint32* pTresetUsageIndicator;	// Optional
		uint8* pUpPCHpositionInfo;		// Optional
	} sSysInfoType5v8b0extIEs;

	enum ePrachPartitioningR7
	{
		tPrachPartitioningR7FDD = 1,
		tPrachPartitioningR7RDD = 2
	};

	typedef struct tAccessServiceClassTDDr7ChannelisationCodeIndices
	{
		uint32 numbits;
		uint8 data[2];
	} sAccessServiceClassTDDr7ChannelisationCodeIndices;

	enum eAccessServiceClassTDDr7SubchannelSize
	{
		eAccessServiceClassTDDr7SubchannelSize1  = 1,	// not used
		eAccessServiceClassTDDr7SubchannelSize2  = 2, 
		eAccessServiceClassTDDr7SubchannelSize4  = 3, 
		eAccessServiceClassTDDr7SubchannelSize8  = 4, 
		eAccessServiceClassTDDr7SubchannelSize16 = 5
	};

	typedef struct tAccessServiceClassTDDr7SubchannelSize2
	{
		uint32* pSubchannels;	// Optional
	} sAccessServiceClassTDDr7SubchannelSize2;

	typedef struct tAccessServiceClassTDDr7SubchannelSize4and8Subchannels
	{
		uint32 numbits;
		uint8 data[1];
	} sAccessServiceClassTDDr7SubchannelSize4and8Subchannels;

	typedef struct tAccessServiceClassTDDr7SubchannelSize4and8
	{
		sAccessServiceClassTDDr7SubchannelSize4and8Subchannels* pSubchannels;	// Optional
	} sAccessServiceClassTDDr7SubchannelSize4and8;

	typedef struct tAccessServiceClassTDDr7SubchannelSize16Subchannels
	{
		uint32 numbits;
		uint8 data[2];
	} sAccessServiceClassTDDr7SubchannelSize16Subchannels;

	typedef struct tAccessServiceClassTDDr7SubchannelSize16
	{
		sAccessServiceClassTDDr7SubchannelSize16Subchannels* pSubchannels;	// Optional
	} sAccessServiceClassTDDr7SubchannelSize16;

	typedef struct tAccessServiceClassTDDr7SubchannelSize
	{
		eAccessServiceClassTDDr7SubchannelSize type;
		union
		{
			sAccessServiceClassTDDr7SubchannelSize2* pSize2;		/* type = 2 */
			sAccessServiceClassTDDr7SubchannelSize4and8* pSize4;	/* type = 3 */
			sAccessServiceClassTDDr7SubchannelSize4and8* pSize8;	/* type = 4 */
			sAccessServiceClassTDDr7SubchannelSize16* pSize16;		/* type = 5 */
		} subChSize;
	} sAccessServiceClassTDDr7SubchannelSize;

	typedef struct tAccessServiceClassTDDr7
	{
		sAccessServiceClassTDDr7ChannelisationCodeIndices* pChannelisationCodeIndices;	// Optional
		sAccessServiceClassTDDr7SubchannelSize subchannelSize;
	} sAccessServiceClassTDDr7;

	typedef struct tASCSettingTDDr7
	{
		sAccessServiceClassTDDr7* pAccessServiceClassTDD;	// Optional
	} sASCSettingTDDr7;

   typedef struct tASCSettingTDDr7List
   {
	   uint32 numElem;
	   sASCSettingTDDr7* pList;
   } sASCSettingTDDr7List;

	typedef struct tPrachPartitioningR7
	{
		ePrachPartitioningR7 type;
		union
		{
			sASCSettingFDDList* pFdd;	/* type = 1 */
			sASCSettingTDDr7List* pTdd;	/* type = 2 */
		} mode;
	} sPrachPartitioningR7;

	typedef struct tAcToAscMappingTable
	{
		uint32 n;
		uint8 elem[7];
	} sAcToAscMappingTable;

	typedef struct tPrachPreambleForEnhancedUplink
	{
		sAvailableSignatures* pAvailableSignatures;						// Optional
		bool eAiIndication;
		uint8* pPreambleScramblingCodeWordNumber;						// Optional
		sAvailableSubChannelNumbers* pAvailableSubChannelNumbers;		// Optional
		sPrachPartitioningR7* pPrachPartitioning;						// Optional
		sPersistenceScalingFactorList* pPersistenceScalingFactorList;	// Optional
		sAcToAscMappingTable* pAcToAscMappingTable;						// Optional
		int8* primaryCpichTxPower;										// Optional
		int8* pConstantValue;											// Optional
		sFullPrachPowerOffset* pPrachPowerOffset;						// Optional
		sFullRachTransmissionParameters* pRachTransmissionParameters;	// Optional
		sFullAichInfo* pAichInfo;										// Optional
		int8 powerOffsetPpE;
	} sPrachPreambleForEnhancedUplink;

	enum ePowerControlAlgorithm
	{
		ePowerControlAlgorithm1 = 1, 
		ePowerControlAlgorithm2 = 2		// not used
	};

	typedef struct tPowerControlAlgorithm
	{
		ePowerControlAlgorithm type;
		union
		{
			uint8 algorithm1;	/* type = 1 */
		} powerControl;
	} sPowerControlAlgorithm;

	typedef struct tUlDpchPowerControlInfoForCommonEDCH
	{
		sPowerControlAlgorithm powerControlAlgorithm;
		uint8* pDeltaACK;					// Optional
		uint8* deltaNACK;					// Optional
		uint8* pAckNackRepetitionFactor;	// Optional
	} sUlDpchPowerControlInfoForCommonEDCH;

	typedef struct tEtfcBoostInfoR7
	{
		uint8 eTfciBoost;
		uint8* pDeltaT2TP;	// Optional
	} sEtfcBoostInfoR7;

	typedef struct tEdpcchInfoR7
	{
		uint8 eDpcchPowerOffset;
		uint32 happyBitDelayCondition;
		sEtfcBoostInfoR7* pEtfcBoostInfo;	// Optional
		bool* pEdpdchPowerInterpolation;	// Optional
	} sEdpcchInfoR7;

	typedef struct tEdpdchReferenceEtfciR7
	{
		uint8 referenceEtfci;
		uint8 referenceEtfciPoR7;
	} sEdpdchReferenceEtfciR7;

	typedef struct tEdpdchReferenceEtfciR7List
	{
		uint32 numElem;
		sEdpdchReferenceEtfciR7* pList;
	} sEdpdchReferenceEtfciR7List;

	typedef struct tEdpdchSchedulingInfoConfiguration
	{
		uint32* pPeriodicityOfSchedInfoNoGrant;	// Optional
		uint32* pPeriodicityOfSchedInfoGrant;	// Optional
		uint8 powerOffsetForSchedInfo;
	} sEdpdchSchedulingInfoConfiguration;

	typedef struct tEdpdchInfoR8
	{
		uint8 eTfciTableIndex;
		uint8* pEdchMinimumSetEtfci;			// Optional
		sEdpdchReferenceEtfciR7List referenceEtfcis;
		uint32* pMinReducedEdpdchGainFactor;	// Optional
		uint32 maxChannelisationCodes;
		uint8 plNonMax;
		sEdpdchSchedulingInfoConfiguration schedulingInfoConfiguration;
		uint8* pThreeIndexStepThreshold;		// Optional
		uint8* pTwoIndexStepThreshold;			// Optional
	} sEdpdchInfoR8;

	enum eMeasurementFeedbackInfoR7ModeSpecificInfo
	{
		eMeasurementFeedbackInfoR7ModeSpecificInfoFDD = 1,
		eMeasurementFeedbackInfoR7ModeSpecificInfoTDD = 2	// not used
	};

	typedef struct tMeasurementFeedbackInfoR7ModeSpecificInfoFDD
	{
		int8 measurementPowerOffset;
		uint32 feedbackCycle;
		uint8 cqiRepetitionFactor;
		uint8 deltaCQI;
	} sMeasurementFeedbackInfoR7ModeSpecificInfoFDD;

	typedef struct tMeasurementFeedbackInfoR7ModeSpecificInfo
	{
		eMeasurementFeedbackInfoR7ModeSpecificInfo type;
		union
		{
			sMeasurementFeedbackInfoR7ModeSpecificInfoFDD* pFdd;	/* type = 1 */
		} mode;
	} sMeasurementFeedbackInfoR7ModeSpecificInfo;

	typedef struct tErgchInformationCommonEdch
	{
		uint8* pSignatureSequence;	// Optional
	} sErgchInformationCommonEdch;

	typedef struct tEhichInformationCommonEdch
	{
		uint8* pChannelisationCode;	// Optional
		uint8* pSignatureSequence;	// Optional
	} sEhichInformationCommonEdch;

	typedef struct tUlDpchCodeInfoForCommonEDCH
	{
		uint32 ulDpcchScramblingCodeType;
		uint32* pUlDpcchScramblingCode;	// Optional
	} sUlDpchCodeInfoForCommonEDCH;

	typedef struct tCommonEdchResourceInfo
	{
		uint8* pSoffset;								// Optional
		uint8* pFdpchChannelisationCodeNumber;			// Optional
		sErgchInformationCommonEdch* pErgchInformation;	// Optional
		sEhichInformationCommonEdch eHichInfo;
		sUlDpchCodeInfoForCommonEDCH ulDpchCodeInfoForCommonEDCH;
	} sCommonEdchResourceInfo;

	typedef struct tCommonEdchResourceInfoList
	{
	} sCommonEdchResourceInfoList;

	typedef struct tCommonEdchSystemInfoFDD
	{
		int8* pUlInterferenceForCommonEDCH;													// Optional
		sCommonEdchMACdFlowList commonEdchMACdFlowList;
		sPrachPreambleForEnhancedUplink prachPreambleForEnhancedUplink;
		uint8 initialServingGrantValue;
		uint32 eDchTTI;
		uint8 eAgchInformation_eAgchChannelisationCode;
		uint32 harqInfo;
		sUlDpchPowerControlInfoForCommonEDCH ulDPCHpowerControlInfoForCommonEDCH;
		sEdpcchInfoR7 eDpcchInfo;
		sEdpdchInfoR8 eDpdchInfo;
		uint8 dlFdpchTpcCommandErrorRate;
		uint8 additionalEdchTransmitBackoff;
		uint32 maxCcchResourceAllocation;
		uint8 maxPeriodForCollisionResolution;
		uint32 eDchTransmitContinuationOffset;
		bool ackNackSupportOnHsDpcch;
		sMeasurementFeedbackInfoR7ModeSpecificInfo* pMeasurementFeedbackInfo_modeSpecificInfo;	// Optional
		sCommonEdchResourceInfoList commonEdchResourceInfoList;
	} sCommonEdchSystemInfoFDD;

	typedef struct tSysInfoType5v8d0extIEs 
	{
		sCommonEdchSystemInfoFDD* pCommonEDCHSystemInfoFDD;	// Optional
	} sSysInfoType5v8d0extIEs;

	typedef struct tV8d0NonCriticalExtensions
	{
		sSysInfoType5v8d0extIEs sysInfoType5v8d0ext;
		uint8* pNonCriticalExtensions_dummy; // Optional
	} sV8d0NonCriticalExtensions;

   typedef struct tV8b0NonCriticalExtensions
   {
      sSysInfoType5v8b0extIEs sysInfoType5v8b0ext;
      sV8d0NonCriticalExtensions* pV8d0NonCriticalExtensions;	// Optional
   } sV8b0NonCriticalExtensions;

	typedef struct tV890NonCriticalExtensions
	{
		sSysInfoType5v890extIEs sysInfoType5v890ext;
		sV8b0NonCriticalExtensions* pV8b0NonCriticalExtensions; // Optional
	} sV890NonCriticalExtensions;

	enum eSysInfoType5v860extIEsModeSpecificInfo
	{
		eSysInfoType5v860extIEsModeSpecificInfoFDD = 1,
		eSysInfoType5v860extIEsModeSpecificInfoTDD128 = 2
	};

	typedef struct tHsDschDrxCellfachInfo
	{
		uint32 t321;
		uint32 hsDschDrxCycleFach;
		uint32 hsDschDrxBurstFach;
		bool drxInterruptionHsDsch;
	} sHsDschDrxCellfachInfo;

	typedef struct tSysInfoType5v860extIEsModeSpecificInfoFdd
	{
		sHsDschDrxCellfachInfo* pHsDschDrxCellfachInfo;	// Optional
	} sSysInfoType5v860extIEsModeSpecificInfoFdd;

	enum eHsScchTDD128r6MidambleAllocationMode
	{
		eHsScchTDD128r6MidambleAllocationModeDefault = 1,	// not used
		eHsScchTDD128r6MidambleAllocationModeCommon = 2,	// not used
		eHsScchTDD128r6MidambleAllocationModeUeSpecfic = 3
	};

	typedef struct tHsScchTDD128r6MidambleAllocationMode
	{
		eHsScchTDD128r6MidambleAllocationMode type;
		union
		{
			uint8 ueSpecificMidamble;	/* type = 3 */
		} mode;
	} sHsScchTDD128r6MidambleAllocationMode;

	enum eHsSichConfigurationTDD128r6MidambleAllocationMode
	{
		eHsSichConfigurationTDD128r6MidambleAllocationModeDefault = 1,	//not used
		eHsSichConfigurationTDD128r6MidambleAllocationModeUeSpecifig = 2
	};

	typedef struct tHsSichConfigurationTDD128r6MidambleAllocationMode
	{
		eHsSichConfigurationTDD128r6MidambleAllocationMode type;
		union
		{
			uint8 ueSpecificMidamble_midambleShift;	/* type = 2 */
		} mode;
	} sHsSichConfigurationTDD128r6MidambleAllocationMode;

	typedef struct tHsSichConfigurationTDD128r6
	{
		uint8 timeslotNumber;
		uint32 channelisationCode;
		sHsSichConfigurationTDD128r6MidambleAllocationMode midambleAllocationMode;
		uint8 midambleConfiguration;
	} sHsSichConfigurationTDD128r6;

	typedef struct tHsScchTDD128r6
	{
		uint8 timeslotNumber;
		uint32 firstChannelisationCode;
		uint32 secondChannelisationCode;
		sHsScchTDD128r6MidambleAllocationMode midambleAllocationMode;
		uint8 midambleConfiguration;
		sHsSichConfigurationTDD128r6 hSsichConfiguration;
	} sHsScchTDD128r6;

	typedef struct tHsScchTDD128r6List
	{
		uint32 numElem;
		sHsScchTDD128r6* pList;
	} sHsScchTDD128r6List;

	typedef struct tHsScchSystemInfoTDD128 
	{
		sHsScchTDD128r6List hs_SCCH_SetConfiguration;
		uint8 powerLevelHSSICH;
		uint8 nackAckPowerOffset;
		uint32 tpcStepSize;
		uint8 blerTarget;
		uint8* pPpowerControlGap;			// Optional
		bool* pPathlossCompensationSwitch;	// Optional
	} sHsScchSystemInfoTDD128;

	enum eHPdschMidambleConfigurationTDD128MidambleAllocationMode
	{
		eHPdschMidambleConfigurationTDD128MidambleAllocationModeDefault = 1,	// not used
		eHPdschMidambleConfigurationTDD128MidambleAllocationModeCommon = 2,		// not used
		eHPdschMidambleConfigurationTDD128MidambleAllocationModeUeSpecific = 3
	};

	typedef struct tHPdschMidambleConfigurationTDD128MidambleAllocationMode
	{
		eHPdschMidambleConfigurationTDD128MidambleAllocationMode type;
		union
		{
			uint8 ueSpecificMidamble;	/* type = 3 */
		} mode;
	} sHPdschMidambleConfigurationTDD128MidambleAllocationMode;

	typedef struct tHsPdschMidambleConfigurationTDD128
	{
		sHPdschMidambleConfigurationTDD128MidambleAllocationMode midambleAllocationMode;
		uint8 midambleConfiguration;
	} sHsPdschMidambleConfigurationTDD128;

	typedef struct tHsDschCommonSystemInformationTDD128CommonHrntiInformation
	{
		uint32 n;
		sBitString32 elem[4];
	} sHsDschCommonSystemInformationTDD128CommonHrntiInformation;

	typedef struct tHsDschCommonSystemInformationTDD128
	{
		sCommonRBMappingInfo ccchMappingInfo;
		sCommonRBMappingInfo* pSrb1MappingInfo;	// Optional
		sCommonMACehsReorderingQueueList commonMACehsReorderingQueueList;
		sHsScchSystemInfoTDD128 hsScchSystemInfoTDD128;
		sHarqInfo harqSystemInfo;
		sHsPdschMidambleConfigurationTDD128 hSpdschMidambleConfiguration;
		sHsDschCommonSystemInformationTDD128CommonHrntiInformation commonHrntiInformation;
		sBitString32 bcchSpecificHrnti;
	} sHsDschCommonSystemInformationTDD128;

	enum ePichForHsDpaSupportedPagingTDD128
	{
		ePichForHsDpaSupportedPagingTDD128Implicit = 1,
		ePichForHsDpaSupportedPagingTDD128Explicit = 2
	};

	typedef struct tPpciForHsDpaSupportedPagingTDD128Implicit
	{
		uint8* pOccurrenceSequenceNumberOfPICH;	// Optional
	} sPpciForHsDpaSupportedPagingTDD128Implicit;

	typedef struct tPichForHsDpaSupportedPagingTDD128
	{
		ePichForHsDpaSupportedPagingTDD128 type;
		union
		{
			sPpciForHsDpaSupportedPagingTDD128Implicit* pImplicit;	/* type = 1 */
			sPichInfoLCRr4* pExplicit;								/* type = 2 */
		} paging;
	} sPichForHsDpaSupportedPagingTDD128;

	typedef struct tPichForHsDpaSupportedPagingTDD128List
	{
		uint32 numElem;
		sPichForHsDpaSupportedPagingTDD128* pList;
	} sPichForHsDpaSupportedPagingTDD128List;

	typedef struct tCodeResourceInformationTDD128
	{
		uint32 startCode;
		uint32 stopCode;
	} sCodeResourceInformationTDD128;

	typedef struct tPcchInformationListPagingAssociatedHspDschInfo
	{
		uint8 hSpdschMidambleConfiguration;
		sBitString32 timeslotResourceRelatedInfo;
		sCodeResourceInformationTDD128 codeResourceInformation;
	} sPcchInformationListPagingAssociatedHspDschInfo;

	typedef struct tPcchInformationListPagingAssociatedHspDschInfoList
	{
		uint32 numElem;
		sPcchInformationListPagingAssociatedHspDschInfo* pList;
	} sPcchInformationListPagingAssociatedHspDschInfoList;

	typedef struct tPcchInformationListTransportBlockSizeList
	{
		uint32 n;
		uint8 elem[2];
	} sPcchInformationListTransportBlockSizeList;

	typedef struct tPcchInformationList
	{
		sPcchInformationListPagingAssociatedHspDschInfoList pagingAssociatedHspdschInfo;
		uint8 pagingSubChannelSize;
		sPcchInformationListTransportBlockSizeList transportBlockSizeList;
	} sPcchInformationList;

	typedef struct tHsDschPagingSystemInformationTDD128
	{
		sPichForHsDpaSupportedPagingTDD128List pichForHsdschList;
		uint8 dtchDcchReceptionWindowSize;
		sPcchInformationList* pPcchInformationList;	// Optional
	} sHsDschPagingSystemInformationTDD128;

	typedef struct tSysInfoType5v860extIEsModeSpecificInfoTDD128HsDschCommonSysInfo
	{
		sHsDschCommonSystemInformationTDD128 hsDschCommonSystemInformation;
		sHsDschPagingSystemInformationTDD128* pHsDschPagingSystemInformation;	// Optional
	} sSysInfoType5v860extIEsModeSpecificInfoTDD128HsDschCommonSysInfo;

	typedef struct tHsDschDrxCellFachInfoTDD128
	{
		uint32 t321;
		uint32 hSdschDrxCycleFach;
		uint32 hSdschDrxBurstFach;
	} sHsDschDrxCellFachInfoTDD128;

	typedef struct tSysInfoType5v860extIEsModeSpecificInfoTDD128
	{
		sSysInfoType5v860extIEsModeSpecificInfoTDD128HsDschCommonSysInfo*  pHsDschCommonSysInfo;// Optional
		sHsDschDrxCellFachInfoTDD128* pHhsDschDrxCellfachInfo;									// Optional
	} sSysInfoType5v860extIEsModeSpecificInfoTDD128;

	typedef struct tSysInfoType5v860extIEsModeSpecificInfo
	{
		eSysInfoType5v860extIEsModeSpecificInfo type;
		union
		{
			sSysInfoType5v860extIEsModeSpecificInfoFdd* pFfdd;		/* type = 1 */
			sSysInfoType5v860extIEsModeSpecificInfoTDD128* pTdd128;	/* type = 2 */
		} info;
	} sSysInfoType5v860extIEsModeSpecificInfo;

	typedef struct tSysInfoType5v860extIEs
	{
		uint8* pDummy;	// Optional
		sSysInfoType5v860extIEsModeSpecificInfo modeSpecificInfo;
	} sSysInfoType5v860extIEs;

	typedef struct tV860NonCriticalExtensions
	{
		sSysInfoType5v860extIEs sysInfoType5v860ext;
		sV890NonCriticalExtensions* pV890NonCriticalExtensions; // Optional
	} sV860NonCriticalExtensions;

	typedef struct tV770NonCriticalExtensions
	{
		sSysInfoType5v770extIEs sysInfoType5v770ext;
		sV860NonCriticalExtensions* pV860NonCriticalExtensions;	// Optional
	} sV770NonCriticalExtensions;

	typedef struct tV690NonCriticalExtensions
	{
		sSysInfoType5v690extIEs sysInfoType5v690ext;
		sV770NonCriticalExtensions* pV770NonCriticalExtensions;	// Optional
	} sV690NonCriticalExtensions;

	typedef struct tV680NonCriticalExtensions
	{
		sSysInfoType5v680extIEs* pSysInfoType5v680ext;	// Optional
		sV690NonCriticalExtensions* pV690NonCriticalExtensions; // Optional
	} sV680NonCriticalExtensions;

	typedef struct tV650NonCriticalExtensions
	{
		uint32* pSysInfoType5v650ext_frequencyBandIndicator2;	// Optional
		sV680NonCriticalExtensions* pV680NonCriticalExtensions; // Optional
	} sV650NonCriticalExtensions;

	typedef struct tV590NonCriticalExtensions
	{
		sSysInfoType5v590extIEs* pSysInfoType5v590ext;			// Optional
		sV650NonCriticalExtensions*  pV650NonCriticalExtensions;// Optional
	} sV590NonCriticalExtensions;

	typedef struct tSysInfoType5v4b0NonCriticalExtensions 
	{
		sSysInfoType5v4b0extIEs* pSysInfoType5v4b0ext;			// Optional
		sV590NonCriticalExtensions* pV590NonCriticalExtensions;	// Optional
	} sSysInfoType5v4b0NonCriticalExtensions;

	typedef struct tPrachSystemInformationList
	{
		uint32 numElem;
		sPrachSystemInformation* pList;
	} sPrachSystemInformationList;

	typedef struct tSysInfoType5
	{
		bool sib6indicator;
		int8 pichPowerOffset;
		sSysInfoType5ModeSpecificInfo modeSpecificInfo;
		sPrimaryCcpchInfo* pPrimaryCcpchInfo;								// Optional
		sPrachSystemInformationList prachSystemInformationList;
		sSccpchSystemInformationList sCcpchSystemInformationList;
		sCbsDrxLevel1Information* pCbsDRXLevel1Information;					// Optional
		sSysInfoType5v4b0NonCriticalExtensions* pV4b0NonCriticalExtensions;	// Optional
	} sSysInfoType5;

	////////////////////////////
	// Full SIB5bis Structures:
	////////////////////////////
	typedef sSysInfoType5 sSysInfoType5bis;

#ifdef __cplusplus
} // extern "C" {
#endif

#pragma pack(pop)

#endif // __BCH_L3_SIB5_TYPES_H__B28E4520_5F3B_4ADD_8709_BFEC52E7F166__
