//
// Additional GSM Layer 3 structures not already defined in SeeGull.h
//

#ifndef GSM_L3_EXTENTIONS_12A4C984_CCE0_49f9_80CB_1CDD05F6EBDE_H
#define GSM_L3_EXTENTIONS_12A4C984_CCE0_49f9_80CB_1CDD05F6EBDE_H

#include "SgApiCommon.h"

//======================================================
// Structures for GSM Si2Quater Message Rest Octets
//======================================================

// GPRSReportPrioDescrStruct
typedef struct tagGPRSReportPrioDescrStruct 
{
   uint8 numbits;
   uint8 data[16];
} sGPRSReportPrioDescrStruct;

// CCNSupportDescrStruct
typedef struct tagCCNSupportDescrStruct 
{
   uint8 numbits;
   uint8 data[16];
} sCCNSupportDescrStruct;

// OffsetAndThreshold 
typedef struct tagOffsetAndThreshold
{
   uint8 offset;
   uint8 threshold;
} sOffsetAndThreshold; 

// MeasParamDescrStruct 
typedef struct tagMeasParamDescrStruct
{
	BOOL reportType;
	uint8 servingBandReporting;
} sMeasParamDescrStruct;

// RTD6Struct
typedef struct tagRTD6Struct
{
   uint32 n;
   uint8* pElem;
} sRTD6Struct;

// SeqOfRTD6Struct
typedef struct tagSeqOfRTD6Struct
{
   uint32 n;
   sRTD6Struct* pElem;
} sSeqOfRTD6Struct;

// GPRSRealTimeDiffDescrStructRtd6 
typedef struct tagGPRSRealTimeDiffDescrStructRtd6
{
   uint8* pBaIndexStartRTD; // Optional
   sRTD6Struct rtd;
   sSeqOfRTD6Struct extRtd;
} sGPRSRealTimeDiffDescrStructRtd6;

// RTD12Struct
typedef struct tagRTD12Struct
{
   uint32 n;
   uint16* pElem;
} sRTD12Struct;

// SeqOfRTD12Struct
typedef struct tagSeqOfRTD12Struct
{
   uint32 n;
   sRTD12Struct* pElem;
} sSeqOfRTD12Struct;

// GPRSRealTimeDiffDescrStructRtd12
typedef struct tagGPRSRealTimeDiffDescrStructRtd12
{
   uint8* pBaIndexStartRTD; // Optional
   sRTD12Struct rtd;
   sSeqOfRTD12Struct extRtd;
} sGPRSRealTimeDiffDescrStructRtd12;

// GPRSRealTimeDiffDescrStruct
typedef struct tagGPRSRealTimeDiffDescrStruct 
{
	sGPRSRealTimeDiffDescrStructRtd6 rtd6;
	sGPRSRealTimeDiffDescrStructRtd12 rtd12;
} sGPRSRealTimeDiffDescrStruct;

// RemainingBSICElem
typedef struct tagRemainingBSICElem
{
	BOOL frequencyScrolling;
	uint8 bsic;
} sRemainingBSICElem;

// RemainingBSIC
typedef struct tagRemainingBSIC 
{
	uint32 n;
	sRemainingBSICElem* pElem;
} sRemainingBSIC;

// GPRSBSICDescrStruct
typedef struct tagGPRSBSICDescrStruct
{
	uint8* pBaIndexStartBSIC; // Optional
	uint8 bsic;
	sRemainingBSIC remainingBSIC;
} sGPRSBSICDescrStruct;

// GPRSMeasParamsDescrStruct
typedef struct tagGPRSMeasParamsDescrStruct
{
   BOOL reportType;
   BOOL reportingRate;
   BOOL invalidBSICReporting;
   uint8* pMultiBandReporting;           // Optional
   uint8* pServingBandReporting;         // Optional
   uint8 scaleOrd;
   sOffsetAndThreshold* pX900Reporting;  // Optional
   sOffsetAndThreshold* pX1800Reporting; // Optional 
   sOffsetAndThreshold* pX400Reporting;  // Optional
   sOffsetAndThreshold* pX1900Reporting; // Optional
   sOffsetAndThreshold* pX850Reporting;  // Optional 
} sGPRSMeasParamsDescrStruct;

// NCMeasParamsStructNc
typedef struct tagNCMeasParamsStructNc
{
   uint8 nonDRXPeriod;
   uint8 reportingPeriodI;
   uint8 reportingPeriodT;
} sNCMeasParamsStructNc;

// NCMeasParamsStruct
typedef struct tagNCMeasParamsStruct
{
   uint8 networkControlOrder;
   sNCMeasParamsStructNc nc;
} sNCMeasParamsStruct;

// SIQ2Extension
typedef struct tagSIQ2Extension
{
   sCCNSupportDescrStruct* pCcnSupportDescr; // Optional
} sSIQ2Extension;

// FddCell
typedef struct tagFddCell
{
	uint16 scramblingCode;
	BOOL diversity;
} sFddCell;

// UtranFddNeighbourCellsStruct
typedef struct tagUtranFddNeighbourCellsStruct
{
	BOOL zeroBit;
	uint16 fddARFCN;
	BOOL fddIndic0;
	struct  
	{
		uint8 n;
		sFddCell* pElem;
	} fddCellInfo;
} sUtranFddNeighbourCellsStruct;

// RepUtranFddNeighbourCellsStruct
typedef struct tagRepUtranFddNeighbourCellsStruct 
{
	uint32 n;
	sUtranFddNeighbourCellsStruct* pElem;
} sRepUtranFddNeighbourCellsStruct;

// UtranFddDescrStruct
typedef struct tagUtranFddDescrStruct 
{
	uint8* pBandwidthFdd; // Optional
	sRepUtranFddNeighbourCellsStruct cells;
} sUtranFddDescrStruct;

// TddCell
typedef struct tagTddCell
{
	uint8 cellParameter;
	BOOL syncCaseTSTD;
	BOOL diversity;
} sTddCell;

// UtranTddNeighbourCellsStruct
typedef struct tagUtranTddNeighbourCellsStruct 
{
	BOOL zeroBit;
	uint16 tddARFCN;
	BOOL tddIndic0;
	struct  
	{
		uint8 n;
		sTddCell* pElem;
	} tddCellInfo;
} sUtranTddNeighbourCellsStruct;

// RepUtranTddNeighbourCellsStruct
typedef struct tagRepUtranTddNeighbourCellsStruct 
{
	uint32 n;
	sUtranTddNeighbourCellsStruct* pElem;
} sRepUtranTddNeighbourCellsStruct;

// UtranTddDescrStruct
typedef struct tagUtranTddDescrStruct 
{
	uint8* pBandwidthTdd; // Optional
	sRepUtranTddNeighbourCellsStruct cells;
} sUtranTddDescrStruct;

// X3GNeighbourCellDescrStruct
typedef struct tagX3GNeighbourCellDescrStruct 
{
	uint8* pIndexStart3G;				  // Optional
	uint8* pAbsIndexStartEmr;			  // Optional
	sUtranFddDescrStruct* pUtranFddDescr; // Optional
	sUtranTddDescrStruct* pUtranTddDescr; // Optional
} sX3GNeighbourCellDescrStruct;

// X3GMeasParamsDescrStructFddInfo
typedef struct tagX3GMeasParamsDescrStructFddInfo
{
   uint8 fddQoffset;
   BOOL fddRepQuant;
   uint8 fddMultiRatReporting;
   uint8 fddQmin;
} sX3GMeasParamsDescrStructFddInfo;

// X3GMeasParamsDescrStructTddInfo
typedef struct tagX3GMeasParamsDescrStructTddInfo
{
   uint8 tddQoffset;
   uint8 tddMultiRatReporting;
} sX3GMeasParamsDescrStructTddInfo;

// X3GMeasParamsDescrStruct
typedef struct tagX3GMeasParamsDescrStruct
{
   uint8 qSearchI;
   BOOL qSearchCInitial;
   sX3GMeasParamsDescrStructFddInfo* pFddInfo; // Optional
   sX3GMeasParamsDescrStructTddInfo* pTddInfo; // Optional
} sX3GMeasParamsDescrStruct;

// GPRS3GMeasParamsDescrStructFdd
typedef struct tagGPRS3GMeasParamsDescrStructFdd
{
   BOOL repQuant;
   uint8 multiratReporting;
} sGPRS3GMeasParamsDescrStructFdd;

// GPRS3GMeasParamsDescrStruct
typedef struct tagGPRS3GMeasParamsDescrStruct
{
   uint8 qSearchP;
   BOOL oneBit;
   sGPRS3GMeasParamsDescrStructFdd* pFdd; // Optional
   sOffsetAndThreshold* pFddReporting;    // Optional
   uint8* pTddMultiratReporting;          // Optional 
   sOffsetAndThreshold* pTddReporting;    // Optional
} sGPRS3GMeasParamsDescrStruct;

// X3GAddnMeasParamDescrStruct
typedef struct tagX3GAddnMeasParamDescrStruct
{
   uint8 fddQminOffset;
   uint8 fddRSCPmin;
} sX3GAddnMeasParamDescrStruct;

// X3GAddnMeasParamDescrStruct2
typedef struct tagX3GAddnMeasParamDescrStruct2
{
   uint8* pFddReportingThreshold2; // Optional
} sX3GAddnMeasParamDescrStruct2;

// ServCellPrioParamsDescrStruct
typedef struct tagServCellPrioParamsDescrStruct 
{
	uint8 geranPriority;
	uint8 threshPrioritySearch;
	uint8 threshGsmLow;
	uint8 hPrio;
	uint8 tReselection;
} sServCellPrioParamsDescrStruct;

// X3GPrioParamsDescrStructUtranDefault
typedef struct tagX3GPrioParamsDescrStructUtranDefault
{
	uint8 defaultUtranPriority;
	uint8 defaultThreshUtran;
	uint8 defaultUtranQrxLevMin;
} sX3GPrioParamsDescrStructUtranDefault;

// SeqOfUtranFreqIndex
typedef struct tagSeqOfUtranFreqIndex
{
	uint32 n;
	uint8* pElem;
} sSeqOfUtranFreqIndex;

// RepUtranPrioParamsStruct
typedef struct tagRepUtranPrioParamsStruct
{
	sSeqOfUtranFreqIndex utranFreqIndex;
	BOOL eol;
	uint8* pUtranPriority;	// Optional
	uint8 threshUtranHigh;
	uint8* pThreshUtranLow;	// Optional
	uint8* pUtranQrxLevMin;	// Optional
} sRepUtranPrioParamsStruct;

// SeqOfRepUtranPrioParams
typedef struct tagSeqOfRepUtranPrioParams
{
	uint32 n;
	sRepUtranPrioParamsStruct* pElem;
} sSeqOfRepUtranPrioParams;

// X3GPrioParamsDescrStruct
typedef struct tagX3GPrioParamsDescrStruct 
{
	BOOL utranStart;
	BOOL utranStop;
	sX3GPrioParamsDescrStructUtranDefault* pUtranDefault; // Optional
	sSeqOfRepUtranPrioParams repUtranPrioParams;
} sX3GPrioParamsDescrStruct;

// EUtran3BitThresholdAndOffset
typedef struct tagEUtran3BitThresholdAndOffset 
{
	uint8 threshold;
	uint8* pThreshold2; // Optional
	uint8* pOffset;		// Optional
} sEUtran3BitThresholdAndOffset;

// EUtran3BitReportInfo
typedef struct tagEUtran3BitReportInfo
{
   sEUtran3BitThresholdAndOffset* pFdd;	// Optional
   sEUtran3BitThresholdAndOffset* pTdd;	// Optional
} sEUtran3BitReportInfo;

// EUtran6BitThresholdAndOffset
typedef struct tagEUtran6BitThresholdAndOffset
{
	uint8 threshold;
	uint8* pThreshold2; // Optional
	uint8* pOffset;		// Optional
} sEUtran6BitThresholdAndOffset;

// EUtran6BitReportInfo
typedef struct tagEUtran6BitReportInfo
{
	sEUtran6BitThresholdAndOffset* pFdd; // Optional
	sEUtran6BitThresholdAndOffset* pTdd; // Optional
} sEUtran6BitReportInfo;

// EUtranMeasParamsDescrStructReport
typedef struct tagEUtranMeasParamsDescrStructReport
{
   int32 t;
   union 
   {
      /* t = 1 */
      sEUtran3BitReportInfo* pThreshold;
      /* t = 2 */
      sEUtran6BitReportInfo* pMeasurement;
   } u;
} sEUtranMeasParamsDescrStructReport;

// Ts44018IesEUtranMeasParamsDescrStruct
typedef struct tagTs44018IesEUtranMeasParamsDescrStruct
{
   uint8 qSearchCEUtranInitial;
   BOOL eUtranRepQuant;
   uint8 eUtranMultiratReporting;
   sEUtranMeasParamsDescrStructReport report;
   BOOL reportingGranularity;
} sTs44018IesEUtranMeasParamsDescrStruct;

// GPRSEUtranThresholdAndOffset
typedef struct tagGPRSEUtranThresholdAndOffset
{
   uint8 threshold;
   uint8* pThreshold2; // Optional
   uint8* pOffset;	   // Optional
} sGPRSEUtranThresholdAndOffset;

// GPRSEUtranMeasParamsDescrStruct
typedef struct tagGPRSEUtranMeasParamsDescrStruct
{
   uint8 qSearchPEUtran;
   BOOL eUtranRepQuant;
   uint8 eUtranMultiratReporting;
   sGPRSEUtranThresholdAndOffset* pFddReporting; // Optional
   sGPRSEUtranThresholdAndOffset* pTddReporting; // Optional
} sGPRSEUtranMeasParamsDescrStruct;

// EarFcnAndMeasBw
typedef struct tagEarFcnAndMeasBw
{
   uint16 earFcn;
   uint8* pMeasBandwidth; // Optional
} sEarFcnAndMeasBw;

// SeqOfEarFcnAndMeasBw
typedef struct tagSeqOfEarFcnAndMeasBw
{
   uint32 n;
   sEarFcnAndMeasBw* pElem;
} sSeqOfEarFcnAndMeasBw;

// RepEUtranNeighbourCellsStruct
typedef struct tagRepEUtranNeighbourCellsStruct
{
   sSeqOfEarFcnAndMeasBw repData;
   uint8* pEUtranPriority;  // Optional
   uint8 threshEUtranHigh;
   uint8* pThreshEUtranLow; // Optional
   uint8 eUtranQrxLevMin;
} sRepEUtranNeighbourCellsStruct;

// RepEUtranNeighbourCells
typedef struct tagRepEUtranNeighbourCells
{
   uint32 n;
   sRepEUtranNeighbourCellsStruct* pElem;
} sRepEUtranNeighbourCells;

// Rep9BitStruct
typedef struct tagRep9BitStruct
{
   uint32 n;
   uint16* pElem;
} sRep9BitStruct;

// ASN1DynBitStr
typedef struct tagASN1DynBitStr
{ 
   uint32 numbits;
   uint8* pData;
} sASN1DynBitStr;

// PatternElement
typedef struct tagPatternElement
{
   uint8 length;
   sASN1DynBitStr bitStr;
   BOOL sense;
} sPatternElement;

// Pattern
typedef struct tagPattern
{
   uint32 n;
   sPatternElement* pElem;
} sPattern;

// PcidGroupIE
typedef struct tagPcidGroupIE
{
   sRep9BitStruct pcid;
   uint8* pPcidBitmapGroup; // Optional
   sPattern pcidPattern;
} sPcidGroupIE;

// RepEUtranFreqIndex
typedef struct tagRepEUtranFreqIndex
{
   uint32 n;
   uint8* pElem;
} sRepEUtranFreqIndex;

// RepEUtranNotAllowedCellsStruct
typedef struct tagRepEUtranNotAllowedCellsStruct
{
   sPcidGroupIE notAllowedCalls;
   sRepEUtranFreqIndex eUtranFreqIndex;
} sRepEUtranNotAllowedCellsStruct;

// RepEUtranNotAllowedCells
typedef struct tagRepEUtranNotAllowedCells
{
   uint32 n;
   sRepEUtranNotAllowedCellsStruct* pElem;
} sRepEUtranNotAllowedCells;

// SeqOfPcidGroupIE
typedef struct tagSeqOfPcidGroupIE
{
   uint32 n;
   sPcidGroupIE* pElem;
} sSeqOfPcidGroupIE;

// RepEUtranPcidToTaMappingStruct
typedef struct tagRepEUtranPcidToTaMappingStruct
{
   sSeqOfPcidGroupIE pcidToTaMapping;
   sRepEUtranFreqIndex eUtranFreqIndex;
} sRepEUtranPcidToTaMappingStruct;

// RepEUtranPcidToTaMapping
typedef struct tagRepEUtranPcidToTaMapping
{
   uint32 n;
   sRepEUtranPcidToTaMappingStruct* pElem;
} sRepEUtranPcidToTaMapping;

// EUtranParamsDescrStruct
typedef struct tagEUtranParamsDescrStruct
{
	BOOL eUtranCcnActive;
	BOOL eUtranStart;
	BOOL eUtranStop;
	sTs44018IesEUtranMeasParamsDescrStruct* pEUtranMeasParamsDescr; // Optional
	sGPRSEUtranMeasParamsDescrStruct* pGprsEUtranMeasParamsDescr;	// Optional
	sRepEUtranNeighbourCells repEUtranNeighbourCells;
	sRepEUtranNotAllowedCells repEUtranNotAllowedCells;
	sRepEUtranPcidToTaMapping repEUtranPcidToTaMapping;
} sEUtranParamsDescrStruct;

// PrioAndEUtranParamsDescrStruct
typedef struct tagPrioAndEUtranParamsDescrStruct
{
	sServCellPrioParamsDescrStruct* pServCellPrioParamsDescr; // Optional
	sX3GPrioParamsDescrStruct* pX3GPrioParamsDescr;			  // Optional
	sEUtranParamsDescrStruct* pEUtranParamsDescr;			  // Optional
} sPrioAndEUtranParamsDescrStruct;

// PSCGroupIE
typedef struct tagPSCGroupIE
{
   sRep9BitStruct psc;
   sPattern pscPattern;
} sPSCGroupIE;

// CsgPscSplitElement
typedef struct tagCsgPscSplitElement
{
   sPSCGroupIE ie;
   sRepEUtranFreqIndex freqIndex;
} sCsgPscSplitElement;

// CsgPscSplit
typedef struct tagCsgPscSplit
{
   uint32 n;
   sCsgPscSplitElement* pElem;
} sCsgPscSplit;

// CsgDedicatedFrequenciesElement
typedef struct tagCsgDedicatedFrequenciesElement
{
   int32 t;
   union {
      /* t = 1 */
      uint16 fdd;
      /* t = 2 */
      uint16 tdd;
   } u;
} sCsgDedicatedFrequenciesElement;

// CsgDedicatedFrequencies
typedef struct tagCsgDedicatedFrequencies
{
   uint32 n;
   sCsgDedicatedFrequenciesElement* pElem;
} sCsgDedicatedFrequencies;

// X3GCsgDescrStruct
typedef struct tagX3GCsgDescrStruct
{
   sCsgPscSplit csgPscSplit;
   sCsgDedicatedFrequencies csgDedFreqs;
} sX3GCsgDescrStruct;

// EUtranCsgDescrStructElement
typedef struct tagEUtranCsgDescrStructElement
{
   sPcidGroupIE csgPciSplit;
   sRepEUtranFreqIndex freqIndex;
} sEUtranCsgDescrStructElement;

// EUtranCsgDescrStruct
typedef struct tagEUtranCsgDescrStruct
{
   uint32 n;
   sEUtranCsgDescrStructElement* pElem;
} sEUtranCsgDescrStruct;

// RepEUtranEnhancedCellReselectParamsStructReselectAlt2
typedef struct tagRepEUtranEnhancedCellReselectParamsStructReselectAlt2
{
   uint8 threshEUtranHighQ;
   uint8* pThreshEUtranLowQ; // Optional
   uint8* pEUtranQQualMin;   // Optional
   uint8* pEUtranRspMin;     // Optional 
} sRepEUtranEnhancedCellReselectParamsStructReselectAlt2;

// RepEUtranEnhancedCellReselectParamsStructReselect
typedef struct tagRepEUtranEnhancedCellReselectParamsStructReselect
{
   int32 t;
   union {
      /* t = 1 */
      uint8 eUtranQMin;
      /* t = 2 */
      sRepEUtranEnhancedCellReselectParamsStructReselectAlt2 alt2;
   } u;
} sRepEUtranEnhancedCellReselectParamsStructReselect;

// RepEUtranEnhancedCellReselectParamsStruct
typedef struct tagRepEUtranEnhancedCellReselectParamsStruct
{
   sRepEUtranFreqIndex eUtranFreqIndex;
   sRepEUtranEnhancedCellReselectParamsStructReselect reselect;
} sRepEUtranEnhancedCellReselectParamsStruct;

// EnhancedCellReselectParamsIE
typedef struct tagEnhancedCellReselectParamsIE
{
   uint32 n;
   sRepEUtranEnhancedCellReselectParamsStruct* pElem;
} sEnhancedCellReselectParamsIE;

// CsgCellsReportDescrStructFddReporting
typedef struct tagCsgCellsReportDescrStructFddReporting
{
   uint8 threshold;
   uint8 threshold2;
} sCsgCellsReportDescrStructFddReporting;

// CsgCellsReportDescrStruct
typedef struct tagCsgCellsReportDescrStruct
{
   sCsgCellsReportDescrStructFddReporting* pFddReporting; // Optional
   uint8 tddReportingThreshold;
} sCsgCellsReportDescrStruct;

// SI2QuaterRestOctets
typedef struct tagSI2QuaterRestOctets
{
	BOOL baInd;
	BOOL x3GBaInd;
	BOOL mpChangeMark;
	uint8 si2QuaterIndex;
	uint8 si2QuaterCount;
	sMeasParamDescrStruct* pMeasParamDescr;					         // Optional
	sGPRSRealTimeDiffDescrStruct* pGprsRealTimeDiffDescr;	         // Optional
	sGPRSBSICDescrStruct* pGprsBsicDescr;					         // Optional
	sGPRSReportPrioDescrStruct* pGprsReportPrioDescr;		         // Optional
	sGPRSMeasParamsDescrStruct* pGprsMeasParamsDescr;		         // Optional
	sNCMeasParamsStruct* pNcMeasParams;						         // Optional
	sSIQ2Extension* pExtension;								         // Optional
	sX3GNeighbourCellDescrStruct* pX3GNeighbourCellDescr;	         // Optional
	sX3GMeasParamsDescrStruct* pX3GMeasParamsDescr;			         // Optional
	sGPRS3GMeasParamsDescrStruct* pGprs3GMeasParamsDescr;	         // Optional
	uint32 nullLH;
	sX3GAddnMeasParamDescrStruct* pX3GAddnMeasParamsDescr;	         // Optional
	sX3GAddnMeasParamDescrStruct2* pX3GAddnMeasParamsDescr2;	     // Optional
	uint32 nullLHrel6;
	BOOL x3GCCNActive;
	uint32 nullLHrel7;
	sOffsetAndThreshold* pX700Reporting;						     // Optional
	sOffsetAndThreshold* pX810Reporting;						     // Optional
	uint32 nullLHrel8;
	sPrioAndEUtranParamsDescrStruct* pPrioAndEUtranParamsDescr;      // Optional
	sX3GCsgDescrStruct* pX3GCsgDescr;						         // Optional
	sEUtranCsgDescrStruct* pEUtranCsgDescr;				             // Optional
	uint32 nullLHrel9;
	sEnhancedCellReselectParamsIE* pEnhancedCellReselectParamsDescr; // Optional
	sCsgCellsReportDescrStruct* pCsgCellsReportDescr;				 // Optional
} sSI2QuaterRestOctets;

// RepEUtranMeasCtrlParamsStruct
typedef struct tagRepEUtranMeasCtrlParamsStruct
{
   sRepEUtranFreqIndex eUtranFreqIndex;
   BOOL measControlEUtran;
} sRepEUtranMeasCtrlParamsStruct;

// RepEUtranMeasCtrlParams
typedef struct tagRepEUtranMeasCtrlParams
{
   uint32 n;
   sRepEUtranMeasCtrlParamsStruct* pElem;
} sRepEUtranMeasCtrlParams;

#endif // GSM_L3_EXTENTIONS_12A4C984_CCE0_49f9_80CB_1CDD05F6EBDE_H
