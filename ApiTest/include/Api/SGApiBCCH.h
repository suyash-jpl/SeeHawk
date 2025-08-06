#ifndef __PCTEL_SGAPI_BCCH_TYPES_73514DAC_DD60_4cb8_8D4D_B72F0BD42F4E_H__
#define __PCTEL_SGAPI_BCCH_TYPES_73514DAC_DD60_4cb8_8D4D_B72F0BD42F4E_H__

#ifdef __cplusplus
    extern "C" {
#endif


// BCCH System information type 2 quarter message content
typedef struct TagsL3BCCHSysInfoType2quarterEx
{
	
	uint8 SI2quarterRest[20];		// SI 2 quarter Rest Octets
	uint32	OctetReserved[128];		// Reserved memory for possible future implementation			
	
} sL3BCCHSysInfoType2quarterEx;


typedef struct TagsL3BCCHSysInfoType2terEx
{
	uint16	NumFreqsInList;			// number of frequencies in Extended BCCH Frequency List
	uint16	ExtendedFreqList[64];	// Extended BCCH Frequency List
	uint8	MultibandReporting;		// Binary encoding of multiband reporting parameter, Range 0 to 3
	uint8	BAIndication;			// BCCH allocation sequence number indication
	
	uint32	SI2terRestOctets;	// SI 2ter Rest octets
	uint32	OctetReserved[6];	// Reserved memory for possible future implementation
	
} sL3BCCHSysInfoType2terEx;


///////////////////////////////////////////////////////////////////////////////////
//Extended Message Type Structures
///////////////////////////////////////////////////////////////////////////////////
// RACH Control parameters
typedef struct TagsL3RACHparameters
{
	uint8	MaxRetrans;					// maximum number of retransmissions
	uint8	SpreadTransSlots;			// Number of slots to spread transmission
	uint8   CellBarAccess;			// Cell Barred for Access 
	uint8   CallRestablishment;		// Call reestablishment allowed
	uint8   EmergencyCall;			//whether an Emergency call is allowed
	uint8   ActionControlClass[16];	// For a mobile station with ACC[n], access 
									// is not barred if the AC CN bit is coded with 
									// a "0"; n = 0, 1, .. 9,11, .., 15.
} sL3RACHparameters;

// BCCH System information type 1 message content
typedef struct TagsL3BCCHSysInfoType1Ex
{
	uint8  NumFreqsInList;			// number of frequencies in BCCH Frequency List
	uint8  ReferenceFrequencyList[64];	// Reference Frequency List; used to decode the mobile allocation information element
	sL3RACHparameters RACHparameters; 	// RACH Control parameters, see above....
	
	uint8  SI1RestOctets;       // SI 1 Rest octets
	uint16 OctetReserved;		// Reserved memory for possible future implementation
	
} sL3BCCHSysInfoType1Ex;


// BCCH System information type 2 message content
typedef struct TagsL3BCCHSysInfoType2Ex
{
	uint16 NumFreqsInList;			// number of frequencies in BCCH Frequency List
	uint16 FreqList[64];			// BCCH Frequency List
	uint8  ExtensionIndication;		// whether the information element carries the 
									// complete information of a BCCH channel sub list 
									// or whether a complementary information element 
									// is sent in another message
	uint8  BAIndication;			// BCCH allocation sequence number indication
	uint8  CarrierPermitted[8];		// BCCH carriers with NCC permitted for monitoring, 
									// if the value is 255,means not a valid data.  Since 
									// no number of permitted NCC is available in this structure,
									// (because of backward compatibility), use 255 to fill in the
									// array to indicate that not a valid data.

	sL3RACHparameters RACHparameters;	// RACH Control parameters, see above....
} sL3BCCHSysInfoType2Ex;


// BCCH System information type 2bis message content
typedef struct TagsL3BCCHSysInfoType2bisEx
{
	uint16	NumFreqsInList;			// number of frequencies in Extended BCCH Frequency List
	uint16	ExtendedFreqList[64];	// Extended BCCH Frequency List
	uint8	ExtensionIndication;	// whether the information element carries the 
									// complete information of a BCCH channel sub list 
									// or whether a complementary information element 
									// is sent in another message
	uint8  BAIndication;			// BCCH allocation sequence number indication
	sL3RACHparameters RACHparameters;	// RACH Control parameters, see above....
	uint8	SI2bisRestOctets;		// SI 2bis Rest octets
} sL3BCCHSysInfoType2bisEx;


typedef struct TagsL3CellSelectionParameters
{
	uint8 CellReselectHysteresis;	//RXLEV hysteresis for LA re-selection
	uint8 MaxTxPwrMaxCCH;			//maximum TX power level an MS may use when accessing on a Control Channel CCH. 
	uint8 ACS;						//Additional Reselect Param
	uint8 NECI;						//Half Rate Support
	uint8 RxLevelAccessMin;			//minimum received signal level at the MS for which it is permitted to access the system.
} sL3CellSelectionParameters;


typedef struct TagsL3SI3RestOctetInfo
{
	uint8 CellBarQualify;			//used by the network to control mobile station cell selection and reselection
	uint8 CellReselectOffset;		//used by the mobile station to apply a positive or negative offset
	uint8 TempOffset;				//used by the mobile station as part of its calculation of C2 for the cell reselection process
	uint8 PenaltyTime;				//defines the length of time for which TempOffset is active
	uint8 PowerOffset;				//used only by DCS 1800 Class 3 MSs to add a power offset to the value of 
									//         MS_TXPWR_MAX_CCH used for its random access attempts	
	uint8 Type2terIndicator;		//whether 2ter message is available
	uint8 EarlyClassmarkSending;	//whether Early Classmark Sending is allowed
	uint8 Where;					//long explanation (look it up :-) )
	uint8 RAcolor;					//
	uint8 SI13position;				//field indicates the minimum schedule for where the SYSTEM 
									//        INFORMATION TYPE 13 message is sent on BCCH
	uint8 EarlyClassmarkSendingRestriction;	//
	uint8 SI2QuarterPosition;				//where the SYSTEM INFORMATION TYPE 2 quater message is sent
	uint8 fSelectionParameters;		// if fSelectionParameters == 1 then 
									// parameters CellBarQualify, CellReselectOffset,
									// TempOffset, and PenaltyTime have values that were presented;
									// othewise they have zeros (just defaults)
	uint8 fPowerOffset;				// if fPowerOffset == 1 then 
									// parameter PowerOffset has value that was presented;
									// othewise it has zero (just default)
	uint8 fScheduling;				// if fScheduling == 1 then 
									// parameter Where has value that was presented;
									// othewise it has zero (just default)
	uint8 fGPRSIndicator;			// if fGPRSIndicator == 1 then 
									// parameters RAcolor, SI13position have values 
									// that were presented;
									// othewise they have zeros (just defaults)
	uint8 fSI2Quarter;				// if fSI2Quarter == 1 then 
									// parameter SI2QuarterPosition has value that was presented;
									// othewise it has zero (just default)
	uint8 fMsgTruncated;			// if fMsgTruncated == 1 then the SI3RestOctet was truncated.
									// not all data was being transmited (informatinal flag)
} sL3SI3RestOctetInfo;


typedef struct TagsL3LocationAreaID
{
	uint8  MCCdigit1;			// Mobile country code digit 1
	uint8  MCCdigit2;			// Mobile country code digit 2
	uint8  MCCdigit3;			// Mobile country code digit 3
	uint8  MNCdigit1;			// Mobile network code digit 1
	uint8  MNCdigit2;			// Mobile network code digit 2
	uint8  MNCdigit3;			// Mobile network code digit 3
	uint32 LAC;					// Location area code
} sL3LocationAreaID;


// BCCH System information type 3 message content
typedef struct TagsL3BCCHSysInfoType3Ex
{
	uint32 CellIdentity;					// Cell Identity
	sL3LocationAreaID LocationArea;			// Location Area Identification, see above....
	
	uint32 CntlChanDesc;				// Control Channel description
	uint32 CntlChanDescReserved[2];		// Reserved memory for possible future implementation

	
	uint8  CellOptions;					// Cell options
	uint32 CellOptionsReserved;			// Reserved memory for possible future implementation	
	
	sL3CellSelectionParameters CellSelParams;	// Cell Selection parameters, see above
	sL3RACHparameters RACHparameters;			// RACH Control parameters, see above....
	sL3SI3RestOctetInfo SI3RestOctets;		// SI 3 Rest octets, see above
} sL3BCCHSysInfoType3Ex;



typedef struct TagsL3CBCHChannelDescription
{
	uint8 ChannelTypeTDMAoffset;
	uint8 TimeslotNum;
	uint8 TrainingSequenceCode;
	uint8 HoppingChan;
	uint16 ARFCN;					//absolute RF channel number
	uint8 MAIO;
	uint8 HSN;
} sL3CBCHChannelDescription;


// BCCH System information type 4 message content
typedef struct TagsL3BCCHSysInfoType4Ex
{
	sL3LocationAreaID LocationArea;			// Location Area Identification,
	sL3CellSelectionParameters CellSelParams;	// Cell Selection parameters, see above
	sL3RACHparameters	RACHparameters;			// RACH Control parameters, see above....
	sL3CBCHChannelDescription CBCHChanDesc;	// CBCH channel description
	uint8  MobileAllocFrequencyList[64];	//built from bit map field
	
	uint8  SI4RestOctets[10];			// SI 4 Rest octets
	uint32 OctetReserved[8];			// Reserved memory for possible future implementation

} sL3BCCHSysInfoType4Ex;

// BCCH System information type 9 message content
typedef struct TagsL3BCCHSysInfoType9Ex
{
    sL3RACHparameters	RACHparameters;	// RACH Control parameters, see above....
	
	uint8  SI9RestOctets[18];		// SI9 Rest Octets
	uint32 OctetReserved[48];		// Reserved memory for possible future implementation
	
} sL3BCCHSysInfoType9Ex;

typedef struct TagsL3SI13RestOctetInfo
{
	uint8 RAC;
	//this structure can get bigger as need be...
	//won't be bigger than 192 bytes, though
} sL3SI13RestOctetInfo;


// BCCH System information type 13 message content
typedef struct TagsL3BCCHSysInfoType13Ex
{
	
	sL3SI13RestOctetInfo OctetInfo;
	uint32 OctetReserved[48];
	
} sL3BCCHSysInfoType13Ex;


typedef struct TagsL3BCCHMessageInfoEx
{
	uint32 L2PseudoLen;       		// L2 Pseudo length
	uint32 ProtoDiscriminator; 		// Protocol Discriminator
	uint32 SkipIndicator;      		// Skip Indicator
    uint32 MsgType;            		// BCCH Message type
	
	sL3BCCHSysInfoType1Ex Systype1Ex;
	sL3BCCHSysInfoType2Ex Systype2Ex;
	sL3BCCHSysInfoType2bisEx Systype2bisEx;
	sL3BCCHSysInfoType2terEx Systype2terEx;
	sL3BCCHSysInfoType2quarterEx Systype2quarterEx;
	sL3BCCHSysInfoType3Ex Systype3Ex;
	sL3BCCHSysInfoType4Ex Systype4Ex;
	sL3BCCHSysInfoType9Ex Systype9Ex;
	sL3BCCHSysInfoType13Ex Systype13Ex;
	
} sL3BCCHMessageInfoEx;


#ifdef __cplusplus
} // extern "C" {
#endif

#endif // __PCTEL_SGAPI_BCCH_TYPES_73514DAC_DD60_4cb8_8D4D_B72F0BD42F4E_H__