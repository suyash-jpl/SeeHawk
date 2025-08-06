#ifndef __PCTEL_GSM_CLARIFY_TYPES_091CBDA1_FC8E_4156_93DC_E8D4E874767A_H__
#define __PCTEL_GSM_CLARIFY_TYPES_091CBDA1_FC8E_4156_93DC_E8D4E874767A_H__

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SGsmClarifyVariableMeasurementsDataBlock
{
	uint32 dataLength;							// Data length in bytes
												// Valid values: 4, 8, 32
	uint8* pData;								// Pointer to data
} TGsmClarifyVariableMeasurementsDataBlock;

typedef struct SGsmClarifyFixedMeasurementsDataBlock
{
    uint8 data[6];								// 6 bytes data
} TGsmClarifyFixedMeasurementsDataBlock;

typedef struct SGsmClarifyChannelDataBlock
{
    uint32 channel;	    						// Channel number (style is not returned by scanner)
    uint32 status;								// Channel Status
    float  rssi;								// RSSI value for this channel
	uint32 channelColorCode;					// The strongest Color Code detected for this channel from ccData 
												// of all attempted Color Code detections. 
												// If no Color Code detection is attempted report status 254 – BCCH not found.
	
	uint32 numberOfFixedMeasurements;			// Number of fixed measurements
	TGsmClarifyFixedMeasurementsDataBlock* pFixedMeasurementsDataBlock;				// list of fixed measurements

	uint32 numberOfVariableMeasurements;		// Number of variable measurements
	TGsmClarifyVariableMeasurementsDataBlock* pVariableMeasurementsDataBlock;		// list of variable measurements
} TGsmClarifyChannelDataBlock;

typedef struct SGsmClarifyResponse
{
	uint32 status;								// Status code
	uint32 loopCount;							// Loop count
	uint32 band;								// Band code associated with this response
	uint32 numberOfChannels;					// Number of channels in the response
    TGsmClarifyChannelDataBlock* pDataBlock;	// List of GSM Clarify Data Block
} TGsmClarifyResponse;
	
#ifdef __cplusplus
} // extern "C"
#endif

#endif // __PCTEL_GSM_CLARIFY_TYPES_091CBDA1_FC8E_4156_93DC_E8D4E874767A_H__