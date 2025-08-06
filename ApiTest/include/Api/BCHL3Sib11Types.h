#ifndef __BCH_L3_SIB11_TYPES_H__2DD009D1_7B50_40E8_B82C_5F9456092214__
#define __BCH_L3_SIB11_TYPES_H__2DD009D1_7B50_40E8_B82C_5F9456092214__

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
	// Full SIB11 Structures:
	////////////////////////////

	typedef struct tFachMeasurementOccasionInfoInterRATMeasInd
	{
		uint32 n;
		uint32 elem[15];
	} sFachMeasurementOccasionInfoInterRATMeasInd;

	typedef struct tFachMeasurementOccasionInfo
	{
		uint8* pFachMeasOccasionCoeff;									// Optional
		bool interFreqFddMeasInd;
		bool interFreqTddMeasInd;
		sFachMeasurementOccasionInfoInterRATMeasInd* pInterRATMeasInd;	// Optional
	} sFachMeasurementOccasionInfo;

	enum eMeasurementControlSysInfoUseOfHcs
	{
		eMeasurementControlSysInfoUseOfHcsNotUsed = 1, 
		eMeasurementControlSysInfoUseOfHcsUsed = 2
	};

	enum eMeasurementControlSysInfoUseOfHcsNotUsedCellSelectQualityMeasure
	{
		eMeasurementControlSysInfoUseOfHcsNotUsedCellSelectQualityMeasureCpichRscp = 1,
		eMeasurementControlSysInfoUseOfHcsNotUsedCellSelectQualityMeasureCpichEcN0 = 2
	};

	enum eRemovedIntraFreqCellList
	{
		eRemovedIntraFreqCellListRemoveAllIntraFreqCells  = 1,	// not used
		eRemovedIntraFreqCellListRemoveSomeIntraFreqCells = 2,
		eRemovedIntraFreqCellListRemoveNoIntraFreqCells = 3		// not used
	};

	typedef struct tRemovedIntraFreqCellListRemoveSomeIntraFreqCells
	{
		uint32 n;
		uint8 elem[32];
	} sRemovedIntraFreqCellListRemoveSomeIntraFreqCells;

	typedef struct tFullRemovedIntraFreqCellList
	{
		eRemovedIntraFreqCellList type;
		union
		{
			sRemovedIntraFreqCellListRemoveSomeIntraFreqCells* pRemoveSomeIntraFreqCells;	/* type = 2 */
		} rem;
	} sFullRemovedIntraFreqCellList;

	enum eReferenceTimeDifferenceToCell
	{
		eReferenceTimeDifferenceToCellAccuracy40 = 1,
		eReferenceTimeDifferenceToCellAccuracy256  = 2,
		eReferenceTimeDifferenceToCellAccuracy2560 = 3
	};

	typedef struct tReferenceTimeDifferenceToCell
	{
		eReferenceTimeDifferenceToCell type;
		union
		{
			uint16 accuracy40;	/* type = 1 */
			uint8 accuracy256;	/* type = 2 */
			uint8 accuracy2560;	/* type = 3 */
		} acc;
	} sReferenceTimeDifferenceToCell;

	enum eCellInfoSiRscpModeSpecificInfo
	{
		eCellInfoSiRscpModeSpecificInfoFDD = 1,
		eCellInfoSiRscpModeSpecificInfoTDD = 2
	};

	typedef struct tCellInfoSiRscpModeSpecificInfoFDD
	{
		uint16* pPrimaryCpichInfo_primaryScramblingCode;// Optional
		int8* pPrimaryCpichTxPower;						// Optional
		bool readSfnIndicator;
		bool txDiversityIndicator;
	} sCellInfoSiRscpModeSpecificInfoFDD;

	typedef struct tTimeslotInfo
	{
		uint8 timeslotNumber;
		uint32 burstType;
	} sTimeslotInfo;

	typedef struct tTimeslotInfoList
	{
		uint32 numElem;
		sTimeslotInfo* pList;
	} sTimeslotInfoList;

	typedef struct tCellInfoSIRscpModeSpecificInfoTDD
	{
		sPrimaryCcpchInfo primaryCcpchInfo;	
		uint8* pPrimaryCcpchTxPower;			// Optional
		sTimeslotInfoList* pTimeslotInfoList;	// Optional
		bool readSfnIndicator;
	} sCellInfoSiRscpModeSpecificInfoTDD;

	typedef struct tCellInfoSiRscpModeSpecificInfo
	{
		eCellInfoSiRscpModeSpecificInfo type;
		union
		{
			sCellInfoSiRscpModeSpecificInfoFDD* pFdd;	/* type = 1 */
			sCellInfoSiRscpModeSpecificInfoTDD* pTdd;	/* type = 2 */
		} mode;
	} sCellInfoSiRscpModeSpecificInfo;

	enum eCellSelectReselectInfoSIB11_12ModeSpecificInfo
	{
		eCellSelectReselectInfoSIB11_12ModeSpecificInfoFDD = 1,
		eCellSelectReselectInfoSIB11_12ModeSpecificInfoTDD = 2,
		eCellSelectReselectInfoSIB11_12ModeSpecificInfoGSM = 3
	};

	typedef struct tCellSelectReselectInfoSIB11_12ModeSpecificInfoFDD
	{
		int8* pQqualMin;	// Optional
		int8* pQrxLevMin;	// Optional
	} sCellSelectReselectInfoSIB11_12ModeSpecificInfoFDD;

	typedef struct tCellSelectReselectInfoSIB11_12ModeSpecificInfoTDD_GSM
	{
		int8* pQrxLevMin;	// Optional
	} sCellSelectReselectInfoSIB11_12ModeSpecificInfoTDD_GSM;

	typedef struct tCellSelectReselectInfoSIB11_12RscpModeSpecificInfo
	{
		eCellSelectReselectInfoSIB11_12ModeSpecificInfo type;
		union
		{
			sCellSelectReselectInfoSIB11_12ModeSpecificInfoFDD* pFdd;		/* type = 1 */
			sCellSelectReselectInfoSIB11_12ModeSpecificInfoTDD_GSM* pTdd;	/* type = 2 */
			sCellSelectReselectInfoSIB11_12ModeSpecificInfoTDD_GSM* pGsm;	/* type = 3 */
		} mode;
	} sCellSelectReselectInfoSIB11_12ModeSpecificInfo;

	typedef struct tCellSelectReselectInfoSIB11_12Rscp
	{
		int8 qOffsetSN;
		int8* pMaxAllowedUlTxPower;	// Optional
		sCellSelectReselectInfoSIB11_12ModeSpecificInfo modeSpecificInfo;
	} sCellSelectReselectInfoSIB11_12Rscp;

	typedef struct tCellInfoSiRscp
	{
		int8 cellIndividualOffset;
		sReferenceTimeDifferenceToCell* pReferenceTimeDifferenceToCell;		// Optional
		sCellInfoSiRscpModeSpecificInfo modeSpecificInfo;
		sCellSelectReselectInfoSIB11_12Rscp* pCellSelectionReselectionInfo;	//Optional
	} sCellInfoSiRscp;

	typedef struct tNewIntraFreqCellSiRscp
	{
		uint8* pIntraFreqCellID;	// Optional
		sCellInfoSiRscp cellInfo;
	} sNewIntraFreqCellSiRscp;

	typedef struct tNewIntraFreqCellSiRscpList
	{
		uint32 numElem;
		sNewIntraFreqCellSiRscp* pList;
	} sNewIntraFreqCellSiRscpList;

	typedef struct tIntraFreqCellInfoSiListRscp
	{
		sFullRemovedIntraFreqCellList* pRemovedIntraFreqCellList;	// Optional
		sNewIntraFreqCellSiRscpList newIntraFreqCellList;
	} sIntraFreqCellInfoSiListRscp;

	enum eIntraFreqMeasQuantityModeSpecificInfo
	{
		eIntraFreqMeasQuantityModeSpecificInfoFDD = 1, 
		eIntraFreqMeasQuantityModeSpecificInfoTDD = 2
	};

	typedef struct tIntraFreqMeasQuantityTddList
	{
		uint32 n;
		uint32 elem[4];
	} sIntraFreqMeasQuantityTddList;

	typedef struct tIntraFreqMeasQuantityModeSpecificInfo
	{
		eIntraFreqMeasQuantityModeSpecificInfo type;
		union
		{
			uint32 intraFreqMeasQuantityFdd;		/* type = 1 */
			sIntraFreqMeasQuantityTddList* pTdd;	/* type = 2 */
		} mode;
	} sIntraFreqMeasQuantityModeSpecificInfo;

	typedef struct tFullIntraFreqMeasQuantity
	{
		uint32 filterCoefficient;
		sIntraFreqMeasQuantityModeSpecificInfo modeSpecificInfo;
	} sFullIntraFreqMeasQuantity;

	enum eIntraFreqReportingQuantityForRachModeSpecificInfo
	{
		eIntraFreqReportingQuantityForRachModeSpecificInfoFDD = 1,
		eIntraFreqReportingQuantityForRachModeSpecificInfoTDD = 2
	};

	typedef struct tIntraFreqRepQuantityRachTddList
	{
		uint32 n;
		uint32 elem[2];
	} sIntraFreqRepQuantityRachTddList;

	typedef struct tIntraFreqReportingQuantityForRachModeSpecificInfo
	{
		eIntraFreqReportingQuantityForRachModeSpecificInfo type;
		union
		{
			uint32 fddIntraFreqRepQuantityRach;									/* type = 1 */
			sIntraFreqRepQuantityRachTddList* pTddIntraFreqRepQuantityRachList;	/* type = 2 */
		} mode;
	} sIntraFreqReportingQuantityForRachModeSpecificInfo;

	typedef struct tIntraFreqReportingQuantityForRach
	{
		uint32 sfnSfnOtdType;
		sIntraFreqReportingQuantityForRachModeSpecificInfo modeSpecificInfo;
	} sIntraFreqReportingQuantityForRach;

	enum eCellReportingQuantitiesModeSpecificInfo
	{
		eCellReportingQuantitiesModeSpecificInfoFDD = 1,
		eCellReportingQuantitiesModeSpecificInfoTDD = 2
	};

	typedef struct tCellReportingQuantitiesModeSpecificInfoFDD
	{
		bool cpichEcN0ReportingIndicator;
		bool cpichRscpReportingIndicator;
		bool pathlossReportingIndicator;
	} sCellReportingQuantitiesModeSpecificInfoFDD;

	typedef struct tCellReportingQuantitiesModeSpecificInfoTDD
	{
		bool timeslotIscpReportingIndicator;
		bool proposedTgsnReportingRequired;
		bool primaryCcpchRscpReportingIndicator;
		bool pathlossReportingIndicator;
	} sCellReportingQuantitiesModeSpecificInfoTDD;

	typedef struct tCellReportingQuantitiesModeSpecificInfo
	{
		eCellReportingQuantitiesModeSpecificInfo type;
		union
		{
			sCellReportingQuantitiesModeSpecificInfoFDD* pFdd;	/* type = 1 */
			sCellReportingQuantitiesModeSpecificInfoTDD* pTdd;	/* type = 2 */
		} mode;
	} sCellReportingQuantitiesModeSpecificInfo;

	typedef struct tCellReportingQuantities
	{
		uint32 dummy;
		bool cellIdentityReportingIndicator;
		bool cellSynchronisationInfoReportingIndicator;
		sCellReportingQuantitiesModeSpecificInfo modeSpecificInfo;
	} sCellReportingQuantities;

	typedef struct tIntraFreqReportingQuantity
	{
		sCellReportingQuantities activeSetReportingQuantities;
		sCellReportingQuantities monitoredSetReportingQuantities;
		sCellReportingQuantities* pDetectedSetReportingQuantities;	// Optional
	} sIntraFreqReportingQuantity;

	typedef struct tMeasurementReportingMode
	{
		uint32 measurementReportTransferMode;
		uint32 periodicalOrEventTrigger;
	} sMeasurementReportingMode;

	enum eCellDchReportCriteria
	{
		eCellDchReportCriteriaIntraFreqReportingCriteria = 1, 
		intraFreqReportingCriteriaPeriodicalReportingCriteria = 2
	};
	enum eIntraFreqEvent
	{
		eIntraFreqEventE1a = 1,
		eIntraFreqEventE1b = 2,
		eIntraFreqEventE1c = 3,
		eIntraFreqEventE1d = 4,	// not used
		eIntraFreqEventE1e = 5,
		eIntraFreqEventE1f = 6,
		eIntraFreqEventE1g = 7,	// not used
		eIntraFreqEventE1h = 8,
		eIntraFreqEventE1i = 9
	};

	enum eForbiddenAffectCell
	{
		eForbiddenAffectCellFDD = 1,
		eForbiddenAffectCellTDD = 2
	};

	typedef struct tFullForbiddenAffectCell
	{
		eForbiddenAffectCell type;
		union
		{
			uint16 fdd_primaryScramblingCode;	/* type = 1 */
			sPrimaryCcpchInfo* pTdd;			/* type = 2 */
		} mode;
	} sFullForbiddenAffectCell;

	typedef struct tFullForbiddenAffectCellList
	{
		uint32 numElem;
		sFullForbiddenAffectCell* pList;
	} sFullForbiddenAffectCellList;

	typedef struct tFullEvent1a
	{
		uint32 triggeringCondition;
		uint8 reportingRange;
		sFullForbiddenAffectCellList* pForbiddenAffectCellList;	// Optional
		uint8 w;
		uint32 reportDeactivationThreshold;
		uint32 reportingAmount;
		uint32 reportingInterval;
	} sFullEvent1a;

	typedef struct tFullEvent1b
	{
		uint32 triggeringCondition;
		uint8 reportingRange;
		sFullForbiddenAffectCellList* pForbiddenAffectCellList;
		uint8 w;
	} sFullEvent1b;

	typedef struct tFullEvent1c
	{
		uint32 replacementActivationThreshold;
		uint32 reportingAmount;
		uint32 reportingInterval;
	} sFullEvent1c;

	typedef struct tFullEvent1e_f
	{
		uint32 triggeringCondition;
		int16 thresholdUsedFrequency;
	} sFullEvent1e_f;

	typedef struct tIntraFreqEvent
	{
		eIntraFreqEvent type;
		union
		{
			sFullEvent1a* pE1a;		/* type = 1 */
			sFullEvent1b* pE1b;		/* type = 2 */
			sFullEvent1c* pE1c;		/* type = 3 */
			sFullEvent1e_f* pE1e;	/* type = 5 */
			sFullEvent1e_f* pE1f;	/* type = 6 */
			int16 e1h;				/* type = 8 */
			int16 e1i;				/* type = 9 */
		} evt;
	} sIntraFreqEvent;

	enum eReportingCellStatus
	{
		eReportingCellStatusWithinActiveSet = 1,
		eReportingCellStatusWithinMonitoredSetUsedFreq = 2,
		eReportingCellStatusWithinActiveAndOrMonitoredUsedFreq = 3,
		eReportingCellStatusWithinDetectedSetUsedFreq = 4,
		eReportingCellStatusWithinMonitoredAndOrDetectedUsedFreq = 5,
		eReportingCellStatusAllActiveplusMonitoredSet = 6,
		eReportingCellStatusAllActivePlusDetectedSet = 7,
		eReportingCellStatusAllActivePlusMonitoredAndOrDetectedSet = 8,
		eReportingCellStatusWithinVirtualActSet = 9,
		eReportingCellStatusWithinMonitoredSetNonUsedFreq = 10,
		eReportingCellStatusWithinMonitoredAndOrVirtualActiveSetNonUsedFreq = 11,
		eReportingCellStatusAllVirtualActSetplusMonitoredSetNonUsedFreq = 12,
		eReportingCellStatusWithinActSetOrVirtualActSetInterRATcells = 13,
		eReportingCellStatusWithinActSetAndOrMonitoredUsedFreqOrVirtualActSetAndOrMonitoredNonUsedFreq = 14
	};

	typedef struct tReportingCellStatus
	{
		eReportingCellStatus type;
		union
		{
			uint32 withinActiveSet;																/* type = 1 */
			uint32 withinMonitoredSetUsedFreq;													/* type = 2 */
			uint32 withinActiveAndOrMonitoredUsedFreq;											/* type = 3 */
			uint32 withinDetectedSetUsedFreq;													/* type = 4 */
			uint32 withinMonitoredAndOrDetectedUsedFreq;										/* type = 5 */
			uint32 allActiveplusMonitoredSet;													/* type = 6 */
			uint32 allActivePlusDetectedSet;													/* type = 7 */
			uint32 allActivePlusMonitoredAndOrDetectedSet;										/* type = 8 */
			uint32 withinVirtualActSet;															/* type = 9 */
			uint32 withinMonitoredSetNonUsedFreq;												/* type = 10 */
			uint32 withinMonitoredAndOrVirtualActiveSetNonUsedFreq;								/* type = 11 */
			uint32 allVirtualActSetplusMonitoredSetNonUsedFreq;									/* type = 12 */
			uint32 withinActSetOrVirtualActSetInterRATcells;									/* type = 13 */
			uint32 withinActSetAndOrMonitoredUsedFreqOrVirtualActSetAndOrMonitoredNonUsedFreq;	/* type = 14 */
		} rct;
	} sReportingCellStatus;

	typedef struct tFullIntraFreqEventCriteria
	{
		sIntraFreqEvent event;
		uint8 hysteresis;
		uint32 timeToTrigger;
		sReportingCellStatus* pReportingCellStatus;	// Optional
	} sFullIntraFreqEventCriteria;

	typedef struct tFullIntraFreqEventCriteriaList
	{
		uint32 numElem;
		sFullIntraFreqEventCriteria* pList;
	} sFullIntraFreqEventCriteriaList;

	typedef struct tIntraFreqReportingCriteria
	{
		sFullIntraFreqEventCriteriaList* pEventCriteriaList;	// Optional
	} sIntraFreqReportingCriteria;

	typedef struct tFullPeriodicalReportingCriteria
	{
		uint32 reportingAmount;
		uint32 reportingInterval;
	} sFullPeriodicalReportingCriteria;

	typedef struct tCellDchReportCriteria
	{
		eCellDchReportCriteria type;
		union
		{
			sIntraFreqReportingCriteria* pIntraFreqReportingCriteria;		/* type = 1 */
			sFullPeriodicalReportingCriteria* pPeriodicalReportingCriteria;	/* type = 2 */
		} rc;
	} sCellDchReportCriteria;

   typedef struct tReportingInfoForCellDCH
   {
      sIntraFreqReportingQuantity intraFreqReportingQuantity;
      sMeasurementReportingMode measurementReportingMode;
      sCellDchReportCriteria reportCriteria;
   } sReportingInfoForCellDCH;

	typedef struct tIntraFreqMeasurementSysInfoRscp
	{
		uint8 intraFreqMeasurementID;
		sIntraFreqCellInfoSiListRscp* pIntraFreqCellInfoSiList;					// Optional
		sFullIntraFreqMeasQuantity* pIntraFreqMeasQuantity;						// Optional
		sIntraFreqReportingQuantityForRach* pIntraFreqReportingQuantityForRach;	// Optional
		uint32* pMaxReportedCellsOnRACH;										// Optional
		sReportingInfoForCellDCH* pReportingInfoForCellDCH;						// Optional
	} sIntraFreqMeasurementSysInfoRscp;

	enum eRemovedInterFreqCellList
	{
		eRemovedInterFreqCellListRemoveAllInterFreqCells  = 1,	// not used
		eRemovedInterFreqCellListRemoveSomeInterFreqCells = 2,
		eRemovedInterFreqCellListRemoveNoInterFreqCells = 3		// not used
	};

	typedef struct tRemovedInterFreqCellListRemoveSomeInterFreqCells
	{
		uint32 n;
		uint8 elem[32];
	} sRemovedInterFreqCellListRemoveSomeInterFreqCells;

	typedef struct tFullRemovedInterFreqCellList
	{
		eRemovedInterFreqCellList type;
		union
		{
			sRemovedInterFreqCellListRemoveSomeInterFreqCells *pRemoveSomeInterFreqCells;	/* type = 2 */
		} rem;
	} sFullRemovedInterFreqCellList;

	enum eFrequencyInfoModeSpecificInfo
	{
		eFrequencyInfoModeSpecificInfoFDD = 1,
		eFrequencyInfoModeSpecificInfoTDD = 2
	};

	typedef struct tFullFrequencyInfoFDD
	{
		uint16* pUarfcnUL;		// Optional
		uint16 uarfcnDL;
	} sFullFrequencyInfoFDD;

	typedef struct tFrequencyInfoModeSpecificInfo
	{
		eFrequencyInfoModeSpecificInfo type;
		union
		{
			sFullFrequencyInfoFDD* pFdd;	/* type = 1 */
			uint16 tddUarfcnNt;				/* type = 2 */
		} mode;
	} sFrequencyInfoModeSpecificInfo;

	typedef struct tNewInterFreqCellSiRscp
	{
		uint8* pInterFreqCellID;						// Optional
		sFrequencyInfoModeSpecificInfo* pFrequencyInfo;	// Optional
		sCellInfoSiRscp cellInfo;
	} sNewInterFreqCellSiRscp;

	typedef struct tNewInterFreqCellSiRscpList
	{
		uint32 numElem;
		sNewInterFreqCellSiRscp* pList;
	} sNewInterFreqCellSiRscpList;

	typedef struct tInterFreqCellInfoSiListRscp
	{
		sFullRemovedInterFreqCellList* pRemovedInterFreqCellList;	// Optional
		sNewInterFreqCellSiRscpList* pNewInterFreqCellList;			// Optional
	} sInterFreqCellInfoSiListRscp;

	typedef struct tInterFreqMeasurementSysInfoRscp
	{
		sInterFreqCellInfoSiListRscp* pInterFreqCellInfoSiList;	// Optional
	} sInterFreqMeasurementSysInfoRscp;

	typedef struct tMeasurementControlSysInfoUseOfHcsNotUsedCellSelectQualityMeasureCpichRscp
	{
		sIntraFreqMeasurementSysInfoRscp* pIntraFreqMeasurementSysInfo;	// Optional
		sInterFreqMeasurementSysInfoRscp* pInterFreqMeasurementSysInfo;	// Optional
	} sMeasurementControlSysInfoUseOfHcsNotUsedCellSelectQualityMeasureCpichRscp;

	enum eCellInfoSiECN0ModeSpecificInfo
	{
		eCellInfoSiECN0ModeSpecificInfoFDD = 1,
		eCellInfoSiECN0ModeSpecificInfoTDD = 2
	};

	typedef struct tCellInfoSiECN0ModeSpecificInfoFDD
	{
		uint16* pPrimaryCpichInfo_primaryScramblingCode;	// Optional
		int8* pPrimaryCpichTxPower;							// Optional
		bool readSfnIndicator;
		bool txDiversityIndicator;
	} sCellInfoSiECN0ModeSpecificInfoFDD;

	typedef struct tCellInfoSiECN0ModeSpecificInfoTDD {
		sPrimaryCcpchInfo primaryCcpchInfo;
		uint8* pPrimaryCcpchTxPower;			// Optional
		sTimeslotInfoList* pTimeslotInfoList;	// Optional
		bool readSfnIndicator;
	} sCellInfoSiECN0ModeSpecificInfoTDD;

	typedef struct tCellInfoSiECN0ModeSpecificInfo
	{
		eCellInfoSiECN0ModeSpecificInfo type;
		union
		{
			sCellInfoSiECN0ModeSpecificInfoFDD* pFdd;	/* type = 1 */
			sCellInfoSiECN0ModeSpecificInfoTDD* pTdd;	/* type = 2 */
		} mode;
	} sCellInfoSiECN0ModeSpecificInfo;

	typedef struct tCellSelectReselectInfoSIB11_12ECN0
	{
		int8 qOffset1SN;
		int8 qOffset2SN;
		int8* pMaxAllowedUlTxPower;	// Optional
		sCellSelectReselectInfoSIB11_12ModeSpecificInfo modeSpecificInfo;
	} sCellSelectReselectInfoSIB11_12ECN0;

	typedef struct tCellInfoSiECN0
	{
		int8 cellIndividualOffset;
		sReferenceTimeDifferenceToCell* pReferenceTimeDifferenceToCell;		// Optional
		sCellInfoSiECN0ModeSpecificInfo modeSpecificInfo;
		sCellSelectReselectInfoSIB11_12ECN0* pCellSelectionReselectionInfo;	// Optional
	} sCellInfoSiECN0;

	typedef struct tNewIntraFreqCellSiECN0
	{
		uint8* pIntraFreqCellID;	// Optional
		sCellInfoSiECN0 cellInfo;
	} sNewIntraFreqCellSiECN0;

	typedef struct tNewIntraFreqCellSiECN0List
	{
		uint32 numElem;
		sNewIntraFreqCellSiECN0* pList;
	} sNewIntraFreqCellSiECN0List;

	typedef struct tIntraFreqCellInfoSiListECN0
	{
		sFullRemovedIntraFreqCellList* pRemovedIntraFreqCellList;	// Optional
		sNewIntraFreqCellSiECN0List newIntraFreqCellList;
	} sIntraFreqCellInfoSiListECN0;

	typedef struct tIntraFreqMeasurementSysInfoECN0
	{
		uint8 intraFreqMeasurementID;
		sIntraFreqCellInfoSiListECN0* pIntraFreqCellInfoSiList;					// Optional
		sFullIntraFreqMeasQuantity* pIntraFreqMeasQuantity;						// Optional
		sIntraFreqReportingQuantityForRach* pIntraFreqReportingQuantityForRACH;	// Optional
		uint32* pMaxReportedCellsOnRACH;										// Optional
		sReportingInfoForCellDCH* pReportingInfoForCellDCH;						// Optional
	} sIntraFreqMeasurementSysInfoECN0;

	typedef struct tNewInterFreqCellSiECN0
	{
		uint8* pInterFreqCellID;						// Optional
		sFrequencyInfoModeSpecificInfo* pFrequencyInfo;	// Optional
		sCellInfoSiECN0 cellInfo;
	} sNewInterFreqCellSiECN0;

	typedef struct tNewInterFreqCellSiECN0List
	{
		uint32 numElem;
		sNewInterFreqCellSiECN0* pList;
	} sNewInterFreqCellSiECN0List;

	typedef struct tInterFreqCellInfoSiListECN0
	{
		sFullRemovedInterFreqCellList* pRemovedInterFreqCellList;	// Optional
		sNewInterFreqCellSiECN0List* pNewInterFreqCellList;			// Optional
	} sInterFreqCellInfoSiListECN0;

	typedef struct tInterFreqMeasurementSysInfoECN0
	{
		sInterFreqCellInfoSiListECN0* pInterFreqCellInfoSiList;	// Optional
	} sInterFreqMeasurementSysInfoECN0;

	typedef struct tMeasurementControlSysInfoUseOfHcsNotUsedCellSelectQualityMeasureCpichEcN0
	{
		sIntraFreqMeasurementSysInfoECN0* pIntraFreqMeasurementSysInfo;	// Optional
		sInterFreqMeasurementSysInfoECN0* pInterFreqMeasurementSysInfo;	// Optional
	} sMeasurementControlSysInfoUseOfHcsNotUsedCellSelectQualityMeasureCpichEcN0;

	typedef struct tMeasurementControlSysInfoUseOfHcsNotUsedCellSelectQualityMeasure 
	{
		eMeasurementControlSysInfoUseOfHcsNotUsedCellSelectQualityMeasure type;
		union
		{
			sMeasurementControlSysInfoUseOfHcsNotUsedCellSelectQualityMeasureCpichRscp* pCpichRscp;	/* type = 1 */
			sMeasurementControlSysInfoUseOfHcsNotUsedCellSelectQualityMeasureCpichEcN0* pCpichEcN0;	/* type = 2 */
		} qual;
	} sMeasurementControlSysInfoUseOfHcsNotUsedCellSelectQualityMeasure;

	enum eRemovedInterRATCellList
	{
		eRemovedInterRATCellListRemoveAllInterRATCells  = 1,	// not used
		eRemovedInterRATCellListRemoveSomeInterRATCells = 2,	
		eRemovedInterRATCellListRemoveNoInterRATCells	= 3		// not used
	};

	typedef struct tRemovedInterRATCellListRemoveSomeInterRATCells
	{
		uint32 n;
		uint8 elem[32];
	} sRemovedInterRATCellListRemoveSomeInterRATCells;

	typedef struct tFullRemovedInterRATCellList
	{
		eRemovedInterRATCellList type;
		union
		{
			sRemovedInterRATCellListRemoveSomeInterRATCells* pRemoveSomeInterRATCells;	/* type = 2 */
		} rcl;
	} sFullRemovedInterRATCellList;

	enum eNewInterRATCellBtechnologySpecificInfo
	{
		eNewInterRATCellBtechnologySpecificInfoGSM = 1,
		eNewInterRATCellBtechnologySpecificInfoIs2000 = 2, 
		eNewInterRATCellBtechnologySpecificInfoAbsent = 3,	// not used
		eNewInterRATCellBtechnologySpecificInfoSpare1 = 4	// not used
	};

	enum ePenaltyTimeRscp
	{
		ePenaltyTimeRscpNotUsed =    1,	// not used
		ePenaltyTimeRscpPt10    =    2,
		ePenaltyTimeRscpPt20    =    3,
		ePenaltyTimeRscpPt30    =    4,
		ePenaltyTimeRscpPt40    =    5,
		ePenaltyTimeRscpPt50    =    6,
		ePenaltyTimeRscpPt60    =    7,
	};

	typedef struct tPenaltyTimeRscp
	{
		ePenaltyTimeRscp type;
		union
		{
			uint32 pt10;	/* type = 2 */
			uint32 pt20;	/* type = 3 */
			uint32 pt30;	/* type = 4 */
			uint32 pt40;	/* type = 5 */
			uint32 pt50;	/* type = 6 */
			uint32 pt60;	/* type = 7 */
		} pt;
	} sPenaltyTimeRscp;

	typedef struct tHcsNeighbouringCellInformationRscp
	{
		uint8 hcsPRIO;
		uint8 qHCS;
		sPenaltyTimeRscp hcsCellReselectInformation_penaltyTime;
	} sHcsNeighbouringCellInformationRscp;

	typedef struct tCellSelectReselectInfoSIB11_12
	{
		int8 qOffset1SN;
		int8* pQoffset2SN;															// Optional
		int8* pMaxAllowedUlTxPower;													// Optional
		sHcsNeighbouringCellInformationRscp* pHcsNeighbouringCellInformationRscp;	// Optional
		sCellSelectReselectInfoSIB11_12ModeSpecificInfo modeSpecificInfo;
	} sCellSelectReselectInfoSIB11_12;

	typedef struct tBSIC
	{
		uint8 ncc;
		uint8 bcc;
	} sBSIC;

	typedef struct tNewInterRATCellB_technologySpecificInfoGSM
	{
		sCellSelectReselectInfoSIB11_12* pCellSelectionReselectionInfo;	// Optional
		int8 interRATCellIndividualOffset;
		sBSIC bsic;
		uint32 frequencyBand;
		uint16 bcchARFCN;
	} sNewInterRATCellB_technologySpecificInfoGSM;

	typedef struct tNewInterRATCellBtechnologySpecificInfo
	{
		eNewInterRATCellBtechnologySpecificInfo type;
		union
		{
			sNewInterRATCellB_technologySpecificInfoGSM* pGsm;	/* type = 1 */
			uint32 is2000_SpecificMeasInfo;						/* type = 2 */
		} tech;
	} sNewInterRATCellBtechnologySpecificInfo;

	typedef struct tNewInterRATCellB
	{
		uint8* pInterRATCellID;	// Optional
		sNewInterRATCellBtechnologySpecificInfo technologySpecificInfo;
	} sNewInterRATCellB;

	typedef struct tNewInterRATCellBList
	{
		uint32 numElem;
		sNewInterRATCellB* pList;
	} sNewInterRATCellBList;

	typedef struct tInterRATCellInfoListB
	{
		sFullRemovedInterRATCellList removedInterRATCellList;
		sNewInterRATCellBList newInterRATCellList;
	} sInterRATCellInfoListB;

	typedef struct tInterRATMeasurementSysInfoB
	{
		sInterRATCellInfoListB* pInterRATCellInfoList;	// Optional
	} sInterRATMeasurementSysInfoB;

	typedef struct tMeasurementControlSysInfoUseOfHcsNotUsed
	{
		sMeasurementControlSysInfoUseOfHcsNotUsedCellSelectQualityMeasure cellSelectQualityMeasure;
		sInterRATMeasurementSysInfoB* pInterRATMeasurementSysInfo;	// Optional
	} sMeasurementControlSysInfoUseOfHcsNotUsed;

	enum eMeasurementControlSysInfoUseOfHcsUsedCellSelectQualityMeasure
	{
		eMeasurementControlSysInfoUseOfHcsUsedCellSelectQualityMeasureCpichRscp = 1,
		eMeasurementControlSysInfoUseOfHcsUsedCellSelectQualityMeasureCpichEcN0 = 2
	};

	enum eCellInfoSiHcsRscpModeSpecificInfo
	{
		eCellInfoSiHcsRscpModeSpecificInfoFDD = 1,
		eCellInfoSiHcsRscpModeSpecificInfoTDD = 2
	};

	typedef struct tCellInfoSiHcsRscpModeSpecificInfoFDD
	{
		uint16* pPrimaryCpichInfo_primaryScramblingCode;	// Optional
		int8* pPrimaryCpichTxPower;							// Optional
		bool readSfnIndicator;
		bool txDiversityIndicator;
	} sCellInfoSiHcsRscpModeSpecificInfoFDD;

	typedef struct tCellInfoSiHcsRscpModeSpecificInfoTDD
	{
		sPrimaryCcpchInfo primaryCcpchInfo;
		uint8* pPrimaryCcpchTxPower;			// Optional
		sTimeslotInfoList* pTimeslotInfoList;	// Optional
		bool readSfnIndicator;
	} sCellInfoSiHcsRscpModeSpecificInfoTDD;

	typedef struct tCellInfoSiHcsRscpModeSpecificInfo
	{
		eCellInfoSiHcsRscpModeSpecificInfo type;
		union
		{
			sCellInfoSiHcsRscpModeSpecificInfoFDD* pFdd;	/* type = 1 */
			sCellInfoSiHcsRscpModeSpecificInfoTDD* pTdd;	/* type = 2 */
		} mode;
	} sCellInfoSiHcsRscpModeSpecificInfo;

	typedef struct tCellSelectReselectInfoSIB11_12HcsRscp
	{
		int8 qOffsetSN;
		int8* pMaxAllowedUlTxPower;	// Optional
		sHcsNeighbouringCellInformationRscp* pHcsNeighbouringCellInformationRscp;	// Optional
		sCellSelectReselectInfoSIB11_12ModeSpecificInfo modeSpecificInfo;
	} sCellSelectReselectInfoSIB11_12HcsRscp;

	typedef struct tCellInfoSiHcsRscp
	{
		int8 cellIndividualOffset;
		sReferenceTimeDifferenceToCell* pReferenceTimeDifferenceToCell;			// Optional
		sCellInfoSiHcsRscpModeSpecificInfo modeSpecificInfo;
		sCellSelectReselectInfoSIB11_12HcsRscp* pCellSelectionReselectionInfo;	// Optional
	} sCellInfoSiHcsRscp;

	typedef struct tNewIntraFreqCellSiHcsRscp
	{
		uint8* pIntraFreqCellID;	// Optional
		sCellInfoSiHcsRscp cellInfo;
	} sNewIntraFreqCellSiHcsRscp;

	typedef struct tNewIntraFreqCellSiHcsRscpList
	{
		uint32 numElem;
		sNewIntraFreqCellSiHcsRscp* pList;
	} sNewIntraFreqCellSiHcsRscpList;

	typedef struct tIntraFreqCellInfoSiListHcsRscp
	{
		sFullRemovedIntraFreqCellList* pRemovedIntraFreqCellList;	// Optional
		sNewIntraFreqCellSiHcsRscpList newIntraFreqCellList;
	} sIntraFreqCellInfoSiListHcsRscp;

	typedef struct tIntraFreqMeasurementSysInfoHcsRscp
	{
		uint8 intraFreqMeasurementID;
		sIntraFreqCellInfoSiListHcsRscp* pIntraFreqCellInfoSiList;				// Opitonal
		sFullIntraFreqMeasQuantity* pIntraFreqMeasQuantity;						// Optional
		sIntraFreqReportingQuantityForRach* pIntraFreqReportingQuantityForRACH;	// Optional
		uint32* pMaxReportedCellsOnRACH;										// Optional
		sReportingInfoForCellDCH* pReportingInfoForCellDCH;						// Optional
	} sIntraFreqMeasurementSysInfoHcsRscp;

	typedef struct tNewInterFreqCellSiHcsRscp
	{
		uint8* pInterFreqCellID;						// Optional
		sFrequencyInfoModeSpecificInfo* pFrequencyInfo;	// Optional
		sCellInfoSiHcsRscp cellInfo;
	} sNewInterFreqCellSiHcsRscp;

	typedef struct tNewInterFreqCellSiHcsRscpList
	{
		uint32 numElem;
		sNewInterFreqCellSiHcsRscp* pList;
	} sNewInterFreqCellSiHcsRscpList;

	typedef struct tInterFreqCellInfoSiListHcsRscp
	{
		sFullRemovedInterFreqCellList* pRemovedInterFreqCellList;	// Optional
		sNewInterFreqCellSiHcsRscpList* pNewInterFreqCellList;		// Optional
	} sInterFreqCellInfoSiListHcsRscp;

	typedef struct tInterFreqMeasurementSysInfoHcsRscp
	{
		sInterFreqCellInfoSiListHcsRscp* pInterFreqCellInfoSiList;	// Optional
	} sInterFreqMeasurementSysInfoHcsRscp;

	typedef struct tMeasurementControlSysInfoUseOfHcsUsedCellSelectQualityMeasurCpichRscp
	{
		sIntraFreqMeasurementSysInfoHcsRscp* pIntraFreqMeasurementSysInfo;	// Optional
		sInterFreqMeasurementSysInfoHcsRscp* pInterFreqMeasurementSysInfo;	// Optional
	} sMeasurementControlSysInfoUseOfHcsUsedCellSelectQualityMeasureCpichRscp;

	enum eCellInfoSiHcsECN0ModeSpecificInfo
	{
		eCellInfoSiHcsECN0ModeSpecificInfoFDD = 1, 
		eCellInfoSiHcsECN0ModeSpecificInfoTDD = 2
	};

	typedef struct tCellInfoSiHcsECN0ModeSpecificInfoFDD
	{
		uint16* pPrimaryCpichInfo_primaryScramblingCode;	// Optional
		int8* pPrimaryCpichTxPower;							// Optional
		bool readSfnIndicator;
		bool txDiversityIndicator;
	} sCellInfoSiHcsECN0ModeSpecificInfoFDD;

	typedef struct tCellInfoSiHcsECN0ModeSpecificInfoTDD
	{
		sPrimaryCcpchInfo primaryCcpchInfo;
		uint8* pPrimaryCcpchTxPower;			// Optional
		sTimeslotInfoList* pTimeslotInfoList;	// Optional
		bool readSfnIndicator;	
	} sCellInfoSiHcsECN0ModeSpecificInfoTDD;

	typedef struct tCellInfoSiHcsECN0ModeSpecificInfo
	{
		eCellInfoSiHcsECN0ModeSpecificInfo type;
		union
		{
			sCellInfoSiHcsECN0ModeSpecificInfoFDD* pFdd;	/* type = 1 */
			sCellInfoSiHcsECN0ModeSpecificInfoTDD* pTdd;	/* type = 2 */
		} mode;
	} sCellInfoSiHcsECN0ModeSpecificInfo;

	typedef struct tTemporaryOffsetList
	{
		uint32 temporaryOffset1;
		uint32 temporaryOffset2;
	} sTemporaryOffsetList;

	enum ePenaltyTimeECN0
	{
		ePenaltyTimeECN0NotUsed = 1,
		ePenaltyTimeECN0Pt10	= 2,
		ePenaltyTimeECN0Pt20	= 3,
		ePenaltyTimeECN0Pt30	= 4,
		ePenaltyTimeECN0Pt40	= 5,
		ePenaltyTimeECN0Pt50	= 6,
		ePenaltyTimeECN0Pt60	= 7
	};

	typedef struct tPenaltyTimeECN0
	{
		ePenaltyTimeECN0 type;
		union
		{
			sTemporaryOffsetList* pPt10;	/* type = 2 */
			sTemporaryOffsetList* pPt20;	/* type = 3 */
			sTemporaryOffsetList* pPt30;	/* type = 4 */
			sTemporaryOffsetList* pPt40;	/* type = 5 */
			sTemporaryOffsetList* pPt50;	/* type = 6 */
			sTemporaryOffsetList* pPt60;	/* type = 7 */
		} pt;
	} sPenaltyTimeECN0;

	typedef struct tHcsNeighbouringCellInformationECN0
	{
		uint8 hcsPRIO;
		uint8 qHCS;
		sPenaltyTimeECN0 hcsCellReselectInformation_penaltyTime;
	} sHcsNeighbouringCellInformationECN0;

	typedef struct tCellSelectReselectInfoSIB11_12HcsECN0
	{
		int8 qOffset1SN;
		int8 qOffset2SN;
		int8* pMaxAllowedUlTxPower;													// Optional
		sHcsNeighbouringCellInformationECN0* pHcsNeighbouringCellInformationECN0;	// Optional
		sCellSelectReselectInfoSIB11_12ModeSpecificInfo modeSpecificInfo;
	} sCellSelectReselectInfoSIB11_12HcsECN0;

	typedef struct tCellInfoSiHcsECN0
	{
		int8 cellIndividualOffset;
		sReferenceTimeDifferenceToCell* pReferenceTimeDifferenceToCell;			// Optional
		sCellInfoSiHcsECN0ModeSpecificInfo modeSpecificInfo;
		sCellSelectReselectInfoSIB11_12HcsECN0* pCellSelectionReselectionInfo;	// Optional
	} sCellInfoSiHcsECN0;

	typedef struct tNewIntraFreqCellSiHcsECN0
	{
		uint8* pIntraFreqCellID;	// Optional
		sCellInfoSiHcsECN0 cellInfo;
	} sNewIntraFreqCellSiHcsECN0;

	typedef struct tNewIntraFreqCellSiHcsECN0List
	{
		uint32 numElem;
		sNewIntraFreqCellSiHcsECN0* pList;
	} sNewIntraFreqCellSiHcsECN0List;

	typedef struct tIntraFreqCellInfoSiListHcsECN0
	{
		sFullRemovedIntraFreqCellList* pRemovedIntraFreqCellList;	// Optional
		sNewIntraFreqCellSiHcsECN0List newIntraFreqCellList;
	} sIntraFreqCellInfoSiListHcsECN0;

	typedef struct tIntraFreqMeasurementSysInfoHcsECN0
	{
		uint8 intraFreqMeasurementID;
		sIntraFreqCellInfoSiListHcsECN0* pIntraFreqCellInfoSiList;				// Optional
		sFullIntraFreqMeasQuantity* pIntraFreqMeasQuantity;						// Optional
		sIntraFreqReportingQuantityForRach* pIntraFreqReportingQuantityForRACH;	// Optional
		uint32* pMaxReportedCellsOnRACH;										// Optional
		sReportingInfoForCellDCH* pReportingInfoForCellDCH;						// Optional
	} sIntraFreqMeasurementSysInfoHcsECN0;

	typedef struct tNewInterFreqCellSiHcsECN0
	{
		uint8* pInterFreqCellID;							// Optionial
		sFrequencyInfoModeSpecificInfo* pFrequencyInfo;		// Optional
		sCellInfoSiHcsECN0 cellInfo;
	} sNewInterFreqCellSiHcsECN0;

	typedef struct tNewInterFreqCellSiHcsECN0List
	{
		uint32 numElem;
		sNewInterFreqCellSiHcsECN0* pList;
	} sNewInterFreqCellSiHcsECN0List;

	typedef struct tInterFreqCellInfoSiListHcsECN0
	{
		sFullRemovedInterFreqCellList* pRemovedInterFreqCellList;	// Optional
		sNewInterFreqCellSiHcsECN0List* pNewInterFreqCellList;		// Optional
	} sInterFreqCellInfoSiListHcsECN0;

	typedef struct tInterFreqMeasurementSysInfoHcsECN0
	{
		sInterFreqCellInfoSiListHcsECN0* pInterFreqCellInfoSiList;	// Optional
	} sInterFreqMeasurementSysInfoHcsECN0;

	typedef struct tMeasurementControlSysInfoUseOfHcsUsedCellSelectQualityMeasureCpichEcN0
	{
		sIntraFreqMeasurementSysInfoHcsECN0* pIntraFreqMeasurementSysInfo;	// Optional
		sInterFreqMeasurementSysInfoHcsECN0* pInterFreqMeasurementSysInfo;	// Optional
	} sMeasurementControlSysInfoUseOfHcsUsedCellSelectQualityMeasureCpichEcN0;

	typedef struct tMeasurementControlSysInfoUseOfHcsUsedCellSelectQualityMeasure
	{
		eMeasurementControlSysInfoUseOfHcsUsedCellSelectQualityMeasure type;
		union
		{
			sMeasurementControlSysInfoUseOfHcsUsedCellSelectQualityMeasureCpichRscp* pCpichRscp;	/* type = 1 */
			sMeasurementControlSysInfoUseOfHcsUsedCellSelectQualityMeasureCpichEcN0* pCpichEcN0;	/* type = 2 */
		} qual;
	} sMeasurementControlSysInfoUseOfHcsUsedCellSelectQualityMeasure;

	enum eNewInterRATCellTechnologySpecificInfo
	{
		eNewInterRATCellTechnologySpecificInfoGSM		= 1,
		eNewInterRATCellTechnologySpecificInfoIs2000	= 2,
		eNewInterRATCellTechnologySpecificInfoAbsent	= 3,
		eNewInterRATCellTechnologySpecificInfoSpare1	= 4
	};

	typedef struct tNewInterRATCellTechnologySpecificInfoGSM
	{
		sCellSelectReselectInfoSIB11_12* pCellSelectionReselectionInfo;	// Optional
		int8 interRATCellIndividualOffset;
		sBSIC bsic;
		uint32 frequencyBand;
		uint16 bcchARFCN;
	} sNewInterRATCellTechnologySpecificInfoGSM;

	typedef struct tNewInterRATCellTechnologySpecificInfo
	{
		eNewInterRATCellTechnologySpecificInfo type;
		union
		{
			sNewInterRATCellTechnologySpecificInfoGSM* pGsm;/* type = 1 */
			uint32 is2000_SpecificMeasInfo;					/* type = 2 */
		} tech;
	} sNewInterRATCellTechnologySpecificInfo;

	typedef struct tFullNewInterRATCell
	{
		uint8* pInterRATCellID;	// Optional
		sNewInterRATCellTechnologySpecificInfo technologySpecificInfo;
	} sFullNewInterRATCell;

	typedef struct tNewInterRATCell
	{
		uint32 numElem;
		sFullNewInterRATCell* pList;
	} sFullNewInterRATCellList;

	typedef struct tCellsForInterRATMeasList
	{
		uint32 n;
		uint8 elem[32];
	} sCellsForInterRATMeasList;

	typedef struct tFullInterRATCellInfoList
	{
		sFullRemovedInterRATCellList removedInterRATCellList;
		sFullNewInterRATCellList newInterRATCellList;
		sCellsForInterRATMeasList* pCellsForInterRATMeasList;	// Optional
	} sFullInterRATCellInfoList;

	typedef struct tInterRATMeasurementSysInfo
	{
		sFullInterRATCellInfoList* pInterRATCellInfoList;	// Optional
	} sInterRATMeasurementSysInfo;

	typedef struct tMeasurementControlSysInfoUseOfHcsUsed
	{
		sMeasurementControlSysInfoUseOfHcsUsedCellSelectQualityMeasure cellSelectQualityMeasure;
		sInterRATMeasurementSysInfo* pInterRATMeasurementSysInfo;	// Optioinal
	} sMeasurementControlSysInfoUseOfHcsUsed;

	typedef struct tMeasurementControlSysInfoUseOfHcs
	{
		eMeasurementControlSysInfoUseOfHcs type;
		union
		{
			sMeasurementControlSysInfoUseOfHcsNotUsed* pHcsNotUsed;	/* type = 1 */
			sMeasurementControlSysInfoUseOfHcsUsed* pHcsUsed;		/* type = 2 */
		} hcs;
	} sMeasurementControlSysInfoUseOfHcs;

	enum eUlTrChIdentity
	{
		eUlTrChIdentityDch			= 1,
		eUlTrChIdentityRachorcpch	= 2,	// not used
		eUlTrChIdentityUsch			= 3
	};

	typedef struct tUlTrChIdentity
	{
		eUlTrChIdentity type;
		union
		{
			uint8 dch;	/* type = 1 */
			uint8 usch;	/* type = 3 */
		} id;
	} sUlTrChIdentity;

	typedef struct tUlTrChIdentityList
	{
		uint32 numElem;
		sUlTrChIdentity* pList;
	} sUlTrChIdentityList;

	enum eTrafficVolumeMeasQuantity
	{
		eTrafficVolumeMeasQuantityRlcBufferPayload = 1,		// not used		
		eTrafficVolumeMeasQuantityAverageRlcBufferPayload = 2,
		eTrafficVolumeMeasQuantityVarianceOfRlcBufferPayload = 3
	};

	typedef struct tTrafficVolumeMeasQuantity
	{
		eTrafficVolumeMeasQuantity type;
		union
		{
			uint8 averageRlcBufferPayload;		/* type = 2 */
			uint8 varianceOfRlcBufferPayload;	/* type = 3 */
		} qual;
	} sTrafficVolumeMeasQuantity;

	typedef struct tTrafficVolumeReportingQuantity
	{
		bool rlcRbBufferPayload;
		bool rlcRbBufferPayloadAverage;
		bool rlcRbBufferPayloadVariance;
	} sTrafficVolumeReportingQuantity;

	typedef struct tTrafficVolumeEventParam
	{
		uint32 eventID;
		uint32 reportingThreshold;
		uint32* pTimeToTrigger;					// Optional
		uint32* pPendingTimeAfterTrigger;		// Optional
		uint32* pTxInterruptionAfterTrigger;	// Optional
	} sTrafficVolumeEventParam;

	typedef struct tTrafficVolumeEventParamList
	{
		uint32 numElem;
		sTrafficVolumeEventParam* pList;
	} sTrafficVolumeEventParamList;

	typedef struct tFullTransChCriteria
	{
		sUlTrChIdentity* pUlTransportChannelID;					// Optional
		sTrafficVolumeEventParamList* pEventSpecificParameters;	// Optional
	} sFullTransChCriteria;

	typedef struct tFullTransChCriteriaList
	{
		uint32 numElem;
		sFullTransChCriteria* pList;
	} sFullTransChCriteriaList;

	typedef struct tTrafficVolumeReportingCriteria
	{
		sFullTransChCriteriaList* pTransChCriteriaList;	// Optional
	} sTrafficVolumeReportingCriteria;

	enum eTrafficVolumeReportCriteriaSysInfo
	{
		eTrafficVolumeReportCriteriaSysInfoTrafficVolumeReportingCriteria = 1,
		eTrafficVolumeReportCriteriaSysInfoPeriodicalReportingCriteria = 2
	};

	typedef struct tTrafficVolumeReportCriteriaSysInfo
	{
		eTrafficVolumeReportCriteriaSysInfo type;
		union
		{
			sTrafficVolumeReportingCriteria* pTtrafficVolumeReportingCriteria;	/* type = 1 */
			sFullPeriodicalReportingCriteria* pPeriodicalReportingCriteria;		/* type = 2 */
		} si;
	} sTrafficVolumeReportCriteriaSysInfo;

	typedef struct tFullTrafficVolumeMeasSysInfo
	{
		uint8 trafficVolumeMeasurementID;
		sUlTrChIdentityList* pTrafficVolumeMeasurementObjectList;			// Optional
		sTrafficVolumeMeasQuantity* pTrafficVolumeMeasQuantity;				// Optional
		sTrafficVolumeReportingQuantity* pTrafficVolumeReportingQuantity;	// Optional
		sTrafficVolumeReportingCriteria* pDummy;							// Optional
		uint32* pMeasurementValidity_ueState;								// Optional
		sMeasurementReportingMode measurementReportingMode;
		sTrafficVolumeReportCriteriaSysInfo reportCriteriaSysInf;
	} sFullTrafficVolumeMeasSysInfo;

	typedef struct tUeInternalMeasQuantity
	{
		uint32 measurementQuantity;
		uint32 filterCoefficient;
	} sUeInternalMeasQuantity;

	typedef struct tUeInternalMeasurementSysInfo
	{
		uint8 ueInternalMeasurementID;
		sUeInternalMeasQuantity ueInternalMeasQuantity;
	} sUeInternalMeasurementSysInfo;

	typedef struct tFullMeasurementControlSysInfo
	{
		sMeasurementControlSysInfoUseOfHcs useOfHcs;
		sFullTrafficVolumeMeasSysInfo* pTrafficVolumeMeasSysInfo;	// Optional
		sUeInternalMeasurementSysInfo* pDummy;						// Optional
	} sFullMeasurementControlSysInfo;

	typedef struct tSysInfoType11
	{
      bool sib12indicator;
      sFachMeasurementOccasionInfo* pFachMeasurementOccasionInfo;	// Optional
      sFullMeasurementControlSysInfo measurementControlSysInfo;
      // Not Yet Implemented - TO DO: ASN1T_SysInfoType11_v4b0NonCriticalExtensions* pV4b0NonCriticalExtensions;// Optional
	} sSysInfoType11;

#ifdef __cplusplus
} // extern "C" {
#endif

#pragma pack(pop)

#endif //  __BCH_L3_SIB3_TYPES_H__22596B1A_F66E_4335_AAAB_474E627F0FDE__

