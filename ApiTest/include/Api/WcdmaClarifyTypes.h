#ifndef __PCTEL_WCDMA_CLARIFY_TYPES_7D0FB016_901B_4273_B3DB_ED894B9D8FB6_H__
#define __PCTEL_WCDMA_CLARIFY_TYPES_7D0FB016_901B_4273_B3DB_ED894B9D8FB6_H__

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SWcdmaClarifyPilotDataBlock
{
	uint16 pilotId;								// Pilot number
	uint8  pilotStatus;							// Pilot status
	uint8  pilotAssistInfo;						// Pilot assist info
												// Bit0 : New Pilot Indicator
												//		 1 - New or discontinuous pilot		
												//		 0 - Same pilot as previous one with same Id
												// Bit4-Bit1 : Unique Id for this pilot
												// Bit7-Bit5 : Reserved

	uint32 clarifyDataLength;					// Clarify data length in bytes - up to 46 bytes
	uint8* pClarifyData;						// Pointer to Clarify data
} TWcdmaClarifyPilotDataBlock;

typedef struct SWcdmaClarifyResponse
{
	uint32 status;								// Status code
	uint32 loopCount;							// Loop count
	uint32 band;								// Band code associated with this response
	
	uint16 channel;								// Channel number
	uint16 channelStylecode;					// Channel style
	float io;									// Wide band channel power in dBm
	uint16 dataMode;							// Data mode

	uint16 numberOfPilotDataBlocks;
	TWcdmaClarifyPilotDataBlock* pDataBlock;	// List of pilot data blocks
} TWcdmaClarifyResponse;

#ifdef __cplusplus
} // extern "C"
#endif

#endif // __PCTEL_WCDMA_CLARIFY_TYPES_7D0FB016_901B_4273_B3DB_ED894B9D8FB6_H__