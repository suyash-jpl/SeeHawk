#ifndef __BCH_L3_SIB3_TYPES_H__22596B1A_F66E_4335_AAAB_474E627F0FDE__
#define __BCH_L3_SIB3_TYPES_H__22596B1A_F66E_4335_AAAB_474E627F0FDE__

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
	// Full SIB3 Structures:
	////////////////////////////

	typedef struct tFullMappingFunctionParameter
	{
		uint32 functionType;
		uint8* pMapParameter1;	// Optional
		uint8 mapParameter2;
		uint8* pUpperLimit;		// Optional
	} sFullMappingFunctionParameter;

	typedef struct tFullMappingFunctionParameterList
	{
		uint32 numElem;
		sFullMappingFunctionParameter* pList;
	} sFullMappingFunctionParameterList;

	typedef struct tFullMapping
	{
		uint32 rat;
		sFullMappingFunctionParameterList mappingFunctionParameterList;
	} sFullMapping;

	typedef struct tFullMappingList
	{
		uint32 numElem;
		sFullMapping* pList;
	} sFullMappingList;

	enum eCellSelectReselectInfoSIB3_4CellSelectQualityMeasure
	{
		eCellSelectReselectInfoSIB3_4CellSelectQualityMeasureCpichEcN0 = 1, 
		eCellSelectReselectInfoSIB3_4CellSelectQualityMeasureCpichRSCP = 2	// not used
	};

	typedef struct tCellSelectReselectInfoSIB_3_4CellSelectQualityMeasureCpichEcN0
	{
		uint8* pQHYST2_S;	// Optional
	} sCellSelectReselectInfoSIB_3_4CellSelectQualityMeasureCpichEcN0;

	typedef struct tCellSelectReselectInfoSIB3_4CellSelectQualityMeasure
	{
		eCellSelectReselectInfoSIB3_4CellSelectQualityMeasure type;
		union 
		{
			sCellSelectReselectInfoSIB_3_4CellSelectQualityMeasureCpichEcN0 *pCichEcN0;	/* type = 1 */
		} qual;
	} sCellSelectReselectInfoSIB3_4CellSelectQualityMeasure;

	enum eCellSelectReselectInfoSIB3_4ModeSpecificInfo
	{
		eCellSelectReselectInfoSIB3_4ModeSpecificInfoFDD = 1,
		eCellSelectReselectInfoSIB3_4ModeSpecificInfoTDD = 2
	};

	typedef struct tRatFDDInfo
	{
		uint32 ratIdentifier;
		int8 sSearchRAT;
		int8* pShcsRAT;	// Optional
		int8 sLimitSearchRAT;
	} sRatFDDInfo;

	typedef struct tRatFDDInfoList
	{
		uint32 numElem;
		sRatFDDInfo* pList;
	} sRatFDDInfoList;

	typedef struct tCellSelectReselectInfoSIB3_4ModeSpecificInfoFDD
	{
		int8* pSintrasearch;		// Optional
		int8* pSintersearch;		// Optional
		int8* pSsearchHCS;			// Optional
		sRatFDDInfoList* pRatList;	// Optional
		int8 qQualMin;
		int8 qRxlevMin;
	} sCellSelectReselectInfoSIB3_4ModeSpecificInfoFDD;

	typedef struct tRatTDDInfo
	{
		uint32 ratIdentifier;
		int8 sSearchRAT;
		int8* pShcsRAT;	// Optional
		int8 sLimitSearchRAT;
	} sRatTDDInfo;

	typedef struct tRatTDDInfoList
	{
		uint32 numElem;
		sRatTDDInfo* pList;
	} sRatTDDInfoList;

	typedef struct tCellSelectReselectInfoSIB3_4ModeSpecificInfoTDD
	{
		int8* pSintrasearch;		// Optional
		int8* pSintersearch;		// Optional
		int8* pSsearchHCS;			// Optional
		sRatTDDInfoList* pRatList;	// Optional
		int8 qRxlevMin;
	} sCellSelectReselectInfoSIB3_4ModeSpecificInfoTDD;

	typedef struct tCellSelectReselectInfoSIB3_4ModeSpecificInfo
	{
		eCellSelectReselectInfoSIB3_4ModeSpecificInfo type;
		union
		{
			sCellSelectReselectInfoSIB3_4ModeSpecificInfoFDD* pFdd;	/* type = 1 */
			sCellSelectReselectInfoSIB3_4ModeSpecificInfoTDD* pTdd;	/* type = 2 */
		} mode;
	} sCellSelectReselectInfoSIB3_4ModeSpecificInfo;

	enum eTcrMax
	{
		eTcrMaxNotUsed = 1,	// not used
		eTcrMaxt30     = 2, 
		eTcrMaxt60     = 3,
		eTcrMaxt120    = 4,
		eTcrMaxt180    = 5, 
		eTcrMaxt240    = 6
	};

	typedef struct tNcrtCrMaxHyst
	{
		uint8 nCR;
		uint32 tCRMaxHyst;
	} sNcrtCrMaxHyst;

	typedef struct tTcrMax
	{
		eTcrMax type;
		union
		{
			sNcrtCrMaxHyst* pT30;	/* type = 2 */
			sNcrtCrMaxHyst* pT60;	/* type = 3 */ 
			sNcrtCrMaxHyst* pT120;	/* type = 4 */
			sNcrtCrMaxHyst* pT180;	/* type = 5 */
			sNcrtCrMaxHyst* pT240;	/* type = 6 */
		} hyst;
	} sTcrMax;

	typedef struct tHcsServingCellInformation
	{
		uint8 hcsPRIO;
		uint8 qHCS;
		sTcrMax* pTcrMax;	// Optional
	} sHcsServingCellInformation;

	typedef struct tCellSelectReselectInfoSIB3_4
	{
		sFullMappingList* pMappingInfo;							// Optional
		sCellSelectReselectInfoSIB3_4CellSelectQualityMeasure cellSelectQualityMeasure;
		sCellSelectReselectInfoSIB3_4ModeSpecificInfo modeSpecificInfo;
		uint8 qHystlS;
		uint8 tReselectionS;
		sHcsServingCellInformation* pHcsServingCellInformation;	// Optional
		int8 maxAllowedUlTxPower;
	} sCellSelectReselectInfoSIB3_4;

	enum eCellBarred
	{
		eCellBarredBarred    = 1, 
		eCellBarredNotBarred = 2	// not used
	};

	typedef struct tCellBarredBarred
	{
		uint32 intraFreqCellReselectionInd;
		uint32 tBarred;
	} sCellBarredBarred;

	typedef struct tCellBarred
	{
		eCellBarred type;
		union
		{
			sCellBarredBarred* pBarred;	/* type = 1 */
		} cb;
	} sCellBarred;

	typedef struct tAccessClassBarredList
	{
		uint32 n;
		uint32 elem[16];
	} sAccessClassBarredList;

	typedef struct tFullCellAccessRestriction
	{
		sCellBarred cellBarred;
		uint32 cellReservedForOperatorUse;
		uint32 cellReservationExtension;
		sAccessClassBarredList* pAccessClassBarredList;	// Optional
	} sFullCellAccessRestriction;

	typedef struct tSysInfoType3
	{
		bool sib4indicator;
		sBitString32 cellIdentity;
		sCellSelectReselectInfoSIB3_4 cellSelectReselectInfo;
		sFullCellAccessRestriction cellAccessRestriction;
		// Not Yet Implemented, TO DO: ASN1T_SysInfoType3_v4b0NonCriticalExtensions* pV4b0NonCriticalExtensions;	// Optional
	} sSysInfoType3;

#ifdef __cplusplus
} // extern "C" {
#endif

#pragma pack(pop)

#endif //  __BCH_L3_SIB3_TYPES_H__22596B1A_F66E_4335_AAAB_474E627F0FDE__

