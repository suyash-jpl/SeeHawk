#ifndef __PCTEL_BCH_L3_0853A7C7_92FF_43d0_B638_5B244885B698__
#define __PCTEL_BCH_L3_0853A7C7_92FF_43d0_B638_5B244885B698__

#include "BCHL3Sib3Types.h"
#include "BCHL3Sib5Types.h"
#include "BCHL3Sib11Types.h"
#include "BCHL3Sib19Types.h"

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

	// Maximum bytes for System Information Block 
#define MAX_MSG_SIZE_BYTES 444			

	// Maximum bytes for Transport Block 
#define MAX_TB_SIZE_BYTES 31			

	// Maximum PRACH System Information Elements 
#define MAX_PRACH_SYS_INFORMATION 16			

	// Maximum SCCPCH System Information Elements 
#define MAX_SCCPCH_SYS_INFORMATION 16			

	// Maximum CTFC Elements 
#define MAX_CTFC 1024			

	// Maximum FACH PCH Information Elements 
#define MAX_FACH_PCH_INFORMATION 8			

	/*
	This enum specifies positions of each tybe of SIB in the bitwise flags:
	For Example: if SIB1 is reported, then the bitwise flag is going to have 
	"1" on second position. The binary representation of a long biwise flag looks like:
	MSB -> 00000000 00000000 00000000 00000010 <- LSB
	Positins go from 0 to 31
	*/
	enum eSysInfoBlockType
	{
		MIB = 0,
		SIB1,
		SIB2,
		SIB3,
		SIB4,
		SIB5,
		SIB6,
		SIB7,
		SIB8,
		SIB9,
		SIB10,
		SIB11,
		SIB12,
		SIB13,
		SIB13_1,
		SIB13_2,
		SIB13_3,
		SIB13_4,
		SIB14,
		SIB15,
		SIB15_1,
		SIB15_2,
		SIB15_3,
		SIB16,
		SIB17,
		SIB15_4,
		SIB18,
		SB1,
		SB2,
		SIB15_5,
		SIB5BIS,
		SIB19
	};

	typedef struct tSIBinfo
	{
		uint16 SFNprime;						// values from 0 to 4094 with step 2
		uint16 MIBsize;							// size of MIB in bytes
		uint8 MIB[MAX_MSG_SIZE_BYTES];
		uint16 SB1size;							// size of SB1 in bytes
		uint8 SB1[MAX_MSG_SIZE_BYTES];
		uint16 SB2size;							// size of SB2 in bytes
		uint8 SB2[MAX_MSG_SIZE_BYTES];
		uint16 SIB1size;						// size of SIB1 in bytes
		uint8 SIB1[MAX_MSG_SIZE_BYTES];
		uint16 SIB2size;						// size of SIB2 in bytes
		uint8 SIB2[MAX_MSG_SIZE_BYTES];
		uint16 SIB3size;						// size of SIB3 in bytes
		uint8 SIB3[MAX_MSG_SIZE_BYTES];
		uint16 SIB4size;						// size of SIB4 in bytes
		uint8 SIB4[MAX_MSG_SIZE_BYTES];
		uint16 SIB5size;						// size of SIB5 in bytes
		uint8 SIB5[MAX_MSG_SIZE_BYTES];
		uint16 SIB6size;						// size of SIB6 in bytes
		uint8 SIB6[MAX_MSG_SIZE_BYTES];
		uint16 SIB7size;						// size of SIB7 in bytes
		uint8 SIB7[MAX_MSG_SIZE_BYTES];
		uint16 SIB8size;						// size of SIB8 in bytes
		uint8 SIB8[MAX_MSG_SIZE_BYTES];
		uint16 SIB9size;						// size of SIB9 in bytes
		uint8 SIB9[MAX_MSG_SIZE_BYTES];
		uint16 SIB10size;						// size of SIB10 in bytes
		uint8 SIB10[MAX_MSG_SIZE_BYTES];
		uint16 SIB11size;						// size of SIB11 in bytes
		uint8 SIB11[MAX_MSG_SIZE_BYTES];
		uint16 SIB12size;						// size of SIB12 in bytes
		uint8 SIB12[MAX_MSG_SIZE_BYTES];
		uint16 SIB13size;						// size of SIB13 in bytes
		uint8 SIB13[MAX_MSG_SIZE_BYTES];
		uint16 SIB13_1size;						// size of SIB13_1 in bytes
		uint8 SIB13_1[MAX_MSG_SIZE_BYTES];
		uint16 SIB13_2size;						// size of SIB13_2 in bytes
		uint8 SIB13_2[MAX_MSG_SIZE_BYTES];
		uint16 SIB13_3size;						// size of SIB13_3 in bytes
		uint8 SIB13_3[MAX_MSG_SIZE_BYTES];
		uint16 SIB13_4size;						// size of SIB13_4 in bytes
		uint8 SIB13_4[MAX_MSG_SIZE_BYTES];
		uint16 SIB14size;						// size of SIB14 in bytes
		uint8 SIB14[MAX_MSG_SIZE_BYTES];
		uint16 SIB15size;						// size of SIB15 in bytes
		uint8 SIB15[MAX_MSG_SIZE_BYTES];
		uint16 SIB15_1size;						// size of SIB15_1 in bytes
		uint8 SIB15_1[MAX_MSG_SIZE_BYTES];
		uint16 SIB15_2size;						// size of SIB15_2 in bytes
		uint8 SIB15_2[MAX_MSG_SIZE_BYTES];
		uint16 SIB15_3size;						// size of SIB15_3 in bytes
		uint8 SIB15_3[MAX_MSG_SIZE_BYTES];
		uint16 SIB15_4size;						// size of SIB15_4 in bytes
		uint8 SIB15_4[MAX_MSG_SIZE_BYTES];
		uint16 SIB15_5size;						// size of SIB15_5 in bytes
		uint8 SIB15_5[MAX_MSG_SIZE_BYTES];
		uint16 SIB16size;						// size of SIB16 in bytes
		uint8 SIB16[MAX_MSG_SIZE_BYTES];
		uint16 SIB17size;						// size of SIB17 in bytes
		uint8 SIB17[MAX_MSG_SIZE_BYTES];
		uint16 SIB18size;						// size of SIB18 in bytes
		uint8 SIB18[MAX_MSG_SIZE_BYTES];
		uint16 SIB19size;						// size of SIB19 in bytes
		uint8 SIB19[MAX_MSG_SIZE_BYTES];
	} sSIBinfo;

	typedef struct tAssembledMessages
	{
		long		 Status;				// Used to report assembler status.
											// Can have some redundant information
		uint32 bwfAssembledMessages;
		uint32 bwfDiscardedMessages;
		sSIBinfo SIBdata;	
	} sAssembledMessages;


	typedef struct tOriginatorSettings
	{
		uint16 ScanningResourceID;	//indicates the phisical device connection (USB virtual comm)
		uint16 ScanList;		  	//indicates a scanning list that use to get BCH L3 message
		uint16 Channel;				//channel that used to get BCH L3 data
		uint16 PilotNumber;			//detected pilot (from 0 to 511)
		uint8  CoPilotID;			//co-pilot ID. It used to show that more the one pilot 
											//can be detected on the same channel (from 0 to 15) 
	} sOriginatorSettings;


	typedef struct tTransportBlock
	{
		sOriginatorSettings origin;			
		uint8 TB[MAX_TB_SIZE_BYTES];// Transport block data
	} sTransportBlock;

	typedef struct tGsmMap
	{
		uint8 MCC1;					// MCC1 digit	
		uint8 MCC2;					// MCC2 digit
		uint8 MCC3;					// MCC3 digit
		uint8 NumMNCs;				// Number of MNC digits reported
		uint8 MNC1;					// MNC1 digit	
		uint8 MNC2;					// MNC2 digit	
		uint8 MNC3;					// MNC3 digit	
	} sGsmMap;

	typedef struct tANSI41
	{
		uint8 p_REV;				// values from 0 to 255
		uint8 min_p_REV;			// values from 0 to 255
		uint16 sid;					// values from 0 to 32767
		uint16 nid;					// values from 0 to 65535
	} sANSI41;

	typedef struct tPredefinedConfigIdentityAndValueTag
	{
		uint8 PredefConfId; // Predefined Config Identity  (0..15)
		uint8 PredefConfVT; // Predefined Config Value Tag  (0..15) 
	} sPredefinedConfigIdentityAndValueTag;

	typedef struct tSIBOccurrenceIdentityAndValueTag
	{
		uint8 sibOccurId; // sib Occur Identity  (0..15)
		uint8 sibOccurVT; // sib Occur Value Tag  (0..15) 
	} sSIBOccurrenceIdentityAndValueTag;

	typedef struct tSibSb_TypeAndTag
	{
		uint16 sysInfoType1;	// PLMN-ValueTag (1..256)
		uint8 sysInfoType2;		// CellValueTag  (1..4)
		uint8 sysInfoType3;		// CellValueTag  (1..4) 
		uint8 sysInfoType4;		// CellValueTag  (1..4)
		uint8 sysInfoType5;		// CellValueTag  (1..4)
		uint8 sysInfoType6;		// CellValueTag  (1..4)
		uint8 sysInfoType7;		// Not used
		uint8 sysInfoType8;		// CellValueTag  (1..4)
		uint8 sysInfoType9;		// Not used
		uint8 sysInfoType10;	// Not used
		uint8 sysInfoType11;	// CellValueTag  (1..4)
		uint8 sysInfoType12;	// CellValueTag  (1..4)
		uint8 sysInfoType13;	// CellValueTag  (1..4)
		uint8 sysInfoType13_1;	// CellValueTag  (1..4)
		uint8 sysInfoType13_2;	// CellValueTag  (1..4)
		uint8 sysInfoType13_3;	// CellValueTag  (1..4)
		uint8 sysInfoType13_4;	// CellValueTag  (1..4)
		uint8 sysInfoType14;	// Not used
		uint8 sysInfoType15;	// CellValueTag  (1..4)
		sPredefinedConfigIdentityAndValueTag sysInfoType16; // Predefined Config Identity And Value Tag
		uint8 sysInfoType17;	// Not used
		uint8 sysInfoTypeSB1;	// CellValueTag  (1..4)
		uint8 sysInfoTypeSB2;	// CellValueTag  (1..4)
		uint8 sysInfoType15_1;	// CellValueTag  (1..4)
		sSIBOccurrenceIdentityAndValueTag sysInfoType15_2; // SIB Occurrence Identity And Value Tag
		sSIBOccurrenceIdentityAndValueTag sysInfoType15_3; // SIB Occurrence Identity And Value Tag
		uint8 sysInfoType15_4;	// CellValueTag  (1..4)
		uint8 sysInfoType18;	// CellValueTag  (1..4)
		uint8 sysInfoType15_5;	// CellValueTag  (1..4)
		uint8 spare3;			// Not used
		uint8 spare2;			// Not used
		uint8 spare1;			// Not used
	} sSibSb_TypeAndTag;

	typedef struct tSib_TypeAndTag
	{
		uint16 sysInfoType1;	// PLMN-ValueTag (1..256)
		uint8 sysInfoType2;		// CellValueTag  (1..4)
		uint8 sysInfoType3;		// CellValueTag  (1..4) 
		uint8 sysInfoType4;		// CellValueTag  (1..4)
		uint8 sysInfoType5;		// CellValueTag  (1..4)
		uint8 sysInfoType6;		// CellValueTag  (1..4)
		uint8 sysInfoType7;		// Not used
		uint8 sysInfoType8;		// CellValueTag  (1..4)
		uint8 sysInfoType9;		// Not used
		uint8 sysInfoType10;	// Not used
		uint8 sysInfoType11;	// CellValueTag  (1..4)
		uint8 sysInfoType12;	// CellValueTag  (1..4)
		uint8 sysInfoType13;	// CellValueTag  (1..4)
		uint8 sysInfoType13_1;	// CellValueTag  (1..4)
		uint8 sysInfoType13_2;	// CellValueTag  (1..4)
		uint8 sysInfoType13_3;	// CellValueTag  (1..4)
		uint8 sysInfoType13_4;	// CellValueTag  (1..4)
		uint8 sysInfoType14;	// Not used
		uint8 sysInfoType15;	// CellValueTag  (1..4)
		sPredefinedConfigIdentityAndValueTag sysInfoType16; // Predefined Config Identity And Value Tag
		uint8 sysInfoType17;	// Not used
		uint8 sysInfoType15_1;	// CellValueTag  (1..4)
		sSIBOccurrenceIdentityAndValueTag sysInfoType15_2; // SIB Occurrence Identity And Value Tag
		sSIBOccurrenceIdentityAndValueTag sysInfoType15_3; // SIB Occurrence Identity And Value Tag
		uint8 sysInfoType15_4;	// CellValueTag  (1..4)
		uint8 sysInfoType18;	// CellValueTag  (1..4)
		uint8 sysInfoType15_5;	// CellValueTag  (1..4)
		uint8 spare5;			// Not used
		uint8 spare4;			// Not used
		uint8 spare3;			// Not used
		uint8 spare2;			// Not used
		uint8 spare1;			// Not used
	} sSib_TypeAndTag;

	enum eSibOFF
	{
		SibOFF_so2 = 0, 
		SibOFF_so4,
		SibOFF_so6,
		SibOFF_so8,
		SibOFF_so10,
		SibOFF_so12,
		SibOFF_so14,
		SibOFF_so16,
		SibOFF_so18,
		SibOFF_so20,
		SibOFF_so22,
		SibOFF_so24,
		SibOFF_so26,
		SibOFF_so28,
		SibOFF_so30,
		SibOFF_so32
	};

	typedef struct tSibOFF_List
	{
		uint8 CountPosOffsets;	// from 1 to 15
		eSibOFF  SibOFF[15];			// sib offsets
	} sSibOFF_List;

	typedef struct tSchedulingInformation
	{
		uint8 isSegCount;		// if "1" -  means segCount is reported
		// if "0" - means segCount is not reported
		uint8 isSib_PosOffsetInfo; // if "1" - sib-PosOffsetInfo reported
		// if "0" - sib-PosOffsetInfo not reported
		uint8 segCount;			// segment count (1..16) default 1
		uint16 sib_RepPeriod;	// this element indicates the repetition period of segments.
		// every 4,8,16,32,64,128,256,512,1024,2048,4096
		uint16 NumReps;			// this element indicates the position of the first segment.
		// values 2,4,6,8,10,12,14,16...4096
		// sib position offset information 
		sSibOFF_List sib_PosOffsetInfo; 
	} sSchedulingInformation;

	typedef struct tSchedulingInformationSIBSb
	{
		uint8 sibSbType;
		sSibSb_TypeAndTag SibSb_TypeAndTag;		// SIB and SB Types and Tags
		sSchedulingInformation scheduling;	
	} sSchedulingInformationSIBSb;

	typedef struct tSchedulingInformationSIB
	{
		uint8 sibType;
		sSib_TypeAndTag Sib_TypeAndTag;			// SIB and SB Types and Tags
		sSchedulingInformation scheduling;	
	} sSchedulingInformationSIB;

	typedef struct tParsedMIB
	{
		uint8 mib_ValueTag;
		uint8 plmn_Type;				// 0 - sGsmMap has valid data
		// 1 - sANSI41 has valid data
		// 2 - both sGsmMap and sANSI41 have valid data	
		// 3 to 255 - not supported
		sGsmMap GsmMap;
		sANSI41 ANSI41;
		uint8 NumSibSbElements;
		sSchedulingInformationSIBSb SibSb_ReferenceList[32];
	} sParsedMIB;

	typedef struct tParsedSB
	{
		uint8 NumSibElements;
		sSchedulingInformationSIB Sib_ReferenceList[32];
	} sParsedSB;

	enum eRATType
	{
		RAT_utra_FDD = 0,
		RAT_utra_TDD,
		RAT_gsm,
		RAT_cdma2000
	};
#define eRATValue enum eRATType

	enum eMappingFunctionType
	{
		MapFunc_linear = 0,
		MapFunc_functionType2,
		MapFunc_functionType3,
		MapFunc_functionType4
	};
#define eMappingFunctionValue enum eMappingFunctionType

	typedef struct tMappingFunctionParameter
	{
		uint8 isMapParameter1;			// "1" - means the the mapParameter1 is reported 
		uint8 isUpperLimit;				// "1" - means the the upperLimit is reported 
		eMappingFunctionValue MappingFunction;
		uint8 mapParameter1;			// values from 0 to 99
		uint8 mapParameter2;			// values from 0 to 99
		uint8 UpperLimit;				// values from 0 to 91
	} sMappingFunctionParameter;

	typedef struct tMapping
	{
		eRATValue RAT;
		uint8 NumMapFuncParams;				// changes from 0 to 1
		sMappingFunctionParameter MapFuncParamList[1]; 
	} sMapping;

	enum eRAT_IdentifierType
	{
		RAT_Identifier_gsm = 0,
		RAT_Identifier_cdma2000
	};
#define eRAT_IdentifierValue enum eRAT_IdentifierType

	typedef struct tRAT_FDD_Info
	{
		uint8		 isS_HCS_RAT;
		eRAT_IdentifierValue rat_Identifier;
		int8                 s_SearchRAT;			// from -32 to 20 with step 2
		int8                 s_HCS_RAT;				// from -105 to 91 with step 2
		int8                 s_Limit_SearchRAT;		// from -32 to 20 with step 2
	} sRAT_FDD_Info; 

	enum eT_CRMaxHystType
	{
		T_CRMaxHyst_notUsed = 0, 
		T_CRMaxHyst_t10,
		T_CRMaxHyst_t20,
		T_CRMaxHyst_t30,
		T_CRMaxHyst_t40,
		T_CRMaxHyst_t50,
		T_CRMaxHyst_t60,
		T_CRMaxHyst_t70
	};
#define eT_CRMaxHystValue enum eT_CRMaxHystType

	typedef struct tN_CR_T_CRMaxHyst
	{
		uint8 n_CR;							// values from 1 to 16 
		eT_CRMaxHystValue t_CRMaxHyst;
	} sN_CR_T_CRMaxHyst;

	enum eT_CRMaxType
	{
		T_CRMax_notused = 0,
		T_CRMax_30,
		T_CRMax_60,
		T_CRMax_120,
		T_CRMax_180,
		T_CRMax_240
	};
#define eT_CRMaxValue enum eT_CRMaxType

	typedef struct tHCS_ServingCellInformation
	{
		uint8 isT_CRMax;					// "1" - means the T_CRMax is reported
		uint8 hcs_PRIO;						// values from 0 to 7  default 0
		uint8 q_HCS;						// values from 0 to 99	default 0
		eT_CRMaxValue T_CRMax;						// "0" - notUsed (N_CR_T_CRMaxHyst is not reported)
		sN_CR_T_CRMaxHyst N_CR_T_CRMaxHyst;
	} sHCS_ServingCellInformation;

	typedef struct tCellSelectReselectInfoSIB_3_4
	{
		uint8 isMappingInfo;				// "1" - Mapping Information is reported
		uint8 isHCS_ServCellInfo;			// "1" - hcs-ServingCellInformation is reported
		uint8 NumMappingInfo;				// up to 16 
		sMapping	  MappingInfo[16];				// OPTIONAL PARAMETER
		uint8 cellSelectQualityMeasure;		// "0" - means that cpich-Ec-N0 should be reported
		// "0" - means that cpich-RSCP should be reported
		// cpich_Ec_N0 related values
		uint8 isQ_HYST_2_S;
		uint8 Q_HYST_2_S;					// values from 0 to 40 with step 2
		// cpich_Ec_N0 related values
		uint8 cpich_RSCP;					// always zero
		uint8 isModeFDDorTDD;				// "0" - means FDD parameters reported
		// "1" - means TDD parameters reported (not supported)
		uint8 is_s_Intrasearch;				// "1" - means s-Intrasearch reported (FDD or TDD)
		uint8 is_s_Intersearch;				// "1" - means s-Intersearch reported (FDD or TDD)
		uint8 is_s_SearchHCS;				// "1" - means s-SearchHCS reported (FDD or TDD)
		uint8 is_FDD_rat_List;				// "1" - means rat-List reported (FDD mode only)
		int8		  s_Intrasearch;				// from -32 to 20 with step 2
		int8		  s_Intersearch;				// from -32 to 20 with step 2
		int8          s_SearchHCS;					// from -105 to 91 with step 2
		uint8 NumRAT_FDD;					// up to 15 elements
		sRAT_FDD_Info rat_FDD_List[15];
		int8		  q_QualMin;					// from -24 to 0 (FDD mode only)
		int8		  q_RxlevMin;					// from -115 to -25 with step 2 (FDD or TDD)
		uint8 Q_HYST_1_S;					// values from 0 to 20 
		uint8 t_Reselection_S;				// values from 0 to 31
		sHCS_ServingCellInformation HCS_ServCellInfo; //OPTIONAL PARAMETER
		int8		  maxAllowedUL_TX_Power;		// values from -50 to 33 
	} sCellSelectReselectInfoSIB_3_4;

	enum eAllowedIndicatorType
	{
		AllowedIndicator_allowed = 0,
		AllowedIndicator_notAllowed
	};
#define eAllowedIndicatorValue enum eAllowedIndicatorType

	enum eT_BarredType
	{
		T_Barred_s10 = 0, 
		T_Barred_s20,
		T_Barred_s40,
		T_Barred_s80,
		T_Barred_s160,
		T_Barred_s320,
		T_Barred_s640,
		T_Barred_s1280
	};
#define eT_BarredValue enum eT_BarredType

	enum eReservedIndicatorType
	{
		ReservedIndicator_reserved = 0,
		ReservedIndicator_notReserved
	};
#define eReservedIndicatorValue enum eReservedIndicatorType


	enum eAccessClassBarredType
	{
		AccessClassBarred_barred = 0,
		AccessClassBarred_notBarred
	};
#define eAccessClassBarredValue enum eAccessClassBarredType

	typedef struct tCellAccessRestriction
	{
		uint8 isAccessClassBarredList;		// "1" - means that AccessClassBarredList is reported
		// "0" - ignore AccessClassBarredList
		uint8 cellBarred;					// "0" - barred (also see intraFreqCellReselectionInd and t_Barred)
		// "1" - not barred (ignore intraFreqCellReselectionInd and t_Barred)
		eAllowedIndicatorValue intraFreqCellReselectionInd;
		eT_BarredValue t_Barred;
		eReservedIndicatorValue cellReservedForOperatorUse;
		eReservedIndicatorValue cellReservationExtension;
		eAccessClassBarredValue	AccessClassBarredList[16];
	} sCellAccessRestriction;

	typedef struct tParsedSIB3
	{
		uint8 sib4indicator;				// "1" - indicates that SIB4 is broadcast in the cell.
		uint32 cellIdentity;					// identifies a cell unambiguously within a PLMN
		sCellSelectReselectInfoSIB_3_4 CellSelReselSIB_3_4;
		sCellAccessRestriction CellAccessRestriction;
	} sParsedSIB3;

	typedef struct tParsedSIB7
	{
		uint8 isSIB6List;
		uint8 isExpirationTimeFactor;
		uint8 modeSpecificInfo;				// "0" - FDD Mode
		// "1" - TDD Mode
		int8		  FDD_ul_Interference;			// from -110 to -70
		uint8 NumSIB5_List_Elements;
		uint8 prach_Information_SIB5_List[16]; // values in the range from 1 to 8
		uint8 NumSIB6_List_Elements;
		uint8 prach_Information_SIB6_List[16]; // values in the range from 1 to 8
		uint8 expirationTimeFactor;			// from 1 to 8	
	} sParsedSIB7;

	typedef struct tCN_CommonGSM_MAP_NAS_SysInfo
	{
		uint16 LAC;
	} sCN_CommonGSM_MAP_NAS_SysInfo;

	enum eCN_DomainIdentity 
	{
		cs_domain = 0,
		ps_domain 
	};

	typedef struct tCN_DomainSysInfo
	{
		eCN_DomainIdentity cn_DomainIdentity;
		uint8 cn_Type;						// "0" - gsm-Map reported
		// "1" - ansi-41 reported
		// these gsm-Map elements are reported in case when cn_Type = 0 and CN_DomainIdentity = cs_domain
		uint8 gsm_Map_CS_T3212;
		uint8 gsm_Map_CS_ATT;
		// these gsm-Map elements are reported in case when cn_Type = 0 and CN_DomainIdentity = ps_domain
		uint8 gsm_Map_PS_RAC;
		uint8 gsm_Map_PS_NMO;	
		// this ansi-41 elements are reported in case when cn_Type = 1
		uint16 ansi41length;				// in bits upto 2048
		uint8 ansi41Block[256];				// has ansi41 data block
		uint8 cn_DRX_CycleLengthCoeff;		// value from 6 to 9	
	} sCN_DomainSysInfo;

	enum eT_300
	{
		T_300_ms100 = 0, T_300_ms200, T_300_ms400, T_300_ms600,
		T_300_ms800,  T_300_ms1000, T_300_ms1200, T_300_ms1400, 
		T_300_ms1600, T_300_ms1800, T_300_ms2000, T_300_ms3000, 
		T_300_ms4000, T_300_ms6000, T_300_ms8000, T_300_spare
	};

	enum eT_304
	{
		T_304_ms100 = 0, T_304_ms200, T_304_ms400,
		T_304_ms1000, T_304_ms2000, T_304_spare3, T_304_spare2, T_304_spare1
	};
	enum eT_305
	{
		T_305_noUpdate, T_305_m5, T_305_m10, T_305_m30,
		T_305_m60, T_305_m120, T_305_m360, T_305_m720
	};
	enum eT_307
	{
		T_307_s5 = 0, T_307_s10, T_307_s15, T_307_s20,
		T_307_s30, T_307_s40, T_307_s50, T_307_spare
	};

	enum eT_308
	{
		T_308_ms40 = 0, T_308_ms80, T_308_ms160, T_308_ms320
	};

	enum eT_310
	{
		T_310_ms40 = 0, T_310_ms80, T_310_ms120, T_310_ms160,
		T_310_ms200, T_310_ms240, T_310_ms280, T_310_ms320
	};

	enum eT_311
	{
		T_311_ms250 = 0, T_311_ms500, T_311_ms750, T_311_ms1000,
		T_311_ms1250, T_311_ms1500, T_311_ms1750, T_311_ms2000
	};
	enum eN_312
	{
		N_312_s1 = 0, N_312_s50, N_312_s100, N_312_s200, N_312_s400,
		N_312_s600, N_312_s800, N_312_s1000
	};
	enum eN_313
	{
		N_313_s1 = 0, N_313_s2, N_313_s4, N_313_s10, N_313_s20,
		N_313_s50, N_313_s100, N_313_s200
	};
	enum eT_314
	{
		T_314_s0 = 0, T_314_s2, T_314_s4, T_314_s6, T_314_s8,
		T_314_s12, T_314_s16, T_314_s20
	};
	enum eT_315
	{
		T_315_s0 = 0, T_315_s10, T_315_s30, T_315_s60, T_315_s180,
		T_315_s600, T_315_s1200, T_315_s1800
	};
	enum eT_316
	{
		T_316_s0 = 0, T_316_s10, T_316_s20, T_316_s30, T_316_s40,
		T_316_s50, T_316_s_inf, T_316_spare
	};

	enum eT_317
	{
		T_317_s0 = 0, T_317_s10, T_317_s30, T_317_s60, T_317_s180,
		T_317_s600, T_317_s1200, T_317_s1800
	};

	enum eN312ext
	{
		N312ext_s2 = 0, N312ext_s4, N312ext_s10, N312ext_s20
	};

	typedef struct tUE_ConnTimersAndConstants
	{
		uint8 isT301;							// "1" - means T301 is reported
		uint8 isN301;							// "1" - means N301 is reported	
		uint8 isT302;							// "1" - means T302 is reported
		uint8 isN302;							// "1" - means N302 is reported	
		uint8 isT304;							// "1" - means T304 is reported	
		uint8 isN304;							// "1" - means N304 is reported	
		uint8 isT305;							// "1" - means T305 is reported	
		uint8 isT307;							// "1" - means T307 is reported	
		uint8 isT308;							// "1" - means T308 is reported	
		uint8 isT309;							// "1" - means T309 is reported	
		uint8 isT310;							// "1" - means T310 is reported	
		uint8 isN310;							// "1" - means N310 is reported	
		uint8 isT311;							// "1" - means T311 is reported	
		uint8 isT312;							// "1" - means T312 is reported	
		uint8 isN312;							// "1" - means N312 is reported	
		uint8 isT313;							// "1" - means T313 is reported	
		uint8 isN313;							// "1" - means N313 is reported	
		uint8 isT314;							// "1" - means T314 is reported	
		uint8 isT315;							// "1" - means T315 is reported	
		uint8 isN315;							// "1" - means N315 is reported	
		uint8 isT316;							// "1" - means T316 is reported	
		uint8 isT317;							// "1" - means T317 is reported	

		eT_300 T301;									// DEFAULT ms2000
		uint8 N301;								// values 0 to 7, DEFAULT 2
		eT_300 T302;									// DEFAULT ms4000
		uint8 N302;								// values 0 to 7, DEFAULT 3
		eT_304 T304;									// DEFAULT ms2000
		uint8 N304;								// values 0 to 7, DEFAULT 2
		eT_305 T305;									// DEFAULT m30
		eT_307 T307;									// DEFAULT s30
		eT_308 T308;									// DEFAULT ms160
		uint8 T309;								// values 1 to 8, DEFAULT 5
		eT_310 T310;									// DEFAULT ms160
		uint8 N310;								// values 0 to 7, DEFAULT 4
		eT_311 T311;									// DEFAULT ms2000
		uint8 T312;								// values 0 to 15, DEFAULT 1
		eN_312 N312;									// DEFAULT s1
		uint8 T313;								// values 0 to 15, DEFAULT 3
		eN_313 N313;									// DEFAULT s20
		eT_314 T314;									// DEFAULT s12
		eT_315 T315;									// DEFAULT s180
		eN_312 N315;									// DEFAULT s1
		eT_316 T316;									// DEFAULT s30
		eT_317 T317;									// DEFAULT s180
	} sUE_ConnTimersAndConstants;

	typedef struct tUE_IdleTimersAndConstants
	{
		eT_300 T300;			
		uint8 N300;								// values 0 to 7
		uint8 T312;								// values 0 to 15
		eN_312 N312;			 
	} sUE_IdleTimersAndConstants;

	typedef struct tUE_ConnTimersAndConstants_v3a0ext
	{
		uint8 isN312;							// "1" - means N312 is reported	
		uint8 isN315;							// "1" - means N315 is reported	
		eN312ext N312;			
		eN312ext N315;			
	} sUE_ConnTimersAndConstants_v3a0ext;

	typedef struct tUE_IdleTimersAndConstants_v3a0ext
	{
		uint8 isN312;							// "1" - means N312 is reported	
		eN312ext N312;				
	} sUE_IdleTimersAndConstants_v3a0ext;

	typedef struct tSysInfoType1_v3a0ext
	{
		sUE_ConnTimersAndConstants_v3a0ext ueConnTimersExt;
		sUE_IdleTimersAndConstants_v3a0ext ueIdleTimersExt;	
	} sSysInfoType1_v3a0ext;

	typedef struct tParsedSIB1
	{
		uint8 isUE_ConnTimersAndConstants;		// "1" - means UE_ConnTimersAndConstants reported
		uint8 isUE_IdleTimersAndConstants;		// "1" - means UE_IdleTimersAndConstants reported
		uint8 isV3a0NonCriticalExtensions;		// "1" - means V3a0NonCriticalExtensions reported
		sCN_CommonGSM_MAP_NAS_SysInfo CN_CommonGSM_MAP_NAS_SysInfo; 
		uint8 NumCNDomains;						// total number of the CN domains reported (up to 4)
		sCN_DomainSysInfo cn_DomainSysInfoList[4];		// descrip[tion of each domain
		sUE_ConnTimersAndConstants ue_ConnTimersAndConstants; // connection timers
		sUE_IdleTimersAndConstants  ue_IdleTimersAndConstants;// idle timers
		sSysInfoType1_v3a0ext sysInfoType1_v3a0ext;		// extension block
	} sParsedSIB1;

	enum eAvailableSFType
	{
		AvailSF_sfpr32 = 0, AvailSF_sfpr64, AvailSF_sfpr128, AvailSF_sfpr256
	};
#define eAvailableSFValue enum eAvailableSFType

	enum ePuncturingLimitType
	{
		PuncLim_pl0_40 = 0, PuncLim_pl0_44, PuncLim_pl0_48, PuncLim_pl0_52, PuncLim_pl0_56,
		PuncLim_pl0_60, PuncLim_pl0_64, PuncLim_pl0_68, PuncLim_pl0_72, PuncLim_pl0_76,
		PuncLim_pl0_80, PuncLim_pl0_84, PuncLim_pl0_88, PuncLim_pl0_92, PuncLim_pl0_96,
		PuncLim_pl1
	};
#define ePuncturingLimitValue enum ePuncturingLimitType

	typedef struct tPrach_RACH_Info
	{
		uint8 modeSpecificInfo;					// 0 - fdd mode; 1 - tdd mode (NOT SUPPORTED)
		uint16 FDD_availableSignatures;			// availableSignatures-signature – 15 (MSB)
		//	…
		// availableSignatures-signature – 0  (LSB)
		eAvailableSFValue FDD_availableSF;
		uint8 FDD_preambleScramblingCodeWordNumber; // value from 0 to 15
		ePuncturingLimitValue FDD_puncturingLimit;
		uint16 FDD_availableSubChannelNumbers;	// availableSubChannelNumbers- subCh11 (bit 11)
		// …
		// availableSubChannelNumbers- subCh0  (bit 0)

	} sPrach_RACH_Info;

	typedef struct tExplicitList
	{
		uint8 isLogChOfRb;
		uint8 rb_Identity;					// value from 1 to 32
		uint8 logChOfRb;					// value from 0 to 1
	} sExplicitList;

	enum eTransmissionTimeIntervalType
	{
		TTI_tti10 = 0, TTI_tti20, TTI_tti40, TTI_tti80
	};
#define eTransmissionTimeIntervalValue enum eTransmissionTimeIntervalType

	// tti is reported for dedicatedTransChTFS and commonTransChTFS rach transport format. 
	// This structure has a little bit different behaviour for these formats.
	// Value limits and meanings reflect different bihaviour 
	typedef struct tTti
	{
		uint8 rlc_Size;						// For dedicatedTransChTFS
		// "0" - bitMode (sizeType1 or sizeType2 or sizeType3 or sizeType4)
		// "1" - octetModeType1 (sizeType1 or sizeType2 or sizeType3)
		// For commonTransChTFS
		// "0" - FDD Mode (sizeType1 or sizeType2 or sizeType3)
		// "1" - TDD Mode (NOT SUPPORTED)
		uint8 sizeType;						// "0" - sizeType1
		// "1" - sizeType2
		// "2" - sizeType3
		// "3" - sizeType4
		uint16 sizeTypeValue;				// below are limits for value depending on sizeType
		//--------------------------------------
		// sizeType1
		// For dedicatedTransChTFS
		// value from 0 to 127 (bitMode Mode)
		// value from 0 to 31 (octetModeType1 Mode)
		// For commonTransChTFS
		// value from 48 to 304 (FDD Mode)
		//--------------------------------------
		// sizeType2
		// For dedicatedTransChTFS
		// value from 128 to 255 (bitMode Mode)
		// value from 272 to 1032 (octetModeType1 Mode)
		// For commonTransChTFS
		// value from 312 to 1320 (FDD Mode)
		//--------------------------------------
		// sizeType3
		// For dedicatedTransChTFS
		// value from 256 to 1023 (bitMode Mode)
		// value from 1040 to 5000 (octetModeType1 Mode)
		// For commonTransChTFS
		// value from 1384 to 4968 (FDD Mode)
		//--------------------------------------
		// sizeType4
		// For dedicatedTransChTFS
		// value from 1024 to 5055 (bitMode Mode)
		uint8 NumTbSizeElements;
		uint16 numberOfTbSizeList[32];		// values from 0 to 512
		eTransmissionTimeIntervalValue transmissionTimeInterval[32]; // used only if tti is dynamic
		uint8 logicalChannelList;			// "0" - allSizes
		// "1" - configured
		// "2" - explicitList (See the explicitList parameter)
		uint8 NumExplicitListElements;
		sExplicitList explicitList[15];
	} sTti;

	enum eConvolutionalType
	{
		Convolutional_half = 0, Convolutional_third
	};
#define eConvolutionalValue enum eConvolutionalType

	enum eCRCSizeType
	{
		CRCSize0 = 0, CRCSize8, CRCSize12, CRCSize16, CRCSize24
	};
#define eCRCSizeValue enum eCRCSizeType

	typedef struct tSemistaticTF_Information
	{
		uint8 channelCodingType;			// "0" - noCoding 
		// "1" - convolutional (See convolutional value)
		// "3" - turbo
		eConvolutionalValue convolutional;
		uint16 rateMatchingAttribute;		// value from 1 to 256
		eCRCSizeValue crcSize;	
	} sSemistaticTF_Information;

	typedef struct tDedicatedTransChTFS
	{
		uint8 ttiType;						// "0" - tti type is "tti10"  
		// "1" - tti type is "tti20"
		// "2" - tti type is "tti40"
		// "3" - tti type is "tti80"
		// "4" - dynamic 
		uint8 NumTtiElements;	
		sTti tti[32];			
		sSemistaticTF_Information semistaticTF_Info;
	} sDedicatedTransChTFS;

	typedef struct tCommonTransChTFS
	{
		uint8 ttiType;						// "0" - tti type is "tti10"  
		// "1" - tti type is "tti20"
		// "2" - tti type is "tti40"
		// "3" - tti type is "tti80"
		// "4" - dynamic 
		uint8 NumTtiElements;
		sTti tti[32];			
		sSemistaticTF_Information semistaticTF_Info;
	} sCommonTransChTFS;

	typedef struct tSignalledGainFactors
	{
		uint8 isReferenceTFC_ID;			// "1" - means referenceTFC-ID is reported 
		uint8 modeSpecificInfo;				// "0" - FDD mode
													// "1" - TDD mode (NOT SUPPORTED)
		uint8 FDD_gainFactorBetaC;			// value from 0 to 15
		uint8 gainFactorBetaD;				// value from 0 to 15
		uint8 referenceTFC_ID;				// value from 0 to 3
	} sSignalledGainFactors;

	typedef struct tPowerOffsetInformation
	{
		uint8 isPowerOffsetPp_m;			// "1" - means PowerOffsetPp_m is reported 
		uint8 gainFactorInformation;		// "0" - signalledGainFactors
		// "1" - computedGainFactors
		sSignalledGainFactors signalledGainFactors;
		uint8 computedGainFactors;			// value from 0 to 3
		int8		  powerOffsetPp_m;				// value from -5 to 10 
	} sPowerOffsetInformation;

	typedef struct tCTFC
	{
		uint8 isPowerOffsetInformation;		// "1" - means PowerOffsetInformation is reported 
		uint32  ctfcValue;					// value from 0 to 16777215
		sPowerOffsetInformation PowerOffsetInformation;
	} sCTFC;

	typedef struct tTFCSReconfAdd
	{
		uint8 ctfcSize;						// "0" - ctfc2Bit
		// "1" - ctfc4Bit
		// "2" - ctfc6Bit
		// "3" - ctfc8Bit
		// "4" - ctfc12Bit
		// "5" - ctfc16Bit
		// "6" - ctfc24Bit
		uint16 NumCTFCelements;				// maximum of 1024 element
		sCTFC	*ctfc;
	} sTFCSReconfAdd;

	typedef struct tTFCSRemovalList
	{
		uint8 NumTFCI;
		uint16 tfci[1024];					// value from 0 to 1023
	} sTFCSRemovalList;

	typedef struct tReplacement
	{
		sTFCSRemovalList tfcsRemoval; 
		sTFCSReconfAdd tfcsAdd;
	} sReplacement;

	typedef struct tExplicitTFCSConfiguration
	{
		uint8 SignallingType;				// "0" - complete
		// "1" - addition
		// "2" - removal
		// "3" - replacement
		sTFCSReconfAdd	complete;
		sTFCSReconfAdd	addition;
		sTFCSRemovalList removal;
		sReplacement	replacement;
	} sExplicitTFCSConfiguration;

	enum eSplitType
	{
		SplitType_hardSplit = 0, SplitType_logicalSplit
	};

#define eSplitTypeValue enum eSplitType

	typedef struct tTfciRange
	{
		uint16 maxTFCIField2Value;			// value from 1 to 1023
		uint8 tfcsInfoForDSCH;				// "0" - ctfc2bit
		// "1" - ctfc4bit
		// "2" - ctfc6bit
		// "3" - ctfc8bit
		// "4" - ctfc12bit
		// "5" - ctfc16bit
		// "6" - ctfc24bit
		uint32 ctfc;							// value from 0 to 16777215			
	} sTfciRange;

	typedef struct tTfciField2Info
	{
		uint8 TypeInfo;						// "0" - means tfciRange is reported
		// "1" - means explicitConfig is reported
		uint16 NumTfciRange;
		sTfciRange tfciRange[256];		
		sExplicitTFCSConfiguration explicitConfig;
	} sTfciField2Info;

	typedef struct tSplitTFCISignalling
	{
		uint8 isSplitType;					// "1" - means splitType is reported 
		uint8 isTfciField2Length;			// "1" - means tfciField2Length is reported 
		uint8 isTfciField1Info;				// "1" - means tfciField1Info is reported 
		uint8 isTfciField2Info;				// "1" - means tfciField2Info is reported 
		eSplitTypeValue splitType;
		uint8 tfciField2Length;				// value from 1 to 10
		sExplicitTFCSConfiguration tfciField1Info;
		sTfciField2Info tfciField2Info; 
	} sSplitTFCISignalling;

	typedef struct tTFCS
	{
		uint8 TFCStype;						// "0" - means normalTFCI-Signalling is reported
		// "1" - means splitTFCISignalling is reported	
		sExplicitTFCSConfiguration normalTFCISignalling;
		sSplitTFCISignalling  splitTFCISignalling;
	} sTFCS;

	typedef struct tAccessServiceClassFDD
	{
		uint8 isAccessServiceClass;			// "1" - means below data is reported
		uint8 availableSignatureStartIndex;	// value from 0 to 15
		uint8 availableSignatureEndIndex;	// value from 0 to 15
		uint8 assignedSubChannelNumber_b3;	// value from 0 to 1
		uint8 assignedSubChannelNumber_b2;	// value from 0 to 1
		uint8 assignedSubChannelNumber_b1;	// value from 0 to 1
		uint8 assignedSubChannelNumber_b0;	// value from 0 to 1
	} sAccessServiceClassFDD;

	typedef struct tPrachPartitioning
	{
		uint8 modeSpecificInfo;				// "0" - FDD mode
		// "0" - TDD mode (NOT SUPPORTED)	
		uint8 NumAccessServiceClassFDD;
		sAccessServiceClassFDD accessServiceClassFDD[8];
	} sPrachPartitioning;

	enum ePersistenceScalingFactor
	{
		PSF0_9 = 0, PSF0_8, PSF0_7, PSF0_6,
		PSF0_5, PSF0_4, PSF0_3, PSF0_2
	};

	typedef struct tPrachPowerOffset
	{
		uint8 powerRampStep;				//value from 1 to 8
		uint8 preambleRetransMax;			//value from 1 to 64
	} sPrachPowerOffset; 

	typedef struct tRachTransmissionParameters
	{
		uint8 mmax;							//value from 1 to 32
		uint8 nb01Min;						//value from 0 to 50
		uint8 nb01Max;						//value from 0 to 50
	} sRachTransmissionParameters; 

	enum eAichTransmissionTimingType
	{
		ATT_e0 = 0, ATT_e1
	};
#define eAichTransmissionTimingValue enum eAichTransmissionTimingType

	typedef struct tAichInfo
	{
		uint8 channelisationCode256;		//value from 0 to 255
		uint8 sttd_Indicator;				//value from 0 to 1
		eAichTransmissionTimingValue aichTransmissionTiming;
	} sAichInfo;

	typedef struct tPRACHSysInfoFDD
	{
		uint8 isPrimaryCPICH_TX_Power;		// "1" - means primaryCPICH_TX_Power reported
		uint8 isConstantValue;				// "1" - means constantValue reported
		uint8 isPrachPowerOffset;			// "1" - means prachPowerOffset reported	
		uint8 isRachTransmissionParameters; // "1" - means rachTransParam reported
		uint8 isAichInfo;					// "1" - means aichInfo reported
		int8		  primaryCPICH_TX_Power;		// value from -10 to 50		
		int8		  constantValue;				// value from -35 to -10		
		sPrachPowerOffset prachPowerOffset;
		sRachTransmissionParameters rachTransParam;
		sAichInfo aichInfo;	
	} sPRACHSysInfoFDD;

	typedef struct tRach_TransportFormatSet
	{
		uint8 TransportFormatType;			// "0" - means dedicatedTransChTFS is reported
		// "1" - means commonTransChTFS is reported
		sDedicatedTransChTFS dedicatedTransChTFS;	
		sCommonTransChTFS commonTransChTFS;
	} sRach_TransportFormatSet;

	typedef struct tPRACH_SystemInformationList
	{
		uint8 isRatch_TransportFormatSet;	// "1" - means Ratch_TransportFormatSet reported
		uint8 isRach_TFCS;					// "1" - means Rach_TFCS reported
		uint8 isPrach_Partitioning;			// "1" - means Prach_Partitioning reported
		uint8 isPersistenceScalingFactorList;	// "1" - means PersistenceScalingFactorList reported
		uint8 isAc_To_ASC_MappingTable;		// "1" - means Ac_To_ASC_MappingTable reported
		sPrach_RACH_Info prach_RACH_Info;
		uint8 transportChannelIdentity;		// value from 1 to 32
		sRach_TransportFormatSet rach_TransportFormatSet;
		sTFCS rachTFCS;
		sPrachPartitioning	prachPartitioning;
		uint8 NumPSF;						// number of persistence Scaling Factors
		ePersistenceScalingFactor persistenceScalingFactor[6];	
		uint8 NumAcToASCMappingTable;		// number of AcToASCMappingTable
		uint8 acToASCMappingTable[7];		// value from 0 to 7
		uint8 modeSpecificInfo;				// "0" - FDD mode (fdd reported)	
		// "1" - TDD mode (NOT SUPPORTED)
		sPRACHSysInfoFDD fdd;
	} sPRACH_SystemInformationList;

	enum eDummy1Type
	{
		D1_mayBeUsed = 0, shallNotBeUsed
	};
#define eDummy1Value enum eDummy1Type

	typedef struct tDummy2
	{
		uint8 isSecondaryDL_SC;				// "1" - means secondaryDL_SC reported	
		uint8 secondaryDL_SC;				// value from 1 to 15
		uint8 channelisationCode;			// value from 0 to 255	
	} sDummy2;

	enum ePositionType
	{
		Pos_fixed = 0, Pos_flexible
	};
#define ePositionValue enum ePositionType


	typedef struct tSecondaryCCPCHInfoFDD
	{
		uint8 isDummy2;						// "1" - means dummy2 reported	
		uint8 isSecondaryScramblingCode;	// "1" - means secondaryScramblingCode reported	
		uint8 isTimingOffset;				// "1" - means timingOffset reported	
		eDummy1Value dummy1;
		sDummy2		 dummy2;
		uint8 secondarySC;					// value from 0 to 255
		uint8 sttd_Indicator;				// value from 0 to 1
		uint8 sf_AndCodeNumberType;			// "0" - sf4
		// "1" - sf8
		// "2" - sf16
		// "3" - sf32
		// "4" - sf64
		// "5" - sf128
		// "6" - sf256
		uint8 sf_AndCodeNumber;
		uint8 pilotSymbolExistence;			// value from 0 to 1
		uint8 tfciExistence;				// value from 0 to 1
		ePositionValue pos;
		uint16 timingOffset;				// value from 0 to 38144 (DEFAULT 0)
	} sSecondaryCCPCHInfoFDD;

	typedef struct tFachPCHInformation
	{
		sRach_TransportFormatSet TransportFormatSet;
		uint8 transportChId;				// value from 1 to 32
		uint8 ctchIndicator;				// value from 0 to 1	
	} sFachPCHInformation;

	enum ePiCountPerFrameType
	{
		PCPF_e18 = 0, PCPF_e36, PCPF_e72, PCPF_e144
	};
#define ePiCountPerFrameValue enum ePiCountPerFrameType

	typedef struct tPichInfo
	{
		uint8 modeSpecificInfo;				// "0" - FDD mode	
		// "1" - TDD mode (NOT SUPPORTED)
		uint8 FDD_channelisationCode256;	// value from 0 to 255
		ePiCountPerFrameValue FDD_piCountPerFrame;
		uint8 FDD_sttdIndicator;			// value from 0 to 1

	} sPichInfo;

	typedef struct tSCCPCH_SystemInformation
	{
		uint8 isTfcs;						// "1" - means tfcs reported
		uint8 isFachPCHInfo;				// "1" - means fachPCHInfo reported
		uint8 isPichInfo;					// "1" - means pichInfo reported
		uint8 modeSpecificInfo;				// "0" - FDD mode	
													// "1" - TDD mode (NOT SUPPORTED)

		sSecondaryCCPCHInfoFDD FDD_secondaryCCPCHInfo;
		sTFCS tfcs;
		uint8 NumFachPCHInfo;				// maximum of 8 sFachPCHInformation	IE
		sFachPCHInformation	*fachPCHInfo;
		sPichInfo pichInfo;						
	} sSCCPCH_SystemInformation;

	typedef struct tCBS_DRX_Level1Information
	{
		uint16 ctchAllocationPeriod;		// value from 1 to 256
		uint8  cbsFrameOffset;				// value from 0 to 255
	} sCBS_DRX_Level1Information;

	enum eRFBandIndicatorType
	{
		RFBandInd_fdd2100,
		RFBandInd_fdd1900,
		RFBandInd_fdd1800, 
		RFBandInd_bandVI, 
		RFBandInd_bandIV,
		RFBandInd_bandV,
		RFBandInd_bandVII,
		RFBandInd_extension
	};
#define eRFBandIndicatorValue enum eRFBandIndicatorType

	typedef struct tSysInfoType5v4b0ext
	{
		uint8 is_pNBSCH_Allocation_r4;		// "1" - only for TDD mode (NOT SUPPORTED)
		uint8 isOpenLoopPowerControl_IPDL_TDD; // "1" - only for TDD mode (NOT SUPPORTED)
		uint8 isPrachSysInfoListLCR_r4;		// "1" - only for TDD mode (NOT SUPPORTED)
		uint8 isTDD128SpecificInfo;			// "1" - only for TDD mode (NOT SUPPORTED)
		uint8 isRFBandIndicator;			// "1" - means RFBandIndicator reported
		eRFBandIndicatorValue RFBandIndicator;
	} sSysInfoType5v4b0ext;

	typedef struct tV4b0NonCriticalExt
	{
		uint8 isSysInfoType5v4b0ext;		// "1" - means sysInfoType5v4b0ext reported
		uint8 isV590NonCriticalExtensions;  // this extension is NOT SUPPORTED 
		sSysInfoType5v4b0ext sysInfoType5v4b0ext;	
	} sV4b0NonCriticalExt;

	typedef struct tParsedSIB5
	{
		uint8 isPrimaryCCPCH_Info;			// "1" - means primaryCCPCH-Info reported
		uint8 isCbs_RX_Level1Information;	// "1" - means cbs-DRX-Level1Information reported
		uint8 isV4b0NonCriticalExt;			// "1" - means v4b0NonCriticalExt reported	
		uint8 sib6indicator;				// values from 0 to 1
		int8  pich_PowerOffset;				// values from -10 to 5
		uint8 modeSpecificInfo;				// "0" - fdd; "1" - tdd (NOT SUPPORTED)
		int8  FDD_aich_PowerOffset;			// values from -22 to 5
		uint8 primaryCCPCH_Info;			// "0" - fdd; "1" - tdd (NOT SUPPORTED)	
		uint8 FDD_tx_DiversityIndicator;
		uint8 NumPRACHSystemInfoElements;	// number goes up to 16
		sPRACH_SystemInformationList *prach_SysInfoList; 	
		uint8 NumSCCPCHSystemInfoElements;	// number goes up to 16
		sSCCPCH_SystemInformation *sccpch_SysInfoList;
		sCBS_DRX_Level1Information cbsDRXLevel1Information;
		sV4b0NonCriticalExt v4b0NonCriticalExt;
	} sParsedSIB5;

	typedef sParsedSIB5 sParsedSIB5bis;

	typedef struct tFachMeasOccasionInfo
	{
		uint8 isFACHmeasOccasionCoeff;		// "1" - means fACHmeasOccasionCoeff reported
		uint8 isInterRATmeasInd;			// "1" - means InterRATmeasInd reported
		uint8 fACHmeasOccasionCoeff;		// value from 1 to 12
		uint8 interFreqFDDmeasInd;			// value from 0 to 1
		uint8 interFreqTDDmeasInd;			// value from 0 to 1
		uint8 NumInterRATmeasInd;			// Number of ratType elements
		eRAT_IdentifierValue ratType[15];
	} sFachMeasOccasionInfo;

	typedef struct tRemovedIntraFreqCellList
	{
		uint8 removedIntraFreqCellListType;	// "0" - removeAllIntraFreqCells
		// "1" - means removeSomeIntraFreqCells reported
		// "2" - removeNoIntraFreqCells
		uint8 NumRemoveSomeIntraFreqCells;
		uint8 removeSomeIntraFreqCells[32];
	} sRemovedIntraFreqCellList;

	enum eTempOffset1Type
	{
		TO1_to3 = 0, TO1_to6, TO1_to9, TO1_to12, TO1_to15,
		TO1_to18, TO1_to21, TO1_infinite
	};
#define eTempOffset1Value enum eTempOffset1Type

	enum eTempOffset2Type
	{
		TO2_to2, TO2_to3, TO2_to4, TO2_to6, TO2_to8,
		TO2_to10, TO2_to12, TO2_infinite
	};

#define eTempOffset2Value enum eTempOffset2Type

	typedef struct tHcsNeighbCellInfoRSCP
	{
		uint8 isHCS_PRIO;					// "1" - means hcsPRIO reported
		uint8 isQ_HCS;						// "1" - means q_HCS reported
		uint8 HCS_PRIO;						// value from 0 to 7 (default 0)
		uint8 q_HCS;						// value from 0 to 99 (default 0)
		uint8 hcsCellReselInfo_penaltyTime;	// "0" - notUsed
		// "1" - pt10 (see tempOffset1 value)
		// "2" - pt20 (see tempOffset1 value)
		// "3" - pt30 (see tempOffset1 value)
		// "4" - pt40 (see tempOffset1 value)
		// "5" - pt50 (see tempOffset1 value)
		// "6" - pt60 (see tempOffset1 value)
		eTempOffset1Value tempOffset1;
	} sHcsNeighbCellInfoRSCP;

	typedef struct tHcsNeighbCellInfoECN0
	{
		uint8 isHCS_PRIO;					// "1" - means hcsPRIO reported
		uint8 isQ_HCS;						// "1" - means q_HCS reported
		uint8 HCS_PRIO;						// value from 0 to 7 (default 0)
		uint8 q_HCS;						// value from 0 to 99 (default 0)
		uint8 hcsCellReselInfo_penaltyTime;	// "0" - notUsed
		// "1" - pt10 (see tempOffset1 and tempOffset2 values)
		// "2" - pt20 (see tempOffset1 and tempOffset2 values)
		// "3" - pt30 (see tempOffset1 and tempOffset2 values)
		// "4" - pt40 (see tempOffset1 and tempOffset2 values)
		// "5" - pt50 (see tempOffset1 and tempOffset2 values)
		// "6" - pt60 (see tempOffset1 and tempOffset2 values)
		eTempOffset1Value tempOffset1;
		eTempOffset2Value tempOffset2;
	} sHcsNeighbCellInfoECN0;

	typedef struct tCellSelReselInfo
	{
		uint8 isQ_OffsetS_N;				// "1" - means q_OffsetS_N reported
		uint8 isQ_Offset1S_N;				// "1" - means q_Offset1S_N reported
		uint8 isQ_Offset2S_N;				// "1" - means q_Offset2S_N reported
		uint8 isMaxAllowedUL_TXPow;		    // "1" - means maxAllowedUL_TXPow reported
		uint8 isHcsNeighbCellInfoRSCP;		// "1" - means hcsNeighbCellInfoRSCP reported
		uint8 isHcsNeighbCellInfoECN0;		// "1" - means hcsNeighbCellInfoECN0 reported
		int8		  q_OffsetS_N;				    // value from -50 to 50
		int8		  q_Offset1S_N;				    // value from -50 to 50
		int8		  q_Offset2S_N;				    // value from -50 to 50
		int8		  maxAllowedUL_TXPow;			// value from -50 to 33
		sHcsNeighbCellInfoRSCP hcsNeighbCellInfoRSCP;
		sHcsNeighbCellInfoECN0 hcsNeighbCellInfoECN0;
		uint8 modeSpecificInfo;				// "0" - FDD mode
		// "1" - TDD mode (NOT SUPPORTED)
		// "2" - GSM
		uint8 isFDD_q_QualMin;				// "1" - means FDD_q_QualMin reported
		uint8 isFDD_q_RxlevMin;				// "1" - means FDD_q_RxlevMin reported
		int8		  FDD_q_QualMin;				// value from -24 to 0
		int8		  FDD_q_RxlevMin;				// value from -115 to -25
		uint8 isGSM_q_RxlevMin;				// "1" - means GSM_q_RxlevMin reported
		int8		  GSM_q_RxlevMin;				// value from -115 to -25
	} sCellSelReselInfo;

	typedef struct tCellInfoSI
	{
		uint8 isCellIndividOffset;			// "1" - means cellIndividOffset reported
		uint8 isRefTimeDiffToCell;			// "1" - means refTimeDiffToCell reported
		uint8 isCellSelReselInfo;			// "1" - means cellSelReselInfo reported
		float cellIndividualOffset;					// value from -10 to 10 (DEFAULT 0) step 0.5
		uint8 refTimeDiffToCell;			// "0" - accuracy40
		// "1" - Accuracy256
		// "2" - accuracy2560
		uint16 accuracy;					// value from 0 to 38400
		uint8  modeSpecificInfo;			// "0" - FDD mode
		// "1" - TDD mode (NOT SUPPORTED)
		uint8  isFDD_PrimCPICHinfo;			// "1" - means FDD_PrimCPICHinfo reported
		uint8  isFDD_primCPICH_TXPower;		// "1" - means FDD_primCPICH_TXPower reported
		uint16 FDD_PrimCPICHinfo;			// (primaryScramblingCode) values from 0 to 511 
		int8		   FDD_primCPICH_TXPower;		// value from -10 to 50
		uint8  readSFNIndicator;			// value from 0 to 1
		uint8  txDiversityIndicator;		// value from 0 to 1
		sCellSelReselInfo cellSelReselInfo; 	

	} sCellInfoSI;

	typedef struct tNewIntraFreqCellList
	{
		uint8 isIntraFreqCellID;			// "1" - means intraFreqCellID reported				
		uint8 intraFreqCellID;				// value from 0 to 31
		sCellInfoSI cellInfo;
	} sNewIntraFreqCellList;

	typedef struct tIntraFreqCellInfoSI
	{
		uint8 isRemovedIntraFreqCellList;	// "1" - means removedIntraFreqCellList reported
		sRemovedIntraFreqCellList removedIntraFreqCellList;
		uint8 NumNewIntraFreqCell;
		sNewIntraFreqCellList newIntraFreqCellList[32];
	} sIntraFreqCellInfoSI;

	enum eFilterCoeffType
	{
		FiltCoeff_fc0 = 0, FiltCoeff_fc1, FiltCoeff_fc2, FiltCoeff_fc3, 
		FiltCoeff_fc4, FiltCoeff_fc5, FiltCoeff_fc6, FiltCoeff_fc7,
		FiltCoeff_fc8, FiltCoeff_fc9, FiltCoeff_fc11, FiltCoeff_fc13,
		FiltCoeff_fc15, FiltCoeff_fc17, FiltCoeff_fc19, FiltCoeff_spare1
	};

#define eFilterCoeffValue enum eFilterCoeffType

	enum eIntraFreqMeasQuantityFDDType
	{
		IFMQFDD_cpichEcN0 = 0, IFMQFDD_cpichRSCP, IFMQFDD_pathloss, IFMQFDD_dummy
	};
#define eIntraFreqMeasQuantityFDDValue enum eIntraFreqMeasQuantityFDDType

	typedef struct tIntraFreqMeasQuantity
	{
		uint8 isFilterCoeff;				// "1" - means filterCoeff reported
		eFilterCoeffValue filterCoeff;
		uint8 modeSpecificInfo;				// "0" - FDD mode
		// "1" - TDD mode
		eIntraFreqMeasQuantityFDDValue intraFreqMeasQuantityFDD;
	} sIntraFreqMeasQuantity;

	enum eSFN_OTDType
	{
		SFN_OTD_noReport = 0, SFN_OTD_type1, SFN_OTD_type2
	};
#define eSFN_OTDValue enum eSFN_OTDType

	enum eIntraFreqRepQuantityRACHFDDType
	{
		IFRQRACHFDD_cpichEcN0 = 0, IFRQRACHFDD_cpichRSCP, 
		IFRQRACHFDD_pathloss, IFRQRACHFDD_noReport
	};
#define eIntraFreqRepQuantityRACHFDDValue enum eIntraFreqRepQuantityRACHFDDType

	typedef struct tIntraFreqRepQuantForRACH
	{
		eSFN_OTDValue SFN_OTDType;
		uint8 modeSpecificInfo;				// "0" - FDD mode
		// "1" - TDD mode (NOT SUPPORTED)
		eIntraFreqRepQuantityRACHFDDValue intraFreqRepQuantRATCHFDD;

	} sIntraFreqRepQuantForRACH;

	enum eMaxRepCellsOnRACHType
	{
		MRC_RACH_noReport,
		MRC_RACH_currentCell,
		MRC_RACH_currentAnd_1_BestNeighbour,
		MRC_RACH_currentAnd_2_BestNeighbour,
		MRC_RACH_currentAnd_3_BestNeighbour,
		MRC_RACH_currentAnd_4_BestNeighbour,
		MRC_RACH_currentAnd_5_BestNeighbour,
		MRC_RACH_currentAnd_6_BestNeighbour
	};
#define eMaxRepCellsOnRACHValue enum eMaxRepCellsOnRACHType

	typedef struct tActiveSetRepQuantities
	{
		eSFN_OTDValue dummy;
		uint8 cellIdentity_repIndic;		// value from 0 to 1
		uint8 cellSynchInfoRepIndic; 		// value from 0 to 1
		uint8 modeSpecificInfo;				// "0" - FDD mode
		// "1" - TDD mode (NOT SUPPORTED)
		uint8 FDD_cpichEcN0repIndic;		// value from 0 to 1
		uint8 FDD_cpichRSCPrepIndic;		// value from 0 to 1	
		uint8 FDD_pathlossRepIndic;			// value from 0 to 1
	} sActiveSetRepQuantities;

	typedef struct tIntraFreqRepQuantity
	{
		uint8 isDetecSetRepQuan;			// "1" - means detecSetRepQuan reported
		sActiveSetRepQuantities activeSetRepQuan;
		sActiveSetRepQuantities monitSetRepQuan;
		sActiveSetRepQuantities detecSetRepQuan;
	} sIntraFreqRepQuantity;

	enum eMeasRepTransfModeType
	{
		MRTM_acknowledgedModeRLC = 0,
		MRTM_unacknowledgedModeRLC
	};
#define eMeasRepTransfModeValue enum eMeasRepTransfModeType

	enum eTriggerType
	{
		Trig_periodical, Trig_eventTrigger 
	};
#define eTriggerValue enum eTriggerType

	typedef struct tMeasRepMode
	{
		eMeasRepTransfModeValue measRepTransfMode;
		eTriggerValue trigger;
	} sMeasRepMode;

	enum eTriggeringConditionType
	{
		TrigCond_activeSetCellsOnly = 0,
		TrigCond_monitoredSetCellsOnly,
		TrigCond_activeSetAndMonitoredSetCells,
		TrigCond_detectedSetCellsOnly,
		TrigCond_detectedSetAndMonitoredSetCells
	};
#define eTriggeringConditionValue enum eTriggeringConditionType

	typedef struct tForbiddenAffectCell
	{
		uint8 modeSpecificInfo;					// "0" - FDD mode
		// "1" - TDD mode (NOT SUPPORTED)
		uint16 FDD_primCPICH;					// value from 0 to 511
	} sForbiddenAffectCell;

	enum eReportDeactThresholdType
	{
		RepDeactThresh_notApplicable, 
		RepDeactThresh_t1, 
		RepDeactThresh_t2,
		RepDeactThresh_t3,
		RepDeactThresh_t4,
		RepDeactThresh_t5,
		RepDeactThresh_t6,
		RepDeactThresh_t7				
	};
#define eReportDeactThresholdValue enum eReportDeactThresholdType

	enum eReportingAmountType
	{
		RepAm_ra1 = 0, RepAm_ra2, RepAm_ra4, RepAm_ra8, RepAm_ra16, RepAm_ra32,
		RepAm_ra64, RepAm_raInfinity					
	};
#define eReportingAmountValue enum eReportingAmountType

	enum eReportingIntervalType
	{
		RepInt_noPeriodicalreporting, RepInt_ri0_25,
		RepInt_ri0_5, RepInt_ri1, RepInt_ri2, 
		RepInt_ri4, RepInt_ri8, RepInt_ri16				
	};
#define eReportingIntervalValue enum eReportingIntervalType

	enum eReportingIntervalLongType
	{
		RepIntLng_ril0 = 0, RepIntLng_ril0_25, RepIntLng_ril0_5, RepIntLng_ril1,
		RepIntLng_ril2, RepIntLng_ril3, RepIntLng_ril4, RepIntLng_ril6, RepIntLng_ril8,
		RepIntLng_ril12, RepIntLng_ril16, RepIntLng_ril20, RepIntLng_ril24,
		RepIntLng_ril28, RepIntLng_ril32, RepIntLng_ril64
	};
#define eReportingIntervalLongValue enum eReportingIntervalLongType

	typedef struct tEvent1a
	{
		uint8 isForbiddenAffectCellList;	// "1" - means forbiddenAffectCellList reported
		eTriggeringConditionValue trigCond;
		float reportingRange;						// values from 0 to 14.5 with step 0.5
		uint8 NumForbiddenAffectCells;
		sForbiddenAffectCell forbiddenAffectCellList[32];
		float w;									// values from 0 to 2 with step 0.1
		eReportDeactThresholdValue reportDeactThreshold;
		eReportingAmountValue repAmount;
		eReportingIntervalValue repInterval;
	} sEvent1a;

	typedef struct tEvent1b
	{
		uint8 isForbiddenAffectCellList;	// "1" - means forbiddenAffectCellList reported
		eTriggeringConditionValue trigCond;			// TrigCond_detectedSetCellsOnly and 
		// TrigCond_detectedSetAndMonitoredSetCells are not used
		float reportingRange;						// values from 0 to 14.5 with step 0.5
		uint8 NumForbiddenAffectCells;
		sForbiddenAffectCell forbiddenAffectCellList[32];
		float w;									// values from 0 to 2 with step 0.1
	} sEvent1b;

	enum eReplacementActivationThresholdType
	{
		ReplaceActThresh_notApplicable = 0, 
		ReplaceActThresh_t1, 
		ReplaceActThresh_t2,
		ReplaceActThresh_t3, 
		ReplaceActThresh_t4, 
		ReplaceActThresh_t5, 
		ReplaceActThresh_t6, 
		ReplaceActThresh_t7
	};
#define eReplacementActivationThresholdValue enum eReplacementActivationThresholdType

	typedef struct tEvent1c
	{
		eReplacementActivationThresholdValue replaceActThresh;
		eReportingAmountValue repAmount;
		eReportingIntervalValue repInterval;
	} sEvent1c;

	typedef struct tEvent1e
	{
		eTriggeringConditionValue trigCond;
		int16 thresholdUsedFrequency;				// value from -115 to 165
	} sEvent1e;

	typedef struct tEvent1f
	{
		eTriggeringConditionValue trigCond;
		int16 thresholdUsedFrequency;				// value from -115 to 165
	} sEvent1f;

	typedef struct tEvent1h
	{
		int16 thresholdUsedFrequency;				// value from -115 to 165
	} sEvent1h;

	typedef struct tEvent1i
	{
		int16 thresholdUsedFrequency;				// value from -115 to 165
	} sEvent1i;

	enum eTimeToTriggerType
	{
		TimeToTrig_0 = 0, TimeToTrig_10, TimeToTrig_20, 
		TimeToTrig_40, TimeToTrig_60, TimeToTrig_80, 
		TimeToTrig_100, TimeToTrig_120, TimeToTrig_160,
		TimeToTrig_200, TimeToTrig_240, TimeToTrig_320, TimeToTrig_640,
		TimeToTrig_1280, TimeToTrig_2560, TimeToTrig_5000
	};
#define eTimeToTriggerValue enum eTimeToTriggerType


	enum eMaxNumberOfReportingCellsType1
	{
		Type1_e1 = 0, Type1_e2, Type1_e3, Type1_e4, Type1_e5, Type1_e6
	};
#define eMaxNumberOfReportingCellsValue1 enum eMaxNumberOfReportingCellsType1

	enum eMaxNumberOfReportingCellsType2
	{
		Type2_e1 = 0, Type2_e2, Type2_e3, Type2_e4,
		Type2_e5, Type2_e6, Type2_e7, Type2_e8,
		Type2_e9, Type2_e10, Type2_e11, Type2_e12			
	};
#define eMaxNumberOfReportingCellsValue2 enum eMaxNumberOfReportingCellsType2

	enum eMaxNumberOfReportingCellsType3
	{
		Type3_viactCellsPlus1 = 0,
		Type3_viactCellsPlus2,
		Type3_viactCellsPlus3,
		Type3_viactCellsPlus4,
		Type3_viactCellsPlus5,
		Type3_viactCellsPlus6
	};
#define eMaxNumberOfReportingCellsValue3 enum eMaxNumberOfReportingCellsType3

	typedef struct tIntraFreqEventCriteria
	{
		uint8 isReportCellStatus;			// "1" - means reportCellStatus reported
		uint8 eventType;					// "0" - means e1a reported
		// "1" - means e1b reported
		// "2" - means e1c reported
		// "3" - no e1d reported
		// "4" - means e1e reported
		// "5" - means e1f reported
		// "6" - no e1g reported
		// "7" - means e1h reported
		// "8" - means e1i reported
		sEvent1a	e1a;	
		sEvent1b	e1b;
		sEvent1c	e1c;
		sEvent1e	e1e;
		sEvent1f	e1f;
		sEvent1h	e1h;
		sEvent1i	e1i;
		float hysteresis;							// value from 0 to 7.5 step 0.5
		eTimeToTriggerValue timeToTrigger;
		uint8 reportingCellStatus;			// "0" - withinActiveSet 
		// "1" - withinMonitoredSetUsedFreq	 
		// "2" - withinActiveAndOrMonitoredUsedFreq 
		// "3" - withinDetectedSetUsedFreq 
		// "4" - withinMonitoredAndOrDetectedUsedFreq 
		// "5" - allActiveplusMonitoredSet
		// "6" - allActivePlusDetectedSet
		// "7" - allActivePlusMonitoredAndOrDetectedSet
		// "8" - withinVirtualActSet
		// "9" - withinMonitoredSetNonUsedFreq
		// "10" - withinMonitoredAndOrVirtualActiveSetNonUsedFreq
		// "11" - allVirtualActSetplusMonitoredSetNonUsedFreq
		// "12" - withinActSetOrVirtualActSet-InterRATcells
		// "13" - withinActSetAndOrMonUsedFreqOrVirtActSetAndOrMonNonUsedFreq
		eMaxNumberOfReportingCellsValue1 withinActiveSet; 
		eMaxNumberOfReportingCellsValue1 withinMonitoredSetUsedFreq;	 
		eMaxNumberOfReportingCellsValue1 withinActiveAndOrMonitoredUsedFreq;
		eMaxNumberOfReportingCellsValue1 withinDetectedSetUsedFreq; 
		eMaxNumberOfReportingCellsValue1 withinMonitoredAndOrDetectedUsedFreq; 
		eMaxNumberOfReportingCellsValue3 allActiveplusMonitoredSet;
		eMaxNumberOfReportingCellsValue3 allActivePlusDetectedSet;
		eMaxNumberOfReportingCellsValue3 allActivePlusMonitoredAndOrDetectedSet;
		eMaxNumberOfReportingCellsValue1 withinVirtualActSet;
		eMaxNumberOfReportingCellsValue1 withinMonitoredSetNonUsedFreq;
		eMaxNumberOfReportingCellsValue1 withinMonitoredAndOrVirtualActiveSetNonUsedFreq;
		eMaxNumberOfReportingCellsValue3 allVirtualActSetplusMonitoredSetNonUsedFreq;
		eMaxNumberOfReportingCellsValue2 withinActSetOrVirtualActSet_InterRATcells;
		eMaxNumberOfReportingCellsValue2 withinActSetAndOrMonUsedFreqOrVirtActSetAndOrMonNonUsedFreq;
	} sIntraFreqEventCriteria;

	typedef struct tIntraFreqRepCriteria
	{
		uint8 isEventCriteriaList;			// "1" - means eventCriteriaList reported
		uint8 NumEventCriteria;
		sIntraFreqEventCriteria eventCriteriaList[8];
	} sIntraFreqRepCriteria;

	typedef struct tPeriodicalReportingCriteriaLong
	{
		uint8 isRepAmount;					// "1" - means repAmount reported
		eReportingAmountValue repAmount;
		eReportingIntervalLongValue reportingInterval;
	} sPeriodicalReportingCriteriaLong;

	typedef struct tPeriodicalReportingCriteria
	{
		uint8 isRepAmount;					// "1" - means repAmount reported
		eReportingAmountValue repAmount;
		eReportingIntervalValue reportingInterval;
	} sPeriodicalReportingCriteria;

	typedef struct tCellDCHRepCriteria
	{
		uint8 type;							// "0" - means intraFreqRepCriteria reported
		// "1" - means periodRepCriteria reported
		sIntraFreqRepCriteria intraFreqRepCrit;
		sPeriodicalReportingCriteriaLong periodRepCrit;
	} sCellDCHRepCriteria;

	typedef struct tRepInfoForCellDCH
	{
		sIntraFreqRepQuantity intraFreqRepQuantity;
		sMeasRepMode measRepMode;
		sCellDCHRepCriteria reportCriteria;
	} sRepInfoForCellDCH;

	typedef struct tIntraFreqMeasSysInfo
	{
		uint8 isIntraFreqMeasID;			// "1" - means intraFreqMeasID reported
		uint8 isIntraFreqCellInfoSIList;	// "1" - means intraFreqCellInfoSIList reported
		uint8 isIntraFreqMeasQuantity;		// "1" - means intraFreqMeasQuantity reported
		uint8 isIntraFreqRepQuantForRACH;	// "1" - means intraFreqRepQuantForRACH reported
		uint8 isMaxRepCellsOnRACH;			// "1" - means maxRepCellsOnRACH reported
		uint8 isRepInfoForCellDCH;			// "1" - means repInfoForCellDCH reported	
		uint8 intraFreqMeasID;				// value from 1 to 16 (default 1)
		sIntraFreqCellInfoSI intraFreqCellInfoSIList;
		sIntraFreqMeasQuantity intraFreqMeasQuantity;
		sIntraFreqRepQuantForRACH intraFreqRepQuantForRACH;
		eMaxRepCellsOnRACHValue maxRepCellsOnRACH;
		sRepInfoForCellDCH repInfoForCellDCH;
	} sIntraFreqMeasSysInfo;

	typedef struct tRemovedInterFreqCellList
	{
		uint8 removedInterFreqCellListType;	// "0" - removeAllInterFreqCells
		// "1" - means removeSomeInterFreqCells reported
		// "2" - removeNoInterFreqCells
		uint8 NumRemoveSomeInterFreqCells;
		uint8 removeSomeInterFreqCells[32];
	} sRemovedInterFreqCellList;

	typedef struct tFrequencyInfoFDD
	{
		uint8 isUarfcn_UL;					// "1" - means uarfcn_UL reported
		uint16 uarfcn_UL;					// value from 0 to 16383
		uint16 uarfcn_DL;					// value from 0 to 16383
	} sFrequencyInfoFDD;

	typedef struct tFrequencyInfo 
	{
		uint8 modeSpecificInfo;				// "0" - FDD mode
		// "1" - TDD mode (NOT SUPPORTED)
		sFrequencyInfoFDD FDD_freqInfo;
	} sFrequencyInfo;

	typedef struct tNewInterFreqCellList
	{
		uint8 isInterFreqCellID;			// "1" - means interFreqCellID reported				
		uint8 isFreqInfo;					// "1" - means freqInfo reported				
		uint8 interFreqCellID;				// value from 0 to 31
		sFrequencyInfo freqInfo;
		sCellInfoSI cellInfo;
	} sNewInterFreqCellList;

	typedef struct tInterFreqCellInfoSI
	{
		uint8 isRemovedInterFreqCellList;	// "1" - means removedInterFreqCellList reported
		uint8 isNewInterFreqCellList;		// "1" - means newInterFreqCellList reported
		sRemovedInterFreqCellList removedIntraFreqCellList;
		uint8 NumNewInterFreqCell;
		sNewInterFreqCellList newInterFreqCellList[32];
	} sInterFreqCellInfoSI;

	typedef struct tInterFreqMeasSysInfo
	{
		uint8 isInterFreqCellInfoSIList;	// "1" - means interFreqCellInfoSIList reported
		sInterFreqCellInfoSI interFreqCellInfoSIList;
	} sInterFreqMeasSysInfo;

	typedef struct tCPICH
	{
		uint8 isIntraFreqMeasSysInfo;		// "1" - means intraFreqMeasSysInfo reported
		uint8 isInterFreqMeasSysInfo;		// "1" - means interFreqMeasSysInfo reported
		sIntraFreqMeasSysInfo intraFreqMeasSysInfo;
		sInterFreqMeasSysInfo interFreqMeasSysInfo;
	} sCPICH;

	typedef struct tCellSelectQualityMeasure
	{
		uint8 cpichType;					// "0" - cpich-RSCP
		// "1" - cpich-Ec-N0
		sCPICH	cpich;
	} sCellSelectQualityMeasure;


	typedef struct tRemovedInterRATCellList
	{
		uint8 removedInterRATCellListType;	// "0" - removeAllInterRATCells
		// "1" - means removeSomeInterRATCells reported
		// "2" - removeNoInterRATCells
		uint8 NumRemoveSomeInterRATCells;
		uint8 removeSomeInterRATCells[32];
	} sRemovedInterRATCellList;

	enum eFrequencyBandType
	{
		dcs1800BandUsed = 0, pcs1900BandUsed
	};
#define eFrequencyBandValue enum eFrequencyBandType

	enum eIS2000SpecificMeasInfoType
	{
		IS2000_frequency = 0, IS2000_timeslot, IS2000_colourcode,
		IS2000_outputpower, IS2000_pnOffset
	};
#define eIS2000SpecificMeasInfoValue enum eIS2000SpecificMeasInfoType

	typedef struct tNewInterRATCellList
	{
		uint8 isInterRATCellID;				// "1" - means interRATCellID reported				
		uint8 interRATCellID;				// value from 0 to 31
		uint8 technologySpecificInfo;		// "0" - gsm
		// "1" - is-2000
		// "2" - absent
		// "3" - spare1
		// for gsm technology only
		uint8 isGSM_CellSelReselInfo;			// "1" - means next block of GSM data is reported
		//start block
		uint8 isGSM_q_Offset1S_N;				// "1" - means GSM_q_Offset1S_N reported
		uint8 isGSM_q_Offset2S_N;				// "1" - means GSM_q_Offset2S_N reported
		uint8 isGSM_MaxAllowedUL_TXPow;		    // "1" - means GSM_maxAllowedUL_TXPow reported
		uint8 isGSM_HcsNeighbCellInfoRSCP;		// "1" - means GSM_hcsNeighbCellInfoRSCP reported
		int8		  GSM_q_OffsetS_N;				    // value from -50 to 50
		int8		  GSM_q_Offset1S_N;				    // value from -50 to 50
		int8		  GSM_q_Offset2S_N;				    // value from -50 to 50
		int8		  GSM_maxAllowedUL_TXPow;			// value from -50 to 33
		sHcsNeighbCellInfoRSCP GSM_hcsNeighbCellInfoRSCP;
		int8		  GSM_modeSpecificInfo;				// 0 - fdd
		// 1 - tdd (NOT SUPPORTED)
		// 2 - gsm
		uint8 isGSM_q_QualMin;					// "1" - means GSM_q_QualMin reported
		uint8 isGSM_FDD_q_RxlevMin;				// "1" - means GSM_q_RxlevMin reported
		int8		  GSM_q_QualMin;					// value from -24 to 0
		int8          GSM_q_RxlevMin;					// value from -58 to -13

		int8 GSM_interRATCellIndividualOffset;			// value from -50 to 50

		uint8 isDummy;							// This is just dummy ellement
		// It is not used at all 
		// See the NewInterRATCell definition in the
		// 3GPP TS 25.331 V7.1.0 (2006-06) (industry spec)

		uint8 GSM_bsic_NCC;						// value from 0 to 7
		uint8 GSM_bsic_BCC;						// value from 0 to 7
		eFrequencyBandValue GSM_frequencyBand;
		uint16 GSM_bcchARFCN;					// value from 0 to 1023
		//end block	

		// for is-2000 technology only
		eIS2000SpecificMeasInfoValue IS2000SpecificMeasInfo;


	} sNewInterRATCellList;

	typedef struct tInterRATCellInfoList
	{
		uint8 isCellsForInterRATMeasList;	// "1" - means cellsForInterRATMeasList reported (only for hcs-used)	
		sRemovedInterRATCellList removedInterRATCellList;
		uint8 NumNewInterRATCell;
		sNewInterRATCellList newInterRATCellList[32];
		uint8 NumCellsForInterRATMeas;
		uint8 cellsForInterRATMeasList[32];
	} sInterRATCellInfoList;

	typedef struct tInterRATMeasSysInfo
	{
		uint8 isInterRATCellInfoList;		// "1" - means interRATCellInfoList reported
		sInterRATCellInfoList interRATCellInfoList;
	} sInterRATMeasSysInfo;

	typedef struct tUseOfHCS
	{
		uint8 isInterRATMeasSysInfo;		// "1" - means interRATMeasSysInfo reported
		uint8 useOfHCStype;					// "0" - means hcs-not-used
		// "1" - means hcs-used
		sCellSelectQualityMeasure cellSelQualMeas;
		sInterRATMeasSysInfo interRATMeasSysInfo;
	} sUseOfHCS;

	typedef struct tTrafVolMeasObj
	{
		uint8 UL_TrCHIdentity;				// "0" - dch reported (see dch parameter)
		// "1" - rachorcpch (no value)
		// "2" - usch (see usch parameter)
		uint8 dch;							// value from 1 to 32
		uint8 usch;							// value from 1 to 32
	} sTrafVolMeasObj;

	typedef struct tTrafVolMeasQuant
	{
		uint8 type;							// "0" - rlc-BufferPayload reported (no value)
		// "1" - averageRLC_BufferPayload (see avgRLC_BufPayload parameter)
		// "2" - varianceOfRLC-BufferPayload (see varOfRLC_BufPayload parameter)
		uint16 avgRLC_BufPayload;			// value from 20 to 260
		uint8 varOfRLC_BufPayload;			// value from 20 to 260
	} sTrafVolMeasQuant;

	typedef struct tTrafVolRepQuant
	{
		uint8 rlcRB_BufPayload;				// value from 0 to 1
		uint16 rlcRB_BufPayloadAvg;			// value from 0 to 1
		uint8 rlcRB_BufPayloadVar;			// value from 0 to 1
	} sTrafVolRepQuant;

	enum eEventIDType
	{
		EID_e4a = 0, EID_e4b
	};
#define eEventIDValue enum eEventIDType 

	enum eReportingThresholdType
	{
		RepTh_th8 = 0, RepTh_th16, RepTh_th32, RepTh_th64, RepTh_th128,
		RepTh_th256, RepTh_th512, RepTh_th1024, RepTh_th2k, RepTh_th3k,
		RepTh_th4k, RepTh_th6k, RepTh_th8k, RepTh_th12k, RepTh_th16k,
		RepTh_th24k, RepTh_th32k, RepTh_th48k, RepTh_th64k, RepTh_th96k,
		RepTh_th128k, RepTh_th192k, RepTh_th256k, RepTh_th384k,
		RepTh_th512k, RepTh_th768k
	};
#define eReportingThresholdValue enum eReportingThresholdType 

	enum ePendTimeAfterTrigType
	{
		PTAT_0_25 = 0, PTAT_0_5, PTAT_1,
		PTAT_2, PTAT_4, PTAT_8, PTAT_16
	};
#define ePendTimeAfterTrigValue enum ePendTimeAfterTrigType 

	enum eTxInterruptionAfterTrigType
	{
		TXIAT_0_25, TXIAT_0_5, TXIAT_1,
		TXIAT_2, TXIAT_4, TXIAT_8, TXIAT_16
	};
#define eTxInterruptionAfterTrigValue enum eTxInterruptionAfterTrigType

	typedef struct tEventSpecificParameters
	{
		uint8 isTimeToTrigger;				// "1" - means timeToTrigger reported
		uint8 isPendingTimeAfterTrigger;	// "1" - means pendingTimeAfterTrigger reported
		uint8 isTxInterruptionAfterTrigger; // "1" - means txInterruptionAfterTrigger reported
		eEventIDValue eventID;
		eReportingThresholdValue repThreshold;
		eTimeToTriggerValue timeToTrigger;
		ePendTimeAfterTrigValue pendTimeAfterTrig;
		eTxInterruptionAfterTrigValue txInterruptionAfterTrig;
	} sEventSpecificParameters;

	typedef struct tTransChCriteria
	{
		uint8 isUlTransChannelID;			// "1" - means ulTransChannelID reported
		uint8 isEventSpecifParams;			// "1" - means eventSpecifParams reported
		sTrafVolMeasObj ulTransChannelID;
		uint8 NumEventSpecifParams;
		sEventSpecificParameters eventSpecifParams[2];
	} sTransChCriteria;

	typedef struct tTrafVolRepCriteria
	{
		uint8 isTransChCriteriaList;		// "1" - means transChCriteriaList reported
		uint8 NumTransChCriteria;
		sTransChCriteria transChCriteriaList[32];
	} sTrafVolRepCriteria;

	enum eUEStateType
	{
		UEState_cellDCH = 0, UEState_allButCellDCH, UEState_allStates
	};
#define eUEStateValue enum eUEStateType

	typedef struct tReportCriteriaSysInf
	{
		uint8 repCritType;					// "0" - means trafVolRepCrit reported
		// "1" - means periodRepCrit reported
		sTrafVolRepCriteria trafVolRepCrit;
		sPeriodicalReportingCriteria periodRepCrit;
	} sReportCriteriaSysInf;

	typedef struct tTrafficVolumeMeasSysInfo
	{
		uint8 isTrafVolMeasID;				// "1" - means trafVolMeasID reported
		uint8 isTrafVolMeasObjList;			// "1" - means trafVolMeasObjList reported
		uint8 isTrafVolMeasQuant;			// "1" - means trafVolMeasQuant reported
		uint8 isTrafVolRepQuant;			// "1" - means trafVolRepQuant reported
		uint8 isDummy;						// "1" - means dummy reported
		uint8 isMeasValidity;				// "1" - means measValidity reported
		uint8 trafVolMeasID;				// value from 1 to 16
		uint8 NumTrafVolMeasObj;	
		sTrafVolMeasObj	trafVolMeasObjList[32];		
		sTrafVolMeasQuant trafVolMeasQuant;
		sTrafVolRepQuant trafVolRepQuant;
		sTrafVolRepCriteria dummy;
		eUEStateValue measValidity;
		sMeasRepMode measRepMode;
		sReportCriteriaSysInf reportCritSysInf; 
	} sTrafficVolumeMeasSysInfo;

	enum eMeasurementQuantityType
	{
		MeasQuant_ueTransmittedPower = 0, 
		MeasQuant_utraCarrierRSSI,
		MeasQuant_ueRX_TX_TimeDifference
	};
#define eMeasurementQuantityValue enum eMeasurementQuantityType

	typedef struct tUEInternalMeasQuantity
	{	
		uint8 isFilterCoeff;				// "1" - means filterCoeff reported
		eMeasurementQuantityValue measQuantity;
		eFilterCoeffValue filterCoeff;
	} sUEInternalMeasQuantity;

	typedef struct tUEInternalMeasurementSysInfo
	{
		uint8 isUeInterMeasID;				// "1" - means ueInterMeasID reported
		uint8 ueInterMeasID;				// value from 1 to 16
		sUEInternalMeasQuantity	ueInterMeasQuant;
	} sUEInternalMeasurementSysInfo;

	typedef struct tMeasurementControlSysInfo
	{
		uint8 isTrafficVolumeMeasSysInfo;	// "1" - means trafficVolumeMeasSysInfo reported
		uint8 isDummy;						// "1" - means dummy reported
		sUseOfHCS useOfHCS;
		sTrafficVolumeMeasSysInfo trafficVolumeMeasSysInfo;
		sUEInternalMeasurementSysInfo dummy;
	} sMeasurementControlSysInfo;

	typedef struct tParsedSIB11
	{
		uint8 isFachMeasOccasionInfo;		// "1" - means fachMeasOccasionInfo reported
		uint8 sib12indicator;				// value from 0 to 1
		sFachMeasOccasionInfo fachMeasOccasionInfo;
		sMeasurementControlSysInfo measCtrlSysInfo;
	} sParsedSIB11;

	///////////////////////////////
	// Parsed Message Structures:
	///////////////////////////////

	typedef struct tParsedMessages
	{
		sParsedMIB parsedMIB;
		sParsedSB  parsedSB1;
		sParsedSB  parsedSB2;
		sParsedSIB1 parsedSIB1;
		sParsedSIB3 parsedSIB3;
		sParsedSIB5 parsedSIB5;
		sParsedSIB5bis parsedSIB5bis;
		sParsedSIB7 parsedSIB7;
		sParsedSIB11 parsedSIB11;
	} sParsedMessages;

	typedef struct tParsedWcdmaL3Messages
	{
		sParsedMIB*			pParsedMib;
		sParsedSB*			pParsedSb1;
		sParsedSB*			pParsedSb2;
		sParsedSIB1*		pParsedSib1;
		sSysInfoType3*		pParsedSib3;
		sSysInfoType5*		pParsedSib5;
		sSysInfoType5bis*	pParsedSib5bis;
		sParsedSIB7*		pParsedSib7;
		sSysInfoType11*		pParsedSib11;
		sParsedSIB19*		pParsedSib19;
	} sParsedWcdmaL3Messages;

#ifdef __cplusplus
} // extern "C" {
#endif

#pragma pack(pop)

#endif // __PCTEL_BCH_L3_0853A7C7_92FF_43d0_B638_5B244885B698__
