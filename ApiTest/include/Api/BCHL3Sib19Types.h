#ifndef __BCH_L3_SIB19_TYPES_H__B8527E0A_E6FA_462A_A679_0E5198FD1079__
#define __BCH_L3_SIB19_TYPES_H__B8527E0A_E6FA_462A_A679_0E5198FD1079__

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
	// SIB19 Structures:
	////////////////////////////

	typedef struct tSIB19NonCriticalExtensionsNonCriticalExtensions
	{
		uint8 __dummy__;
	} sSIB19NonCriticalExtensionsNonCriticalExtensions;

	typedef struct tEutraFrequencyAndPriorityInfoExt
	{
		int8* pQqualMinEutra;	// Optional
		uint8* pThreshXhigh2;	// Optional
		uint8* pThreshXlow2;	// Optional
	} sEutraFrequencyAndPriorityInfoExt;

	typedef struct tUtraPriorityInfoListExt 
	{
		uint8* pThreshServingLow2;	// Optional, NOT a list
	} sUtraPriorityInfoListExt;

	typedef struct tSIB19Ext
	{
		sUtraPriorityInfoListExt utraPriorityInfoListExt;							// Not a list
		uint32 numEutraFrequencyAndPriorityInfoExtElems;							// number of elements in pEutraFrequencyAndPriorityInfoListExt
		sEutraFrequencyAndPriorityInfoExt* pEutraFrequencyAndPriorityInfoListExt;	// List, not optional
	} sSIB19Ext;

	typedef struct tSIB19NonCriticalExtensions
	{
		sSIB19Ext sib19ext;
		sSIB19NonCriticalExtensionsNonCriticalExtensions* pNCEDummy;	// Optional pointer to dummy
	} sSIB19NonCriticalExtensions;

	typedef struct tEutraBlacklistedCell
	{
		uint16 physicalCellIdentity;
	} sEutraBlacklistedCell;

	typedef struct tEutraFrequencyAndPriorityInfo
	{
		uint16 earfcn;
		uint32* pMeasurementBandwidth;	// Optional
		uint8 priority;
		int8 qRxLevMinEUTRA;
		uint8 threshXhigh;
		uint8 threshXlow;
		uint32 numEutraBlacklistedCells;					// number of elements in pEutraBlackListedCellList
		sEutraBlacklistedCell* pEutraBlackListedCellList;	// Optional, List
		BOOL eutraDetection;
	} sEutraFrequencyAndPriorityInfo;

	typedef struct tGsmCGFollowingARFCNsContinuousRange
	{
		uint16 endingARFCN;
	} sGsmCGFollowingARFCNsContinuousRange;

	typedef struct tGsmCGFollowingARFCNsVariableBitMap
	{
		uint32 numocts;
		uint8 data[16];
	} sGsmCGFollowingARFCNsVariableBitMap;

	typedef struct tGsmCGFollowingARFCNsEquallySpaced
	{
		uint8 arfcnSpacing;
		uint8 numberOfFollowingARFCNs;
	} sGsmCGFollowingARFCNsEquallySpaced;

	typedef struct tGsmCGFollowingARFCNsExplicitList
	{
		uint32 n;
		uint16 elem[31];
	} sGsmCGFollowingARFCNsExplicitList;

	enum eGsmCGFollowingARFCNs
	{
		eGsmCGFollowingARFCNsExplicitList		= 1,
		eGsmCGFollowingARFCNsEquallySpaced		= 2,
		eGsmCGFollowingARFCNsVariableBitMap		= 3,
		eGsmCGFollowingARFCNsContinuousRange	= 4
	};

	typedef struct tGsmCellGroupFollowingARFCNs 
	{
		enum eGsmCGFollowingARFCNs type;
		union 
		{
			sGsmCGFollowingARFCNsExplicitList* pExplicitList;
			sGsmCGFollowingARFCNsEquallySpaced* pEquallySpaced;
			sGsmCGFollowingARFCNsVariableBitMap* pVariableBitMap;
			sGsmCGFollowingARFCNsContinuousRange* pContinuousRange;
		} gsmCG;
	} sGsmCellGroupFollowingARFCNs;

	typedef struct tGsmCellGroup
	{
		uint16 startingARFCN;
		uint32 bandIndicator;
		sGsmCellGroupFollowingARFCNs followingARFCNs;
	} sGsmCellGroup;

	typedef struct tGsmPriorityInfo 
	{
		sGsmCellGroup gsmCellGroup;
		uint8 priority;
		int8 qRxLevMinGSM;
		uint8 threshXhigh;
		uint8 threshXlow;
	} sGsmPriorityInfo;

	typedef struct tUtranTDDFrequency
	{
		uint16 uarfcn;
		uint8 priority;
		uint8 threshXhigh;
		uint8 threshXlow;
		int8* pQRxLevMinTDD;		// Optional
	} sUtranTDDFrequency;

	typedef struct tUtranFDDFrequency
	{
		uint16 uarfcn;
		uint8 priority;
		uint8 threshXhigh;
		uint8 threshXlow;
		int8* pQqualMinFDD;			// Optional
		int8* pQRxLevMinFDD;		// Optional
	} sUtranFDDFrequency;

	typedef struct tUtraServingCell
	{
		uint8 priority;
		uint8 prioritySearch1;
		uint8* pPrioritySearch2;	// Optional
		uint8 threshServingLow;
	} sUtraServingCell;

	typedef struct tUtraPriorityInfo
	{
		sUtraServingCell utraServingCell;
		uint32 numUtranFDDFrequencies;				// number of elements in pUtranFDDFrequencyList
		sUtranFDDFrequency* pUtranFDDFrequencyList;	// Optional, List 
		uint32 numUtranTDDFrequencies;				// number of elements in pUtranTDDFrequencyList
		sUtranTDDFrequency* pUtranTDDFrequencyList;	// Optional, List
	} sUtraPriorityInfo;

	typedef struct tParsedSIB19
	{
		sUtraPriorityInfo utraPriorityInfo; 
		uint32 numGsmPriorityInfoElems;										// Number of elements in pGsmPriorityInfoList
		sGsmPriorityInfo* pGsmPriorityInfoList;								// Optional, List
		uint32 numEutraFrequencyAndPriorityInfoElems;						// Number of elements in pEutraFrequencyAndPriorityInfoList
		sEutraFrequencyAndPriorityInfo* pEutraFrequencyAndPriorityInfoList;	// Optional, List
		sSIB19NonCriticalExtensions* pNonCriticalExtensions;				// Optional
	} sParsedSIB19;

#ifdef __cplusplus
} // extern "C" {
#endif

#pragma pack(pop)

#endif // __BCH_L3_SIB19_TYPES_H__B8527E0A_E6FA_462A_A679_0E5198FD1079__


