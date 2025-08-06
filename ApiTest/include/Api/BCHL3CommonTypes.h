#ifndef __BCH_L3_COMMON_TYPES_H__F2D14C14_FE06_44A6_8889_F890CD249A07__
#define __BCH_L3_COMMON_TYPES_H__F2D14C14_FE06_44A6_8889_F890CD249A07__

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

	//////////////////////////////////////////////////
	// Full COMMON WCDMA/TDSCDMA SIB Structures:
	//////////////////////////////////////////////////

	typedef struct tBitString32
	{
		uint32 numBits;
		uint8  data[4];
		uint32 value;		// Numeric value of bits
	} sBitString32;

	enum ePrimaryCcpchInfo
	{
		ePrimaryCcpchInfoFDD = 1,
		ePrimaryCcpchInfoTDD = 2
	};

	enum ePrimaryCcpchInfoTddSyncCase
	{
		ePrimaryCcpchInfoTddSyncCase1 = 1,
		ePrimaryCcpchInfoTddSyncCase2 = 2
	};

	typedef struct tPrimaryCcpchInfoTddSyncCase
	{
		ePrimaryCcpchInfoTddSyncCase type;
		union
		{
			uint8 syncCase1_timeSlot;	/* type = 1 */
			uint8 syncCase2_timeSlot;	/* type = 2 */
		} sc;
	} sPrimaryCcpchInfoTddSyncCase;

	typedef struct tPrimaryCcpchInfoTDD
	{
		sPrimaryCcpchInfoTddSyncCase* pSyncCase;// Optional
		uint8* pCellParametersID;				// Optional
		bool sctdIndicator;
	} sPrimaryCcpchInfoTDD;

	typedef struct tPrimaryCcpchInfo
	{
		ePrimaryCcpchInfo type;
		union
		{
			bool fddTxDiversityIndicator;	/* type = 1 */
			sPrimaryCcpchInfoTDD* pTdd;		/* type = 2 */
		} mode;
	} sPrimaryCcpchInfo;

#ifdef __cplusplus
} // extern "C" {
#endif

#pragma pack(pop)


#endif //  __BCH_L3_COMMON_TYPES_H__F2D14C14_FE06_44A6_8889_F890CD249A07__

