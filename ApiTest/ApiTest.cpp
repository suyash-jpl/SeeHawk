// ApiTest.cpp : Defines the entry point for the console application.
//
#include "stdafx.h"
#include "ApiTest.h"

///////////////////////////////////////////////////////////////////////////////////////
//			Main - Entry point
///////////////////////////////////////////////////////////////////////////////////////

int _tmain(int argc, char* argv[])
{
	int scanId; 

	// create scan request object
	TScanRequest* tScanRequest = new TScanRequest;

	// create device capacity object
	TDeviceCapacity tDeviceCapacity;
	tDeviceCapacity.slotsRemaining = 0;
	tDeviceCapacity.slotsUsed = 0; 

	if (argc == 1)
	{
		Usage();
		printf("Press Enter to exit\n");
		getchar();
		return -1;
	}
	
	// create scan request based on selection
	switch(tolower(*argv[1]))
	{
		case 'p':
			printf("Sending Top N Pilot scan request\n");
			SendTopNPilot(scanId, &tScanRequest );
			break;
		case 'r':
			printf("Sending RSSI scan request\n");
			SendRSSI(scanId, &tScanRequest );
			break;
		case 'e':
			printf("Sending EPS scan request\n");
			SendEPS(scanId, &tScanRequest );
			break;
		case 's':
			printf("Sending Spectrum Analysis scan request\n");
			SendSA(scanId, &tScanRequest );
			break;
		case 'c':
			printf("Sending Color Code scan request\n");
			SendColorCode(scanId, &tScanRequest );
			break;
		case 'n':
			printf("Sending Enhanced Top N Signal scan request\n");
			SendETopNSignal(scanId, &tScanRequest );
			break;
		case 'q':
			printf("Sending Quick Top N Signal scan request\n");
			SendQuickTopNSignal(scanId, &tScanRequest );
			break;
		case 'b':
			printf("Sending nr Mx Blind Scan scan request\n");
			SendMxBlindScan(scanId, &tScanRequest, true);
			break;
		case 'l':
			printf("Sending LTE Mx Blind Scan scan request\n");
			SendMxBlindScan(scanId, &tScanRequest, false);
			break;
		case 'i':
			printf("Sending Top N NB-IoT Signal scan request\n");
			SendTopNNBIoTSignalScan(scanId, &tScanRequest);
			break;
		case 't':
			printf("Sending nr Top N Signal scan request\n");
			SendNrTopNSignalScan(scanId, &tScanRequest);
			break;
		case '2':
			printf("Sending P25 Decode Scan request\n");
			SendP25DecodeScan(scanId, &tScanRequest);
			break;
		case 'd':
			printf("Sending DMR Decode Scan request\n");
			SendDmrDecodeScan(scanId, &tScanRequest);
			break;
		case 'a':
			printf("Sending TETRA Decode Scan request\n");
			SendTetraDecodeScan(scanId, &tScanRequest);
			break;
		case 'u':
			printf("Sending P25 UL Decode scan request\n");
			SendP25ULDecode(scanId, &tScanRequest);
			break;
		case 'h':
			Usage();
			return 1;
		default:
			printf("Unknown request\n");
			return -1;
	}
  
	// initialize API
	printf("InitializeAPI...\n");
	InitializeAPI();

	// get devices attached to system
	size_t count = 0;
	int* deviceIdArray;
	printf("GetKnownDevices...\n");
	GetKnownDevices(true, &count, &deviceIdArray);

	if (count == 0)
	{
		// Doesn't answer the first time...
		printf("GetKnownDevices once again...\n");
		GetKnownDevices(true, &count, &deviceIdArray);
	}

	if (count == 0)
	{
		printf("Fail to connect to device\n");
	}
	else // We are connected to the first scanner found
	{
		// get device information
		TDeviceInfo* pDeviceInfo = NULL;
		printf("GetDeviceInfo...\n");
		GetDeviceInfo(deviceIdArray[0], &pDeviceInfo);

		if (pDeviceInfo != NULL )
		{
			// initialize the device using the device id
			int deviceId = pDeviceInfo->deviceId;
			InitDevice(deviceId);

			// validate the deviced is connected
			if (IsDeviceConnected(deviceId) )
			{
				// Add scan data callback
				printf("Add Scan callback\n");
				int callbackId = 0;    
				if (AddScanDataCallback(deviceId, scanId, (ScanDataCallback) &TestScanDataCallback, 
					NULL, &callbackId)!= eStatus_Success )
				{
					printf("Fail to add call back function to API");
					return -1;
				}

				//
				//		Use of Scan Scampling Feature Examples
				//
				/*	 If Scan Sampling is desitred look at commented out TScanScampling examples below.
					 For complete details refer to the Mx/Mxflex/IBflex Product reference:
					 Message Definitions -> Message Element Definitions -> Scan Sampling

					TScanSampling tScanSampling;	// If Scan Scamplilng feature is desired

					 Note for IBflex this will only work with Enhanced Power Scan (EPS)
					 create scan sampling object if average and standard deviation are desired:

					tScanSampling.mode.useMinimalReporting = 0;
					tScanSampling.mode.getAverage = 1;
					tScanSampling.mode.getMinimum = 0;
					tScanSampling.mode.getMaximum = 0;
					tScanSampling.mode.getStandardDeviation = 1;
					tScanSampling.mode.getMedian = 0;
					tScanSampling.triggerType =  eScanSampling_Counts;
					tScanSampling.triggerValue = 4;	// Allowed values are 1, 2, 4, 8, and 19

					 Note this will only work with IBflex.  Should work with all scans
					 create scan sampling object if time sampling is desired:

					tScanSampling.mode.useMinimalReporting = 1;
					tScanSampling.mode.getAverage = 0;
					tScanSampling.mode.getMinimum = 0;
					tScanSampling.mode.getMaximum = 0;
					tScanSampling.mode.getStandardDeviation = 0;
					tScanSampling.mode.getMedian = 0;
					tScanSampling.triggerType =  eScanSampling_Counts;
					tScanSampling.triggerValue = 200;	// will sample every 200 milliseconds, values must be multiples of 100 ms
				*/
				//
				//		End Scan Scampling Feature Examples
				//

				printf("Starting Scan...Press enter to quit\n");
				
				// Run Scan where Scan Sampling feature is not used (this parameter should be set to NULL if not used)
				TApiStatus status = RunScan(
					deviceId,					// deviceId
					scanId,						// scanId
					eScanMode_Auto,				// scan mode auto (results come until stop issued)		
					tScanRequest,				// the scan request object for desired can configuration
					/*&tScanSampling*/NULL,		// use NULL for TScanScapling object unless its features are required
					&tDeviceCapacity);			// OUT parameter for remaiining device capacity

				if (status == eStatus_Success)
				{
					printf("Running Scan...\n");
					printf("Slots: %d\n", tDeviceCapacity.slotsRemaining);
				}
				else
				{
					printf("Scan failed with error: %d press enter to quit\n", status);
				}  
	
				// Clean up request object
				switch (tScanRequest->type)
				{
					// RSSI scan
					case eScanType_RssiChannel:
						delete [] tScanRequest->request.pRssiCh->channels.pChannels;
						delete tScanRequest->request.pRssiCh;
						break;

					// Spectrum Analysis scan
					case eScanType_SpectrumAnalysis:
						delete tScanRequest->request.pSA; 
						break;

					// Top N Pilot scan
					case eScanType_TopNPilot:
						delete [] tScanRequest->request.pTopNPilot->dataModes.pDataModes; 
						delete [] tScanRequest->request.pTopNPilot->channels.pChannels;
						delete tScanRequest->request.pTopNPilot;
						break;

					// Color Code scan
					case eScanType_ColorCode:
						delete [] tScanRequest->request.pColorCode->channels.pChannels;
						delete [] tScanRequest->request.pColorCode->dataModes.pDataModes;
						delete tScanRequest->request.pColorCode;
						break;

					// EPS scan
					case eScanType_EnhancedPowerScan:
						delete tScanRequest->request.pEps->channelOrFrequency.data.frequencyList.pFrequencies;
						delete tScanRequest->request.pEps;
						break;

					// Enhanced Top N Signal scan
					case eScanType_eTopNSignal:
						delete [] tScanRequest->request.peTopNSignal->channelOrFrequency.data.channelList.pChannels;
						delete tScanRequest->request.peTopNSignal->eTopNSignalRequest.pNumberOfRxAntennaPorts;
						delete tScanRequest->request.peTopNSignal->eTopNSignalRequest.pNumberOfTxAntennaPorts;
						delete tScanRequest->request.peTopNSignal->eTopNSignalRequest.pCyclicPrefix;
						delete [] tScanRequest->request.peTopNSignal->pSyncRequest->dataModes.pDataModes;
						delete tScanRequest->request.peTopNSignal->pSyncRequest;
						delete [] tScanRequest->request.peTopNSignal->pRefRequest->dataModes.pDataModes;
						delete tScanRequest->request.peTopNSignal->pRefRequest;
						delete tScanRequest->request.peTopNSignal;
						break;

					// Mx Blind scan
					case eScanType_MxBlindScan:
						delete tScanRequest->request.pMxBlindScan->pRequestParameters[0].pResponseMode;
						delete [] tScanRequest->request.pMxBlindScan->pRequestParameters[0].pDataModes;
						delete tScanRequest->request.pMxBlindScan->pRequestParameters[0].pBandList[0].pChannelStyle;
						delete tScanRequest->request.pMxBlindScan->pRequestParameters[0].pBandList[0].pChannelization;
						delete [] tScanRequest->request.pMxBlindScan->pRequestParameters[0].pBandList;
						delete [] tScanRequest->request.pMxBlindScan->pRequestParameters[0].pThresholds;
						delete [] tScanRequest->request.pMxBlindScan->pRequestParameters;
						delete tScanRequest->request.pMxBlindScan;
						break;

					// Top N NB-IoT Signal scan
					case eScanType_TopNNBIoTSignal:
						if (tScanRequest->request.pTopNNBIoTSignal->pStandardChannelOrFrequency != NULL)
						{
							if (tScanRequest->request.pTopNNBIoTSignal->pStandardChannelOrFrequency->isChannel)
							{
								delete tScanRequest->request.pTopNNBIoTSignal->pStandardChannelOrFrequency->chanFreq.pChannel;
							}
							else
							{
								delete tScanRequest->request.pTopNNBIoTSignal->pStandardChannelOrFrequency->chanFreq.pFrequency;
							}
							delete tScanRequest->request.pTopNNBIoTSignal->pStandardChannelOrFrequency;
						}

						if (tScanRequest->request.pTopNNBIoTSignal->pIblockTypes != NULL)
						{
							delete tScanRequest->request.pTopNNBIoTSignal->pIblockTypes;
						}
							
						if (tScanRequest->request.pTopNNBIoTSignal->pNumberOfTxAntennaPorts)
						{
							delete tScanRequest->request.pTopNNBIoTSignal->pNumberOfTxAntennaPorts;
						}

						if (tScanRequest->request.pTopNNBIoTSignal->pSubFramePatterns != NULL)
						{
							delete tScanRequest->request.pTopNNBIoTSignal->pSubFramePatterns;
						}	
						break;

					case eScanType_NrTopNSignal:
						delete tScanRequest->request.pNrTopNSignal->channelOrFrequency.channelOrFrequency.chanFreq.pChannel;
						delete[] tScanRequest->request.pNrTopNSignal->dataModes.pDataModes;
						delete tScanRequest->request.pNrTopNSignal;
						break;

					default:
						break;
				}

				// Delete the main request
				delete tScanRequest;

				// wait until user input to stop scan
				getchar(); 

				// Stop scan
				printf("Stop scan\n");
				uint32 slotsRemaining = 0;
				StopScan (deviceId, scanId, &slotsRemaining);

				// Remove callback function
				printf("RemoveScanDataCallback...\n");
				RemoveScanDataCallback(&deviceId, NULL, NULL);

				// Dispose device
				printf("DisposeDevice...\n");
				DisposeDevice(deviceId);
			}

			// deallocate memory for device info
			ApiFreeMemory(pDeviceInfo);
		}
	}
   
	if (outfile.is_open())
		outfile.close();

	printf("Press Enter to exit\n");
	getchar();
	
	// Dispose API
	DisposeAPI();
	
	return 1;
}

///////////////////////////////////////////////////////////////////////////////////////
//			Parameter Usage
///////////////////////////////////////////////////////////////////////////////////////

void Usage()
{
	printf("Please choose a scan request:\n");
	printf("Enter P or p for Top N Pilot scan request\n");
	printf("Enter R or r for RSSI scan request\n");
	printf("Enter E or e for EPS scan request\n");
	printf("Enter S or s for Spectrum Analysis scan request\n");
	printf("Enter C or c for Color Code scan request\n");
	printf("Enter N or n for Enhanced Top N Signal scan request\n");
	printf("Enter Q or q for Quick Top N Signal scan request\n");
	printf("Enter B or b for nr Mx Blind Scan scan request\n");
	printf("Enter L or l for LTE Mx Blind Scan scan request\n");
	printf("Enter I or i for Top N NB-IoT Signal scan request\n");
	printf("Enter T or t for nr Top N Signal scan request\n");
	printf("Enter 2 for P25 Decode scan request\n");
	printf("Enter D or d for DMR Decode scan request\n");
	printf("Enter A or a for TETRA Decode scan request\n");
	printf("Enter U or u for P25 UL Decode scan request\n");
	printf("Enter H or h for help command\n");
	printf("Enter return for stop and exit application\n");
}

///////////////////////////////////////////////////////////////////////////////////////
//			Scan Data Request Handling
///////////////////////////////////////////////////////////////////////////////////////

// function to create Top N Pilot request
void SendTopNPilot(int& scanId, TScanRequest **scanReq)
{
	PrintOut = OutputFilePrompt("TopNPilot.txt");

	TTopNPilotRequest *topNPilotReq = new TTopNPilotRequest;
	scanId = 1;

	topNPilotReq->numberOfPilots = 16;
	topNPilotReq->dataModes.numberOfDataModes = 1;
	topNPilotReq->dataModes.pDataModes = new uint32[1];
	topNPilotReq->dataModes.pDataModes[0] = 1;

	topNPilotReq->channels.protocolCode = 0x0004;		// WCDMA
	topNPilotReq->channels.bandCode = 0x0100;
	topNPilotReq->channels.numberOfChannels = 1;
	topNPilotReq->channels.pChannels = new TChannel[1];
	topNPilotReq->channels.pChannels[0].channelStyleCode = 0;
	topNPilotReq->channels.pChannels[0].channelId = 4384;

	topNPilotReq->timeOffset = 0;
	topNPilotReq->correlationTaps = 8;
	topNPilotReq->timingMode = 0;
	topNPilotReq->chipWindowSize = 0;
	topNPilotReq->pnThreshold = -30;
	// added in Master API version 1.2.0.0
	topNPilotReq->dwellingTime = 20;
	topNPilotReq->layer3MsgType.numL3MsgTypes = 0;			
	topNPilotReq->layer3MsgType.pL3MsgTypeList = NULL;		

	(*scanReq)->pReserved = 0;
	(*scanReq)->type = eScanType_TopNPilot;
	(*scanReq)->request.pTopNPilot = topNPilotReq;             
}

// function to create EPS request
void SendEPS(int& scanId, TScanRequest **scanReq)
{ 
	PrintOut = OutputFilePrompt("EPS.txt");

	scanId = 2;
	TEnhancedPowerScanRequest *epsReq = new TEnhancedPowerScanRequest;
	epsReq->epsFlags = 0;
	epsReq->frequencyStepSize = 100;
	epsReq->measurementWindow = 0;
	epsReq->numberOfBins = 10;
	epsReq->resolutionBW = 100;
	epsReq->timingPeriodMark = 1;
	epsReq->timingPeriodMarkOffset = 0;
	epsReq->channelOrFrequency.channelSpecified = false;
	epsReq->channelOrFrequency.data.frequencyList.bandCode = 0x0200;			// 
	epsReq->channelOrFrequency.data.frequencyList.numberOfFrequencies =1;

	TFrequency *frequency = new TFrequency[1];
	frequency[0].frequency = 1932000000;
	frequency[0].bandwidthCode = 0;
	epsReq->channelOrFrequency.data.frequencyList.pFrequencies = frequency;

	epsReq->pTimeUnit = NULL;
	epsReq->pReserved = NULL;

	(*scanReq)->pReserved = 0;
	(*scanReq)->type = eScanType_EnhancedPowerScan;
	(*scanReq)->request.pEps = epsReq; 
}

// function to create E Top N Signal request
void SendETopNSignal(int& scanId, TScanRequest **scanReq)
{
	PrintOut = OutputFilePrompt("ETopNSignal.txt");

	scanId = 3;
	TEnhancedTopNSignalScanRequest *ETopNscanReq = new TEnhancedTopNSignalScanRequest;
	TEnhancedTopNSignalSyncRequestElement *synReqElement = new TEnhancedTopNSignalSyncRequestElement;
	TEnhancedTopNSignalRefRequestElement *refReqElement = new TEnhancedTopNSignalRefRequestElement;

	// sync request
	synReqElement->measurementThreshold = -150.0;
	synReqElement->operationalMode = 9;
	synReqElement->dataModes.numberOfDataModes = 1;           
	synReqElement->dataModes.pDataModes = new uint32[1];
	synReqElement->dataModes.pDataModes[0] = 13;							// sync combo
	// added in Master API version 1.2.0.0
	synReqElement->pDwellingTime = 0;
	synReqElement->numIblockTypes = 0;
	synReqElement->pIblockTypes = NULL;

	// ref request
	refReqElement->measurementThreshold = -150.0;
	refReqElement->operationalMode = 9;
	refReqElement->pSubBandConfig = 0;										// no subband
	refReqElement->dataModes.numberOfDataModes = 1;
	refReqElement->dataModes.pDataModes = new uint32[1];
	refReqElement->dataModes.pDataModes[0] = 18;							// wide band combo

	// channel list
	ETopNscanReq->channelOrFrequency.channelSpecified = true;
	ETopNscanReq->channelOrFrequency.data.channelList.protocolCode = 0x000A;			// LTE
	ETopNscanReq->channelOrFrequency.data.channelList.bandCode = 0x1010;				// upper 700 C
	ETopNscanReq->channelOrFrequency.data.channelList.numberOfChannels = 1;
	ETopNscanReq->channelOrFrequency.data.channelList.pChannels = new TChannel[1];
	ETopNscanReq->channelOrFrequency.data.channelList.pChannels->channelId = 5230;
	ETopNscanReq->channelOrFrequency.data.channelList.pChannels->channelStyleCode = 4;	// 10MHz

	// freq list
	//ETopNscanReq->channelOrFrequency.channelSpecified = false;
	//ETopNscanReq->channelOrFrequency.data.frequencyList.bandCode = 0x1010; 
	//ETopNscanReq->channelOrFrequency.data.frequencyList.numberOfFrequencies = 1;
	//ETopNscanReq->channelOrFrequency.data.frequencyList.pFrequencies = new TFrequency[1];
	//ETopNscanReq->channelOrFrequency.data.frequencyList.pFrequencies->frequency = 751 * 1000 * 1000;
	//ETopNscanReq->channelOrFrequency.data.frequencyList.pFrequencies->bandwidthCode = 0x1A; // 10MHz


	ETopNscanReq->eTopNSignalRequest.pCyclicPrefix = new uint8;
	*(ETopNscanReq->eTopNSignalRequest.pCyclicPrefix) = 0;					// auto
	ETopNscanReq->eTopNSignalRequest.pNumberOfTxAntennaPorts = new uint8;
	*(ETopNscanReq->eTopNSignalRequest.pNumberOfTxAntennaPorts) = 0;		// auto
	ETopNscanReq->eTopNSignalRequest.pNumberOfRxAntennaPorts = new uint8;
	*(ETopNscanReq->eTopNSignalRequest.pNumberOfRxAntennaPorts) = 1;
	ETopNscanReq->eTopNSignalRequest.carrierRssiThreshold =  -120;
	ETopNscanReq->eTopNSignalRequest.numberOfSignals = 8;

	// pSignalMode - New in API version 1.9.1.0
	ETopNscanReq->eTopNSignalRequest.pSignalMode = NULL;

	ETopNscanReq->pRefRequest = refReqElement;
	ETopNscanReq->pSyncRequest = synReqElement;

	(*scanReq)->pReserved = 0;
	(*scanReq)->type = eScanType_eTopNSignal;
	(*scanReq)->request.peTopNSignal = ETopNscanReq;
}

// function to create Quick Top N Signal request
void SendQuickTopNSignal(int& scanId, TScanRequest **scanReq)
{
    PrintOut = OutputFilePrompt("QuickTopNSignal.txt");
 
    scanId = 3;
    TQuickTopNSignalScanRequest *QuickTopNscanReq = new TQuickTopNSignalScanRequest;
 
    QuickTopNscanReq->dataModes.numberOfDataModes = 2;
    QuickTopNscanReq->dataModes.pDataModes = new uint32[2];
    QuickTopNscanReq->dataModes.pDataModes[0] = 13;
    QuickTopNscanReq->dataModes.pDataModes[1] = 18;
 
    // channel list
    QuickTopNscanReq->channelOrFrequency.protocolCode = 0x000E;                                           // LTE LAA
    QuickTopNscanReq->channelOrFrequency.bandCode = 0x3A03;
	// TRUE for frequency, FALSE for channel
#if FALSE
    QuickTopNscanReq->channelOrFrequency.channelOrFrequency.isChannel = false;
    QuickTopNscanReq->channelOrFrequency.channelOrFrequency.chanFreq.pFrequency = new TFrequency;
    QuickTopNscanReq->channelOrFrequency.channelOrFrequency.chanFreq.pFrequency->frequency = 5820500000;
    QuickTopNscanReq->channelOrFrequency.channelOrFrequency.chanFreq.pFrequency->bandwidthCode = 0x1C;
#else
	QuickTopNscanReq->channelOrFrequency.channelOrFrequency.isChannel = true;
    QuickTopNscanReq->channelOrFrequency.channelOrFrequency.chanFreq.pChannel = new TChannel;
    QuickTopNscanReq->channelOrFrequency.channelOrFrequency.chanFreq.pChannel->channelId = 53495;
    QuickTopNscanReq->channelOrFrequency.channelOrFrequency.chanFreq.pChannel->channelStyleCode = 6;
#endif

    QuickTopNscanReq->pCyclicPrefix = new uint32;
    *(QuickTopNscanReq->pCyclicPrefix) = 1;                                                                              // auto
    QuickTopNscanReq->pNumberOfTxAntennaPorts = new uint32;
    *(QuickTopNscanReq->pNumberOfTxAntennaPorts) = 0;                 // auto
    QuickTopNscanReq->carrierRssiThreshold =  -120;
    QuickTopNscanReq->numberOfSignals = 10;
    QuickTopNscanReq->measurementMode = 0;
    QuickTopNscanReq->sortingDataMode = 1;
    QuickTopNscanReq->t_f_RSSIMatrixFlag = 0;
    QuickTopNscanReq->subframeDataBlockFlag = 0;
 
    (*scanReq)->pReserved = 0;
    (*scanReq)->type = eScanType_QuickTopNSignal;

	(*scanReq)->request.pQuickTopNSignal = QuickTopNscanReq;
}

// function to create Color Code request
void SendColorCode(int& scanId, TScanRequest **scanReq)
{
	PrintOut = OutputFilePrompt("ColorCode.txt");

	scanId = 4;
	TColorCodeRequest *ccReq = new TColorCodeRequest;
	TChannel *ch = new TChannel[1];
	ch[0].channelId = 128;
	ch[0].channelStyleCode = 0;	
	ccReq->channels.bandCode = 256;						// US Cellular
	ccReq->channels.protocolCode = 1;					// GSM
	ccReq->channels.numberOfChannels = 1;
	ccReq->channels.pChannels = ch;
	ccReq->collectionMode = 0;
	ccReq->pControlChannelMessages = 0;
	ccReq->dwellingTime = 0;
	ccReq->enableMultipleColorCode = 0;
	ccReq->rssiThreshold = -115.00;
	ccReq->useStackMode = 0;		
	ccReq->dataModes.numberOfDataModes = 1;
	ccReq->dataModes.pDataModes = new uint32[1];
	ccReq->dataModes.pDataModes[0] = 2;					// color code
	ccReq->numChanRet = 1;

	(*scanReq)->pReserved = 0;
	(*scanReq)->type = eScanType_ColorCode;
	(*scanReq)->request.pColorCode = ccReq;
}

// function to create Spectrum Analysis request
void SendSA(int& scanId, TScanRequest **scanReq)
{
	PrintOut = OutputFilePrompt("SpectrumAnalysis.txt");

	scanId = 5;
	TSpectrumAnalysisRequest* saReq;
	saReq = new TSpectrumAnalysisRequest;
	saReq->numberOfBins = 100;
	saReq->numberOfSweeps = 1;
	saReq->resolutionBandwidth = 80000;		// 80 kHz
	saReq->bandCode = 0x0200;				// PCS
	saReq->startFrequency = 1929900000;		// 1929.9 MHz

	(*scanReq)->pReserved = 0;
	(*scanReq)->type = eScanType_SpectrumAnalysis;
	(*scanReq)->request.pSA = saReq;  
}

// function to create RSSI request
void SendRSSI(int& scanId, TScanRequest **scanReq)
{
	PrintOut = OutputFilePrompt("RSSI.txt");
		
	TChannel *channels = new TChannel[2];
	channels[0].channelId = 512;
	channels[0].channelStyleCode = 0;		
	channels[1].channelId = 513;
	channels[1].channelStyleCode = 0;		
	scanId = 6;
	TRssiChannelRequest *rssiReq = new TRssiChannelRequest();
	rssiReq->channels.bandCode = 0x0200;			// PCS
	rssiReq->channels.protocolCode = 0x0004;		// WCDMA
	rssiReq->channels.numberOfChannels = 2;
	rssiReq->channels.pChannels = channels;
	rssiReq->useStackMode = false;

	(*scanReq)->pReserved = 0;
	(*scanReq)->type = eScanType_RssiChannel;
	(*scanReq)->request.pRssiCh = rssiReq;  
} 

// function to create MX Blind scan request
void SendMxBlindScan(int& scanId, TScanRequest **scanReq, bool isNr)
{
	scanId = 7;

	TMxBlindScanRequest* bsReq = new TMxBlindScanRequest();
	memset(bsReq, 0, sizeof(TMxBlindScanRequest));
	bsReq->numberOfProtocols = 1;
	bsReq->pRequestParameters = new TMxBlindScanRequestElement[1];
	memset(bsReq->pRequestParameters, 0, sizeof(TMxBlindScanRequestElement));

	if (isNr)
	{
		bsReq->pRequestParameters[0].protocol = 0x000F;		// NR

		bsReq->pRequestParameters[0].numberOfIds = 5;
		bsReq->pRequestParameters[0].numberOfThresholds = 1;
		bsReq->pRequestParameters[0].pThresholds = new TThreshold[1];
		bsReq->pRequestParameters[0].pThresholds[0].type = 0;			// RSSI threshold
		bsReq->pRequestParameters[0].pThresholds[0].value = -120;

		bsReq->pRequestParameters[0].numberOfBands = 1;
		bsReq->pRequestParameters[0].pBandList = new TBandParameters[1];
		bsReq->pRequestParameters[0].pBandList[0].band = 0x0005;		// n5
		bsReq->pRequestParameters[0].pBandList[0].pChannelization = new uint32(0);
		bsReq->pRequestParameters[0].pBandList[0].pChannelStyle = new uint32(18);

		// Data modes
		bsReq->pRequestParameters[0].numberOfDataModes = 2;
		bsReq->pRequestParameters[0].pDataModes = new uint32[2];
		bsReq->pRequestParameters[0].pDataModes[0] = 13;
		bsReq->pRequestParameters[0].pDataModes[1] = 14;

		bsReq->pRequestParameters[0].pResponseMode = new uint32(0); 	// return channel

		//bsReq->pRequestParameters[0].pSubcarrierSpacing = new uint32(0); // Autodetect (Gflex only).  Need to use specific value for non-Gflex
		bsReq->pRequestParameters[0].pSubcarrierSpacing = new uint32(1);

		// i-Blocks 
		bsReq->pRequestParameters[0].numIblockTypes = 2;
		bsReq->pRequestParameters[0].pIblockTypes = new eIblockType[2];
		bsReq->pRequestParameters[0].pIblockTypes[0] = eIblockMib;
		bsReq->pRequestParameters[0].pIblockTypes[1] = eIblockSib1;

		/*
		// Use if defining a channel or frequency to scan
		SSingleChannelOrFrequency *ss = new SSingleChannelOrFrequency;
	
		ss->isChannel = true;
		ss->chanFreq.pChannel = new TChannel;
		ss->chanFreq.pChannel->channelId = 640586;
		ss->chanFreq.pChannel->channelStyleCode = 3;
		ss->isChannel = false;
		ss->chanFreq.pFrequency = new TFrequency;
		ss->chanFreq.pFrequency->bandwidthCode = 3;
		ss->chanFreq.pFrequency->frequency = 3608790000;
		bsReq->pRequestParameters[0].pNrArfcnOrFref = ss;
		*/

		bsReq->pRequestParameters[0].pMeasurementMode = new uint32(3);	// Cell-Defining SSB

		bsReq->pRequestParameters[0].pSsbPeriod = new uint32(20);

		bsReq->pRequestParameters[0].pL3ReportingMode = new uint32(0);		// Continuous
	}
	else
	{
		bsReq->pRequestParameters[0].protocol = 0x000A;		// LTE
		bsReq->pRequestParameters[0].numberOfIds = 3;
		bsReq->pRequestParameters[0].numberOfThresholds = 1;
		bsReq->pRequestParameters[0].pThresholds = new TThreshold[1];
		bsReq->pRequestParameters[0].pThresholds[0].type = 0;			// RSSI threshold
		bsReq->pRequestParameters[0].pThresholds[0].value = -120;

		bsReq->pRequestParameters[0].numberOfBands = 1;
		bsReq->pRequestParameters[0].pBandList = new TBandParameters[1];
		bsReq->pRequestParameters[0].pBandList[0].band = 0x0700;		// upper 700 C
		bsReq->pRequestParameters[0].pBandList[0].pChannelization = new uint32(0);
		bsReq->pRequestParameters[0].pBandList[0].pChannelStyle = new uint32(0);	// 5MHz

		bsReq->pRequestParameters[0].numberOfDataModes = 2;
		bsReq->pRequestParameters[0].pDataModes = new uint32[2];
		bsReq->pRequestParameters[0].pDataModes[0] = 18;				// REF wideband.
		bsReq->pRequestParameters[0].pDataModes[1] = 14;				// SIB_MIB

		bsReq->pRequestParameters[0].pResponseMode = new uint32(0);		// return channel

		bsReq->pRequestParameters[0].pMeasurementMode = new uint32(0);
		
		bsReq->pRequestParameters[0].pL3ReportingMode = 0;		// Continuous
	}

	bsReq->pRequestParameters[0].pSignalMode = NULL;

	bsReq->pRequestParameters[0].pMobileMeasurement = new bool(false);

	(*scanReq)->pReserved = 0;
	(*scanReq)->type = eScanType_MxBlindScan;
	(*scanReq)->request.pMxBlindScan = bsReq;  
}

// function to create Top N NB-IoT Signal request
void SendTopNNBIoTSignalScan(int& scanId, TScanRequest **scanReq)
{
	PrintOut = OutputFilePrompt("TopNNBIoTSignal.txt");

	scanId = 8;
	TTopNNBIoTSignalScanRequest *pTopNNBIoT = new TTopNNBIoTSignalScanRequest();
	// set up protocol, band, and NB-IoT channel to scan
	pTopNNBIoT->nBIoTChannelOrFrequency.bandCode = 4112;
	pTopNNBIoT->nBIoTChannelOrFrequency.protocolCode = 10;
	pTopNNBIoT->nBIoTChannelOrFrequency.channelOrFrequency.isChannel = true;
	pTopNNBIoT->nBIoTChannelOrFrequency.channelOrFrequency.chanFreq.pChannel = new TChannel();
	pTopNNBIoT->nBIoTChannelOrFrequency.channelOrFrequency.chanFreq.pChannel->channelId	= 5230;
	pTopNNBIoT->nBIoTChannelOrFrequency.channelOrFrequency.chanFreq.pChannel->channelStyleCode = 9;
	pTopNNBIoT->numberOfSignals = 4;

	// let scanner decide number of TX Antenna ports
	pTopNNBIoT->pNumberOfTxAntennaPorts = NULL;

	// Set RSSi threshold to -120 dBm
	pTopNNBIoT->carrierRssiThreshold = -120.0;

	// set operation mode to standalone
	pTopNNBIoT->operationMode = 0;

	// set sorting mode for ref rp
	pTopNNBIoT->sortingDataMode = 1;

	// set datamode to Sync and Ref (no Layer 3, no RF Path)
	pTopNNBIoT->dataModes.numberOfDataModes = 2;
	pTopNNBIoT->dataModes.pDataModes = new uint32[2];
	pTopNNBIoT->dataModes.pDataModes[0] = 13; // sync
	pTopNNBIoT->dataModes.pDataModes[1] = 18; // ref

	// Since we are in standalone mode, no need for Standard LTE Signal Channel
	pTopNNBIoT->pStandardChannelOrFrequency = NULL;

	// Include a just one subframe pattern.
	pTopNNBIoT->subFramePatternPeriod = 1;
	pTopNNBIoT->numSubFramePatterns = 1;

	// Add pattern 1,0,0,0,1,0,0,0,0,1  (subframes 0, 4, and 9)
	pTopNNBIoT->pSubFramePatterns = new uint32[10];
	pTopNNBIoT->pSubFramePatterns[0] = 1;
	pTopNNBIoT->pSubFramePatterns[1] = 0;
	pTopNNBIoT->pSubFramePatterns[2] = 0;
	pTopNNBIoT->pSubFramePatterns[3] = 0;
	pTopNNBIoT->pSubFramePatterns[4] = 1;
	pTopNNBIoT->pSubFramePatterns[5] = 0;
	pTopNNBIoT->pSubFramePatterns[6] = 0;
	pTopNNBIoT->pSubFramePatterns[7] = 0;
	pTopNNBIoT->pSubFramePatterns[8] = 0;
	pTopNNBIoT->pSubFramePatterns[9] = 1;

	// Since Layer 3 is not supported (yet) set Iblocks to NULL
	pTopNNBIoT->numIblockTypes = 0;
	pTopNNBIoT->pIblockTypes = NULL;

	// Add request to top-level scan object
	(*scanReq)->pReserved = 0;
	(*scanReq)->type = eScanType_TopNNBIoTSignal;
	(*scanReq)->request.pTopNNBIoTSignal = pTopNNBIoT;  
}

// function to create nr Top N Signal request
void SendNrTopNSignalScan(int& scanId, TScanRequest **scanReq)
{
	PrintOut = OutputFilePrompt("nrTopNSignal.txt");

	scanId = 9;
	TNrTopNSignalScanRequest *pNrTopN = new TNrTopNSignalScanRequest();
	// set up protocol, band, and nr channel to scan
	pNrTopN->channelOrFrequency.bandCode = 0x260;
	pNrTopN->channelOrFrequency.protocolCode = 15;
	pNrTopN->channelOrFrequency.channelOrFrequency.isChannel = true;
	pNrTopN->channelOrFrequency.channelOrFrequency.chanFreq.pChannel = new TChannel();

	pNrTopN->channelOrFrequency.channelOrFrequency.chanFreq.pChannel->channelId	= 2266667;
	pNrTopN->channelOrFrequency.channelOrFrequency.chanFreq.pChannel->channelStyleCode = 1;

	// set datamode to SS Info
	pNrTopN->dataModes.numberOfDataModes = 2;
	pNrTopN->dataModes.pDataModes = new uint32[pNrTopN->dataModes.numberOfDataModes];
	pNrTopN->dataModes.pDataModes[0] = 13; // SSS
	pNrTopN->dataModes.pDataModes[1] = 14; // SCH_MIB_SIB
	
	pNrTopN->numberOfSsBursts = 2;
	pNrTopN->mobilityMode = 0; 
	pNrTopN->subcarrierSpacing = 13; 

	// Layer 3
	pNrTopN->numIblockTypes = 1;
	pNrTopN->pIblockTypes = new eIblockType[pNrTopN->numIblockTypes];
	pNrTopN->pIblockTypes[0] = eIblockMib;
	
	// Add request to top-level scan object
	(*scanReq)->pReserved = 0;
	(*scanReq)->type = eScanType_NrTopNSignal;
	(*scanReq)->request.pNrTopNSignal = pNrTopN;  
}

// function to create P25 Decode Scan request
void SendP25DecodeScan(int& scanId, TScanRequest **scanReq)
{
	PrintOut = OutputFilePrompt("p25DecodeScan.txt");

	scanId = 10;
	TP25DecodeScanRequest* p = new TP25DecodeScanRequest();

	p->protocol = 0x0D; // P25
	p->band = 15187;	// P25 Superband

	// Frequencies
	p->numberOfFrequencies = 2;

	byte* buffer = new byte[sizeof(TFrequency) * p->numberOfFrequencies];
	p->frequencies = reinterpret_cast<TFrequency*>(buffer);
	p->frequencies[0].frequency = 380125000;
	p->frequencies[0].bandwidthCode = 0;
	p->frequencies[1].frequency = 380475000;
	p->frequencies[1].bandwidthCode = 0;

	p->deploymentPhase = 1;
	p->controlOrTrafficChannel = 1;
	p->signalClassification = 1;

	// Data Modes
	p->dataModes.numberOfDataModes = 1;
	p->dataModes.pDataModes = new uint32[p->dataModes.numberOfDataModes];
	p->dataModes.pDataModes[0] = 0;

	// High Speed Flag
	p->pHighSpeed = new bool(false);
	
	// Add request to top-level scan object
	(*scanReq)->pReserved = 0;
	(*scanReq)->type = eScanType_P25DecodeScan;
	(*scanReq)->request.pP25DecodeScan = p;  
}

// function to create DMR Decode Scan request
void SendDmrDecodeScan(int& scanId, TScanRequest **scanReq)
{
	PrintOut = OutputFilePrompt("dmrDecodeScan.txt");

	scanId = 11;
	TDmrDecodeScanRequest* p = new TDmrDecodeScanRequest();

	p->protocol = 0x3d;	// DMR
	p->band = 15235;	// DMR/TETRA Superband

	// Frequencies
	p->numberOfFrequencies = 2;

	byte* buffer = new byte[sizeof(TFrequency) * p->numberOfFrequencies];
	p->frequencies = reinterpret_cast<TFrequency*>(buffer);
	p->frequencies[0].frequency = 580125000;
	p->frequencies[0].bandwidthCode = 0;
	p->frequencies[1].frequency = 580475000;
	p->frequencies[1].bandwidthCode = 0;

	// Data Modes
	p->dataModes.numberOfDataModes = 1;
	p->dataModes.pDataModes = new uint32[p->dataModes.numberOfDataModes];
	p->dataModes.pDataModes[0] = 0;

	// Add request to top-level scan object
	(*scanReq)->pReserved = 0;
	(*scanReq)->type = eScanType_DmrDecodeScan;
	(*scanReq)->request.pDmrDecodeScan = p;  
}

// function to create TETRA Decode Scan request
void SendTetraDecodeScan(int& scanId, TScanRequest **scanReq)
{
	PrintOut = OutputFilePrompt("tetraDecodeScan.txt");

	scanId = 12;
	TTetraDecodeScanRequest* p = new TTetraDecodeScanRequest();

	p->protocol = 0x1d;	// TETRA
	p->band = 15235;	// DMR/TETRA Superband

	// Frequencies
	p->numberOfFrequencies = 2;

	byte* buffer = new byte[sizeof(TFrequency) * p->numberOfFrequencies];
	p->frequencies = reinterpret_cast<TFrequency*>(buffer);
	p->frequencies[0].frequency = 580125000;
	p->frequencies[0].bandwidthCode = 0;
	p->frequencies[1].frequency = 580475000;
	p->frequencies[1].bandwidthCode = 0;

	// Data Modes
	p->dataModes.numberOfDataModes = 1;
	p->dataModes.pDataModes = new uint32[p->dataModes.numberOfDataModes];
	p->dataModes.pDataModes[0] = 0;

	// Add request to top-level scan object
	(*scanReq)->pReserved = 0;
	(*scanReq)->type = eScanType_TetraDecodeScan;
	(*scanReq)->request.pTetraDecodeScan = p;  
}

// function to create P25 UL Decode Scan request
void SendP25ULDecode(int& scanId, TScanRequest **scanReq)
{
	PrintOut = OutputFilePrompt("p25ULDecode.txt");

	scanId = 10;
	TP25ULDecodeRequest* p = new TP25ULDecodeRequest();

	p->protocol = 0x0D; // P25
	p->band = 15187;	// P25 Superband

	// Frequencies
	p->numberOfFrequencies = 2;

	byte* buffer = new byte[sizeof(TFrequency) * p->numberOfFrequencies];
	p->frequencies = reinterpret_cast<TFrequency*>(buffer);
	p->frequencies[0].frequency = 380125000;
	p->frequencies[0].bandwidthCode = 0;
	p->frequencies[1].frequency = 380475000;
	p->frequencies[1].bandwidthCode = 0;

	p->deploymentPhase = 1;
	p->signalClassification = 1;

	// Set Optional Mode 2 parameters
	p->pWacn = NULL;
	p->pSystemId = NULL;
	p->pColorCode = NULL;

	// Data Modes
	p->dataModes.numberOfDataModes = 1;
	p->dataModes.pDataModes = new uint32[p->dataModes.numberOfDataModes];
	p->dataModes.pDataModes[0] = 0;

	// Add request to top-level scan object
	(*scanReq)->pReserved = 0;
	(*scanReq)->type = eScanType_P25ULDecode;
	(*scanReq)->request.pP25ULDecode = p;  
}

// function to prompt for output file
bool OutputFilePrompt(string fileName)
{
	bool PrintOut = false;

	printf("Do you want output to file? y or n in lower case\n");
	if (getchar()=='y')
	{	
		getchar();
		PrintOut = true;
		outfile.open(fileName);
	}
	else
	{
		getchar();
	}

	return PrintOut;
}

///////////////////////////////////////////////////////////////////////////////////////
//			Scan Data Response Handling
///////////////////////////////////////////////////////////////////////////////////////

// scan data call back function
bool TestScanDataCallback(TApiStatus status, int deviceId, int scanId, 
							  const TScanResponse* pData, void* pContext)
{
	switch (pData->type)
	{
	// RSSI scan data
		case eScanType_RssiChannel:
			ShowRSSIResponse(pData);
			return true;
		// Spectrum Analysis scan data
		case eScanType_SpectrumAnalysis:
			ShowSpectrumAnalysisResponse(pData);
			return true;
		// Enhanced Power scan data
		case eScanType_EnhancedPowerScan:
			ShowEPSResponse(pData);
			return true;
		// Top N Pilot scan data
		case eScanType_TopNPilot:
			ShowTopNPilotResponse(pData);
			return true;
		// Color Code scan data
		case eScanType_ColorCode:
			ShowColorCodeResponse(pData);
			return true;
		// Enhanced Top N Signal scan data
		case eScanType_eTopNSignal:
			ShowETopNSignalResponse(pData);
			return true;
		// Quick Top N Signal scan data
		case eScanType_QuickTopNSignal:
			ShowQuickTopNSignalResponse(pData);
			return true;
		// MX blind Scan
		case eScanType_MxBlindScan:
			ShowMxBlindScanResponse(pData);
			return true;
		// Top N NB-IoT Signal scan data
		case eScanType_TopNNBIoTSignal:
			ShowTopNNBIoTSignalResponse(pData);
			return true;
		// nr Top N Signal scan data
		case eScanType_NrTopNSignal:
			ShowNrTopNSignalResponse(pData);
			return true;
		// P25 Decode scan data
		case eScanType_P25DecodeScan:
			ShowP25DecodeScanResponse(pData);
			return true;
		// DMR Decode  scan data
		case eScanType_DmrDecodeScan:
			ShowDmrDecodeScanResponse(pData);
			return true;
		// TETRA Decode  scan data
		case eScanType_TetraDecodeScan:
			ShowTetraDecodeScanResponse(pData);
			return true;
		// P25 UL Decode data
		case eScanType_P25ULDecode:
			ShowP25ULDecodeResponse(pData);
			return true;
		default:
			return false;
	}
}

// Channel RSSI Scan Data Response
void ShowRSSIResponse(const TScanResponse* pData)
{
	for (uint32 i = 0;i < pData->response.pRssiCh->numberOfDataBlocks;i++)
	{    
		printf("RSSI Channel ID: %d\n", pData->response.pRssiCh->pDataBlocks[i].channel.channelId);
		printf("RSSI Channel Style: %d\n", pData->response.pRssiCh->pDataBlocks[i].channel.channelStyleCode);
		printf("RSSI Channel Value: %f\n", pData->response.pRssiCh->pDataBlocks[i].value.value);

		if (PrintOut)
		{
			outfile<<"RSSI Channel ID: "<<pData->response.pRssiCh->pDataBlocks[i].channel.channelId << endl;
			outfile<<"RSSI Channel Style: "<<pData->response.pRssiCh->pDataBlocks[i].channel.channelStyleCode << endl;
			outfile<<"RSSI Channel Value: "<<pData->response.pRssiCh->pDataBlocks[i].value.value << endl;
		}
	}
}

// Spectrum Analysis Scan Data Response
void ShowSpectrumAnalysisResponse(const TScanResponse* pData)
{
	printf("Spectrum Analysis Value:\n");

	if (PrintOut)
	{
		outfile << "Spectrum Analysis Value:"  << endl;
	}

	for (uint32 i = 0; i < pData->response.pSA->numberOfDataBlocks; i++)
	{
		printf("   %d: %f\n", i, pData->response.pSA->pDataBlocks[i].value);

		if (PrintOut)
		{
			outfile << i << ": " << pData->response.pSA->pDataBlocks[i].value << endl;
		}
	}
}

// Enhanced Power Analysis (EPS) Scan Data Response
void ShowEPSResponse(const TScanResponse* pData)
{
	printf("EPS :\n");

	for (uint32 i = 0; i < pData->response.pEps->numberOfDataBlocks; i++)
	{
		printf("  %d: %f\n", i, pData->response.pEps->pDataBlocks[i].value);

		if (PrintOut)
		{
			outfile<< i << ": " <<pData->response.pEps->pDataBlocks[i].value << endl;
		}
	}
}

// Top N Pilot Scan Data Response
void ShowTopNPilotResponse(const TScanResponse* pData)
{
	// channel list
	for(int i = 0; i < pData->response.pTopNPilot->numberOfChannelBlocks; i++)
	{
		printf("Top N Pilot Status: %d\n",
			pData->response.pTopNPilot->pChannelBlocks[i].status);
		printf("Top N Pilot Channel ID: %d\n",
			pData->response.pTopNPilot->pChannelBlocks[i].channel.channelId);
		printf("Top N Pilot Channel Style: %d\n",
			pData->response.pTopNPilot->pChannelBlocks[i].channel.channelStyleCode);
		printf("Top N Pilot Io Value: %f\n",
			pData->response.pTopNPilot->pChannelBlocks->io.value);

		// pilot list
		for (int j = 0; j < pData->response.pTopNPilot->pChannelBlocks[i].numberOfDataBlock; j++)
		{
			if (pData->response.pTopNPilot->pChannelBlocks[i].pDataBlocks[j].pilotId == 512)
				continue;

			printf("  Pilot: %d\n",
				pData->response.pTopNPilot->pChannelBlocks[i].pDataBlocks[j].pilotId);

			// data mode list
			for (int k = 0; k < pData->response.pTopNPilot->pChannelBlocks[i].pDataBlocks[j].numberOfDataModes; k++)
			{
				// floating point value
				if (pData->response.pTopNPilot->pChannelBlocks[i].pDataBlocks[j].pDataModeBlocks[k].valueType ==
					eDataModeBlockValueType_Float)
				{
					printf("    Data Mode: %d  Value: %f\n",
						pData->response.pTopNPilot->pChannelBlocks[i].pDataBlocks[j].pDataModeBlocks[k].dataMode,
						pData->response.pTopNPilot->pChannelBlocks[i].pDataBlocks[j].pDataModeBlocks[k].value.pFVal->value);
				}
				// integer value
				else if (pData->response.pTopNPilot->pChannelBlocks[i].pDataBlocks[j].pDataModeBlocks[k].valueType ==
					eDataModeBlockValueType_Int)
				{
					printf("    Data Mode: %d  Value: %d\n",
						pData->response.pTopNPilot->pChannelBlocks[i].pDataBlocks[j].pDataModeBlocks[k].dataMode,
						pData->response.pTopNPilot->pChannelBlocks[i].pDataBlocks[j].pDataModeBlocks[k].value.pIVal->value);
				}
			}
		}

		if(PrintOut)
		{
			outfile<<"Top N Pilot Status: "<<pData->response.pTopNPilot->pChannelBlocks[i].status<<endl;
			outfile<<"Top N Pilot Channel ID: "<<pData->response.pTopNPilot->pChannelBlocks[i].channel.channelId<<endl;
			outfile<<"Top N Pilot Channel Style: "<<pData->response.pTopNPilot->pChannelBlocks[i].channel.channelStyleCode<<endl;
			outfile<<"Top N Pilot IO Value: "<<pData->response.pTopNPilot->pChannelBlocks->io.value<<endl;
			outfile<<"Top N Pilot IO STD: "<<pData->response.pTopNPilot->pChannelBlocks->io.stdDeviation<<endl;

			// pilot list
			for (int j = 0; j < pData->response.pTopNPilot->pChannelBlocks[i].numberOfDataBlock; j++)
			{
				if (pData->response.pTopNPilot->pChannelBlocks[i].pDataBlocks[j].pilotId == 512)
					continue;

				outfile << "  Pilot: " << pData->response.pTopNPilot->pChannelBlocks[i].pDataBlocks[j].pilotId << endl;

				// data mode list
				for (int k = 0; k < pData->response.pTopNPilot->pChannelBlocks[i].pDataBlocks[j].numberOfDataModes; k++)
				{
					// floating point value
					if (pData->response.pTopNPilot->pChannelBlocks[i].pDataBlocks[j].pDataModeBlocks[k].valueType ==
						eDataModeBlockValueType_Float)
					{
						outfile << "    Data Mode: ";
						outfile << pData->response.pTopNPilot->pChannelBlocks[i].pDataBlocks[j].pDataModeBlocks[k].dataMode;
						outfile << "  Value: ";
						outfile << pData->response.pTopNPilot->pChannelBlocks[i].pDataBlocks[j].pDataModeBlocks[k].value.pFVal->value;
						outfile << endl;
					}
					// integer value
					else if (pData->response.pTopNPilot->pChannelBlocks[i].pDataBlocks[j].pDataModeBlocks[k].valueType ==
						eDataModeBlockValueType_Int)
					{
						outfile << "    Data Mode: ";
						outfile << pData->response.pTopNPilot->pChannelBlocks[i].pDataBlocks[j].pDataModeBlocks[k].dataMode;
						outfile << "  Value: ";
						outfile << pData->response.pTopNPilot->pChannelBlocks[i].pDataBlocks[j].pDataModeBlocks[k].value.pIVal->value;
						outfile << endl;
					}
				}
			}
		}
	}
}

// Color Code Scan Data Response
void ShowColorCodeResponse(const TScanResponse* pData)
{
	for (uint32 i = 0; i < pData->response.pColorCode->numberOfDataBlocks; i++)
	{
		printf("Carrier RSSI value: %f\n",
			pData->response.pColorCode->pDataBlocks[i].carrierRssi.value);

		printf("Channel ID: %d\n",
			pData->response.pColorCode->pDataBlocks[i].channel.channelId);

		printf("Channel Style: %d\n",
			pData->response.pColorCode->pDataBlocks[i].channel.channelStyleCode);

		printf("Band Code: %d\n",
			pData->response.pColorCode->pDataBlocks[i].bandCode );

		if (PrintOut)
		{
			outfile<<"Carrier RSSI value: "<<pData->response.pColorCode->pDataBlocks[i].carrierRssi.value << endl;

			outfile<<"Channel ID: "<<pData->response.pColorCode->pDataBlocks[i].channel.channelId<<endl;

			outfile<<"Channel Style: "<<pData->response.pColorCode->pDataBlocks[i].channel.channelStyleCode << endl;

			outfile<<"Band Code: "<<pData->response.pColorCode->pDataBlocks[i].bandCode << endl;
		}

		for (uint32 j = 0; j < pData->response.pColorCode->pDataBlocks[i].numberOfColorCodes; j++)
		{
			printf("Color code Status: %d\n",
				pData->response.pColorCode->pDataBlocks[i].pCCHData[j].status);

			if (pData->response.pColorCode->pDataBlocks[i].pCCHData[j].pColorCode == NULL)
			{
				printf ("Color code: \n");
			}
			else
			{
				printf ("Color code: %d\n", *pData->response.pColorCode->pDataBlocks[i].pCCHData[j].pColorCode);
			}
			
			if (pData->response.pColorCode->pDataBlocks[i].pCCHData[j].pCtoI != NULL)
			{
				printf("Color Code CtoI: %f\n",
					pData->response.pColorCode->pDataBlocks[i].pCCHData[j].pCtoI->value );
			}

			if (pData->response.pColorCode->pDataBlocks[i].pCCHData[i].pHrToA != NULL)
			{
				printf("Color Code HrToA: %d\n",
					pData->response.pColorCode->pDataBlocks[i].pCCHData[i].pHrToA->value);
			}

			if (PrintOut)
			{
				outfile<<"Color code Status: "<<pData->response.pColorCode->pDataBlocks[i].pCCHData[j].status << endl;

				if (pData->response.pColorCode->pDataBlocks[i].pCCHData[j].pCtoI != NULL)
				{
					outfile<<"Color Code CtoI: "<<pData->response.pColorCode->pDataBlocks[i].pCCHData[j].pCtoI->value << endl;
				}

				if (pData->response.pColorCode->pDataBlocks[i].pCCHData[i].pHrToA != NULL)
				{
					outfile<<"Color Code HrToA: "<<pData->response.pColorCode->pDataBlocks[i].pCCHData[i].pHrToA->value << endl;
				}
			}

			printf("\n");
		}	
	}
}

// Enhanced Top N Signal (eTopN) Scan Data Response
void ShowETopNSignalResponse(const TScanResponse* pData)
{
	printf("# of Channel: %d\n", 
		pData->response.peTopNSignal->channelOrFrequency.data.channelList.numberOfChannels);

	printf("Protocol: %d\n",
		pData->response.peTopNSignal->channelOrFrequency.data.channelList.protocolCode);

	printf("BandCode: %d\n",
		pData->response.peTopNSignal->channelOrFrequency.data.channelList.bandCode);

	printf("Channel ID: %d\n",
		pData->response.peTopNSignal->channelOrFrequency.data.channelList.pChannels->channelId);

	printf("Channel Style: %d\n",
		pData->response.peTopNSignal->channelOrFrequency.data.channelList.pChannels->channelStyleCode);

	for (uint32 i = 0; i < pData->response.peTopNSignal->numAntennaPortCarrierRssi; i++)
	{
		printf("Carrier RSSI %d: %f\n", i,
			pData->response.peTopNSignal->pAntennaPortCarrierRssi[i].carrierRssi.value);
	}

	if (PrintOut)
	{
		outfile<<"# of Channel: "<<pData->response.peTopNSignal->channelOrFrequency.data.channelList.numberOfChannels << endl;

		outfile<<"Protocol: "<<pData->response.peTopNSignal->channelOrFrequency.data.channelList.protocolCode << endl;

		outfile<<"BandCode: "<<pData->response.peTopNSignal->channelOrFrequency.data.channelList.bandCode << endl;

		outfile<<"Channel ID: "<<pData->response.peTopNSignal->channelOrFrequency.data.channelList.pChannels->channelId << endl;

		outfile<<"Channel Style: "<<pData->response.peTopNSignal->channelOrFrequency.data.channelList.pChannels->channelStyleCode << endl;
		
		for (uint32 i = 0; i < pData->response.peTopNSignal->numAntennaPortCarrierRssi; i++)
		{
			outfile<<"Carrier RSSI " << i << ": " <<pData->response.peTopNSignal->pAntennaPortCarrierRssi[i].carrierRssi.value << endl;
		}
	}

	// Sync data
	if (pData->response.peTopNSignal->pSyncDataBlock != NULL)
	{
		// loop through data blocks
		for (uint32 i = 0; i < pData->response.peTopNSignal->pSyncDataBlock->numberOfDataBlocks; i++)
		{
			printf ("Sync Data %d \n", i);

			printf("  Sync Data Status: %d\n",
				pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].status);

			printf("  Sync Data CellID: %d\n",
				pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].cellId);

			printf("  Sync Data CyclicPrefix: %d\n",
				pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].cyclicPrefix);

			printf("  Sync Data # Tx Ant Ports: %d\n",
				pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].numberOfTxAntennaPorts);

			if (pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pDetectionRate != NULL)
			{
				printf("  Sync Data Detection Rate: %d\n",
					*pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pDetectionRate);
			}

			if (pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pPsch_rp != NULL)
			{
				printf("  Sync Data PSCH_RP: %f\n",
					pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pPsch_rp->value);
			}

			if (pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks->pPsch_rq != NULL)
			{
				printf("  Sync Data PSCH_RQ: %f\n",
					pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks->pPsch_rq->value);
			}

			if (pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pSch_cinr != NULL)
			{
				printf("  Sync Data SCH_CINR: %f\n",
					pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pSch_cinr->value);
			}

			if (pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pSsch_rp != NULL)
			{
				printf("  Sync Data SCH_RP: %f\n",
					pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pSsch_rp->value);
			}

			if (pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pSsch_rq != NULL)
			{
				printf("  Sync Data SCH_RQ: %f\n",
					pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pSsch_rq->value);
			}

			if (pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pTimeOffset != NULL)
			{
				printf("  Sync Data TimeOffset: %d\n",
					pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pTimeOffset->value);
			}

			if (PrintOut)
			{
				outfile << "Sync Data " << i << endl;

				outfile<<"  Sync Data Status: "
					<<pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].status << endl;

				outfile<<"  Sync Data CellID: "
					<<pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].cellId << endl;

				outfile<<"  Sync Data CyclicPrefix: "
					<<pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].cyclicPrefix << endl;

				outfile<<"  Sync Data # Tx Ant Ports: "
					<<pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].numberOfTxAntennaPorts << endl;

				if (pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pDetectionRate != NULL)
				{
					outfile<<"  Sync Data Detection Rate: "<<*pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pDetectionRate << endl;
				}

				if (pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pPsch_rp != NULL)
				{
					outfile<<"  Sync Data PSCH_RP: "<<pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pPsch_rp->value << endl;
				}

				if (pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks->pPsch_rq != NULL)
				{
					outfile<<"  Sync Data PSCH_RQ: "<<pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks->pPsch_rq->value << endl;
				}

				if (pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pSch_cinr != NULL)
				{
					outfile<<"  Sync Data SCH_CINR: "<<pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pSch_cinr->value << endl;
				}

				if (pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pSsch_rp != NULL)
				{
					outfile<<"  Sync Data SCH_RP: "<<pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pSsch_rp->value << endl;
				}

				if (pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pSsch_rq != NULL)
				{
					outfile<<"  Sync Data SCH_RQ: "<<pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pSsch_rq->value << endl;
				}

				if (pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pTimeOffset != NULL)
				{
					outfile<<"  Sync Data TimeOffset: "<<pData->response.peTopNSignal->pSyncDataBlock->pDataBlocks[i].pTimeOffset->value << endl;
				}
			}
		} // end for loop
	}

	// ref data
	if (pData->response.peTopNSignal->pRefDataBlock != NULL)
	{
		// loop through data blocks
		for (uint32 i = 0; i < pData->response.peTopNSignal->pRefDataBlock->numberOfDataBlocks; i++)
		{
			printf ("Ref Data %d \n", i);

			printf("  Ref Data Status: %d\n",
				pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].status);

			printf("  Ref Data CellID: %d\n",
				pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].cellId);

			printf("  Ref Data CyclicPrefix: %d\n",
				pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].cyclicPrefix);

			printf("  Ref Data # of Tx Ant Ports: %d\n",
				pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].numberOfTxAntennaPorts);

			if (pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pTimeOffset != NULL)
			{
				printf("  Ref Data Time Offset: %d\n",
					pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pTimeOffset->value);
			}

			if (pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pDelaySpread != NULL)
			{
				printf("  Ref Data DelaySpread: %d\n",
					pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pDelaySpread->value);
			}

			if (pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pDetectionRate != NULL)
			{
				printf("  Ref Data DetectionRates: %d\n",
					*(pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pDetectionRate));
			}

			if (pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pRs_cinr != NULL)
			{
				printf("  Ref Data Rs_cinr: %f\n",
					pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pRs_cinr->value);
			}

			if (pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pRs_rp != NULL)
			{
				printf("  Ref Data Rs_rp: %f\n",
					pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pRs_rp->value);
			}

			if (pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pRs_rq != NULL)
			{
				printf("  Ref Data Rs_rq: %f\n",
					pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pRs_rq->value);
			}

			// channel condition block
			if (pData->response.peTopNSignal->pRefDataBlock->pDataBlocks->pChannelCondition != NULL)
			{
				printf("  Ref Data channel condition: %d\n",
					pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pChannelCondition->channelCondition);

				printf("  Ref Data Ecqi_l1cl: %d\n",
					pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pChannelCondition->ecqi_l1cl);

				printf("  Ref Data Ecqi_l1ol: %d\n",
					pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pChannelCondition->ecqi_l1ol);

				printf("  Ref Data Ecqi_l2cl1: %d\n",
					pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pChannelCondition->ecqi_l2cl1);

				printf("  Ref Data Ecqi_l2cl2: %d\n",
					pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pChannelCondition->ecqi_l2cl2);

				printf("  Ref Data Ecqi_l2ol1: %d\n",
					pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pChannelCondition->ecqi_l2ol1);

				printf("  Ref Data Ecqi_l2ol2: %d\n",
					pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pChannelCondition->ecqi_l2ol2);
			}

			if (PrintOut)
			{
				outfile << "Ref Data " << i << endl;

				outfile<<"  Ref Data Status: "
					<<pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].status << endl;

				outfile<<"  Ref Data CellID: "
					<<pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].cellId << endl;

				outfile<<"  Ref Data CyclicPrefix: "
					<<pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].cyclicPrefix << endl;

				outfile<<"  Ref Data # of Tx Ant Ports: "
					<<pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].numberOfTxAntennaPorts << endl;

				if (pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pTimeOffset != NULL)
				{
					outfile<<"  Ref Data Time Offset: " <<pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pTimeOffset->value << endl;
				}

				if (pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pDelaySpread != NULL)
				{
					outfile<<"  Ref Data DelaySpread: " <<pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pDelaySpread->value << endl;
				}

				if (pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pDetectionRate != NULL)
				{
					outfile<<"  Ref Data DetectionRates: " <<*pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pDetectionRate << endl;
				}

				if (pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pRs_cinr != NULL)
				{
					outfile<<"  Ref Data Rs_cinr: " <<pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pRs_cinr->value << endl;
				}

				if (pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pRs_rp != NULL)
				{
					outfile<<"  Ref Data Rs_rp: " <<pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pRs_rp->value << endl;
				}

				if (pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pRs_rq != NULL)
				{
					outfile<<"  Ref Data Rs_rq: "<<pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pRs_rq->value << endl;
				}

				// channel condition block
				if (pData->response.peTopNSignal->pRefDataBlock->pDataBlocks->pChannelCondition != NULL)
				{
					outfile<<"  Ref Data channel condition: "
						<<pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pChannelCondition->channelCondition << endl;
					outfile<<"  Ref Data Ecqi_l1cl: "
						<<pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pChannelCondition->ecqi_l1cl << endl;
					outfile<<"  Ref Data Ecqi_l1ol: "
						<<pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pChannelCondition->ecqi_l1ol << endl;
					outfile<<"  Ref Data Ecqi_l2cl1: "
						<<pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pChannelCondition->ecqi_l2cl1 << endl;
					outfile<<"  Ref Data Ecqi_l2cl2: "
						<<pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pChannelCondition->ecqi_l2cl2 << endl;
					outfile<<"  Ref Data Ecqi_l2ol1: "
						<<pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pChannelCondition->ecqi_l2ol1 << endl;
					outfile<<"  Ref Data Ecqi_l2ol2: "
						<<pData->response.peTopNSignal->pRefDataBlock->pDataBlocks[i].pChannelCondition->ecqi_l2ol2 << endl;
				}
			}
		}
	}
}

// Quick Top N Signal (QTopN) Scan Data Response
void ShowQuickTopNSignalResponse(const TScanResponse* pData)
{
	TQuickTopNSignalScanResponse* data = pData->response.pQuickTopNSignal;

	// Channel that was scanned:
	if (data->channelOrFrequency.isChannel)
	{
		OutputData("Channel Num: %d", data->channelOrFrequency.chanFreq.pChannel->channelId);
		OutputData("Channel Style: %d", (uint32) data->channelOrFrequency.chanFreq.pChannel->channelStyleCode);
	}
	else
	{
		OutputData("Frequency: %.4f MHz", (float) (data->channelOrFrequency.chanFreq.pFrequency->frequency / 1000000.0));
		OutputData("Frequency BW: %d", data->channelOrFrequency.chanFreq.pFrequency->bandwidthCode);
	}

	// Antenna Port Carrier Rssi:
	OutputData("  Antenna Port Carrier Rssi:");
	OutputData("    Antenna Port: %d", data->antennaPortCarrierRssi.antennaPort);
	OutputData("    Carrier Rssi: %.2f", data->antennaPortCarrierRssi.carrierRssi.value);

	// Datablock Values:
	OutputData("");
	OutputData("  Datablocks (%d)", data->numDataBlocks);

	for (uint32 i = 0; i < data->numDataBlocks; i++)
    {
		TQuickTopNSignalDataBlock db = data->pDataBlocks[i];
		OutputData("    Datablock Number %d", i);

		OutputData("      Datablock Status: %d", db.status);
		OutputData("      Cell Id: %d", db.cellId);
		OutputData("      Cyclic Prefix: %d", db.cyclicPrefix);
		OutputData("      # Tx Antenna Ports: %d", db.numberOfTxAntennaPorts);

		OutputData("");
		OutputData("      Reference Signal Values:");

		OutputData("        rs_rq: %.2f", db.rs_rq.value);
		OutputData("        rs_rp: %.2f", db.rs_rp.value);
		OutputData("        rs_cinr: %.2f", db.rs_cinr.value);
		OutputData("        rs_timeOffset: %d", (uint32) db.rs_timeOffset.value);
		OutputData("        rs_delaySpread: %d", (uint32) db.rs_delaySpread.value);

		if (db.pRs_rfPathData != nullptr)
			OutputData("        RF Path Data blocks available");

		if (db.pRs_rfPathTiming != nullptr)
			OutputData("        RF Path Timing blocks available");

		// Sync Signal Values:
		OutputData("");
		OutputData("      Sync Signal Values:");

		OutputData("        Primary Sync Sig RQ: %.2f", db.pss_rq.value);
		OutputData("        Primary Sync Sig RP: %.2f", db.pss_rp.value);
		OutputData("        Primary Sync Sig CINR: %.2f", db.pss_cinr.value);
		OutputData("        Secondary Sync Sig RQ: %.2f", db.sss_rq.value);
		OutputData("        Secondary Sync Sig RP: %.2f", db.sss_rp.value);
		OutputData("        Secondary Sync Sig CINR: %.2f", db.sss_cinr.value);
		OutputData("        Sync Sig Time Offset: %d", (uint32) db.ss_timeOffset.value);
	}

	OutputData("");

	if (data->pBestPCI != nullptr)
		OutputData("  Best PCI: %d", *(data->pBestPCI));

	// Time Frequency Matrix RSSI
	if (data->pT_F_RssiMatrix != nullptr)
		OutputData("  Time Frequency Matrix RSSI Data Available");

	// Subframe Data Block
	if (data->pSubframeDataBlock != nullptr)
		OutputData("  Subframe Data Block available");

	OutputData("==========");
}

// MX Blind Scan Data Response
void ShowMxBlindScanResponse(const TScanResponse* pData)
{
	printf("Protocol: %d\n", pData->response.pMxBlindScan->protocol);
	printf("Number of results: %d\n", pData->response.pMxBlindScan->numberOfResults);

	for (uint32 i = 0; i < pData->response.pMxBlindScan->numberOfResults; ++i)
	{
		printf("  Band: %d\n", pData->response.pMxBlindScan->pResults[i].band);
		printf("  Number of data blocks: %d\n", pData->response.pMxBlindScan->pResults[i].numberOfDataBlocks);

		for (uint32 j = 0; j < pData->response.pMxBlindScan->pResults[i].numberOfDataBlocks; ++j)
		{
			SMxBlindScanDataBlock* db = &(pData->response.pMxBlindScan->pResults[i].pDataBlockList[j]);

			if (db->chanOrFreq.isChannel)
				printf ("    Channel: %d\n", db->chanOrFreq.chanFreq.pChannel->channelId);
			else
				printf ("    Frequency: %f\n", db->chanOrFreq.chanFreq.pFrequency->frequency);

			printf ("    Channel RSSI: %f\n", db->chanRssi);
			printf ("    Number of Id Blocks: %d\n", db->numberOfIdBlocks);

			for (uint32 k = 0; k < db->numberOfIdBlocks; ++k)
			{
				printf ("      Id: %d\n", db->pIdBlockList[k].id);

				switch (db->pIdBlockList[k].dataModes.dmType)
				{
					case 1:
						// GSM
						if (db->pIdBlockList[k].dataModes.dm.pGsm->pCToI != NULL)
							printf ("        C/I: %f\n", *db->pIdBlockList[k].dataModes.dm.pGsm->pCToI);
						break;

					case 2:
						// CDMA/WCDMA/EVDO
						printf ("      Ec/Io: %f\n", db->pIdBlockList[k].dataModes.dm.pCdma->ecIo);
						if (db->pIdBlockList[k].dataModes.dm.pCdma->pSir != NULL)
							printf ("        SIR: %f\n", *db->pIdBlockList[k].dataModes.dm.pCdma->pSir);

						if (db->pIdBlockList[k].dataModes.dm.pCdma->pTimeOffset != NULL)
							printf ("        Time Offset: %d\n", *db->pIdBlockList[k].dataModes.dm.pCdma->pTimeOffset);
						break;

					case 3:
						// LTE/TD-LTE
						printf ("        RS RP: %f\n", db->pIdBlockList[k].dataModes.dm.pLte->rs_rp);
						if (db->pIdBlockList[k].dataModes.dm.pLte->pRs_rq != NULL)
							printf ("        RS RQ: %f\n", *db->pIdBlockList[k].dataModes.dm.pLte->pRs_rq);

						if (db->pIdBlockList[k].dataModes.dm.pLte->pRs_cinr != NULL)
							printf ("        RS CINR: %f\n", *db->pIdBlockList[k].dataModes.dm.pLte->pRs_cinr);

						if (db->pIdBlockList[k].dataModes.dm.pLte->pRs_DelaySpread != NULL)
							printf ("        RS Delay Spread: %d\n", *db->pIdBlockList[k].dataModes.dm.pLte->pRs_DelaySpread);
						
						if (db->pIdBlockList[k].dataModes.dm.pLte->pRs_TimeOffset != NULL)
							printf ("        RS Time Offset: %d\n", *db->pIdBlockList[k].dataModes.dm.pLte->pRs_TimeOffset);

						if (db->pIdBlockList[k].dataModes.dm.pLte->pCyclicPrefix != NULL)
							printf ("        Cyclic Prefix: %d\n", *db->pIdBlockList[k].dataModes.dm.pLte->pCyclicPrefix);

						if (db->pIdBlockList[k].dataModes.dm.pLte->pNumberOfAntennas != NULL)
							printf ("        Number of Antennas: %d\n", *db->pIdBlockList[k].dataModes.dm.pLte->pNumberOfAntennas);
						break;

					case 5:
						// nr
						printf("        Cell ID: %d\n", db->pIdBlockList[k].dataModes.dm.pNr->cellId);
						printf("        Beams: %d\n", db->pIdBlockList[k].dataModes.dm.pNr->numBeamDataBlocks);
						printf("        iBlocks: %d\n", db->pIdBlockList[k].dataModes.dm.pNr->numIblocks);

						// Layer 3
						for (uint32 ix = 0; ix < db->pIdBlockList[k].dataModes.dm.pNr->numIblocks; ix++)
						{
							// iBlock Index
							printf("          iBlock Index: %d\n", ix);

							// iBlock Type
							printf("            iBlock Type: %d\n", (uint32) db->pIdBlockList[k].dataModes.dm.pNr->pIblockList[ix].etype);

							// iBlock Length
							printf("            iBlock Length: %d\n", db->pIdBlockList[k].dataModes.dm.pNr->pIblockList[ix].len);

							// Note:  Actual data block is available in db->pIdBlockList[k].dataModes.dm.pNr->pIblockList[ix].pData

							// Example to parse Layer 3
							TNrLayer3Info nrBcchMsg;
							ParseNrBcchMsg(&(db->pIdBlockList[k].dataModes.dm.pNr->pIblockList[ix]), &nrBcchMsg);

							if (nrBcchMsg.status && nrBcchMsg.type == eIblockSib1 && nrBcchMsg.l3Msg.pSib1 != NULL)
							{
								printf("              SIB1 PLMN Blocks: %d\n", nrBcchMsg.l3Msg.pSib1->cellAccessRelatedInfo.plmn_IdentityListCount);
							}

							// After finished with the data
							FreeMemoryForNrBcchMsg(&nrBcchMsg);
						}
						break;

					default:
						printf ("      Unhandled block type: %d\n", db->pIdBlockList[k].dataModes.dmType);
						break;
				}
			}
		}
	}
}

// Top N NB-IoT Signal Scan Data Response
void ShowTopNNBIoTSignalResponse(const TScanResponse* pData)
{
	printf("NB-IoT Channel ID: %d\n",
		pData->response.pTopNNBIoTSignal->channelOrFrequency.chanFreq.pChannel->channelId);

	printf("NB-IoT Channel Style: %d\n",
		pData->response.pTopNNBIoTSignal->channelOrFrequency.chanFreq.pChannel->channelStyleCode);

	for (uint32 i = 0; i < pData->response.pTopNNBIoTSignal->numAntennaPortCarrierRssi; i++)
	{
		printf("Receive Antenna Port Carrier RSSI %d: %f\n", i,
			pData->response.pTopNNBIoTSignal->pAntennaPortCarrierRssi[i].carrierRssi.value);
	}

	if (PrintOut)
	{
		outfile <<"NB-IoT Channel ID: "<<pData->response.pTopNNBIoTSignal->channelOrFrequency.chanFreq.pChannel->channelId << endl;

		outfile <<"NB-IoT Channel Style: "<<pData->response.pTopNNBIoTSignal->channelOrFrequency.chanFreq.pChannel->channelStyleCode << endl;

		for (uint32 i = 0; i < pData->response.pTopNNBIoTSignal->numAntennaPortCarrierRssi; i++)
		{
			outfile <<"Receive Antenna Port Carrier RSSI " << i << ": " <<pData->response.pTopNNBIoTSignal->pAntennaPortCarrierRssi[i].carrierRssi.value << endl;
		}
	}

	// loop through data blocks
	for (uint32 i = 0; i < pData->response.pTopNNBIoTSignal->numDataBlocks; i++)
	{
		// Datablock iteration
		printf ("Datablock %d \n", i);

		// Datablock status
		printf("  Datablock Status: %d\n",
			pData->response.pTopNNBIoTSignal->pDataBlocks[i].status);

		// Cell ID
		printf("  Cell ID: %d\n",
			pData->response.pTopNNBIoTSignal->pDataBlocks[i].cellId);

		// CyclicPrefix
		printf("  Cyclic Prefix: %d\n",
			pData->response.pTopNNBIoTSignal->pDataBlocks[i].cyclicPrefix);

		// Number of Transmitter Antenna Ports Detected:
		printf("  # of Tx Ant Ports: %d\n",
			pData->response.pTopNNBIoTSignal->pDataBlocks[i].numberOfTxAntennaPorts);

		printf("\n");

		// Reference data
		printf("  NB Reference Signal RQ: %f\n",
			pData->response.pTopNNBIoTSignal->pDataBlocks[i].nrs_rq.value);

		printf("  NB Reference Signal RP: %f\n",
			pData->response.pTopNNBIoTSignal->pDataBlocks[i].nrs_rp.value);

		printf("  NB Reference Signal CINR: %f\n",
			pData->response.pTopNNBIoTSignal->pDataBlocks[i].nrs_cinr.value);

		printf("  NB Reference Signal Time Offset: %d\n",
			pData->response.pTopNNBIoTSignal->pDataBlocks[i].nrs_timeOffset.value);

		printf("\n");

		if (PrintOut)
		{
			outfile <<"Datablock " << i << endl;

			outfile <<"  Datablock Status: "
				<<pData->response.pTopNNBIoTSignal->pDataBlocks[i].status << endl;

			outfile <<"  Cell ID: "
				<<pData->response.pTopNNBIoTSignal->pDataBlocks[i].cellId << endl;

			outfile <<"  Cyclic Prefix: "
				<<pData->response.pTopNNBIoTSignal->pDataBlocks[i].cyclicPrefix << endl;

			outfile <<"  # of Tx Ant Ports: "
				<<pData->response.pTopNNBIoTSignal->pDataBlocks[i].numberOfTxAntennaPorts << endl;

			outfile << endl;

			outfile <<"  NB Reference Signal RQ: "<<pData->response.pTopNNBIoTSignal->pDataBlocks[i].nrs_rq.value << endl;

			outfile <<"  NB Reference Signal RP: " <<pData->response.pTopNNBIoTSignal->pDataBlocks[i].nrs_rp.value << endl;

			outfile <<"  NB Reference Signal CINR: " <<pData->response.pTopNNBIoTSignal->pDataBlocks[i].nrs_cinr.value << endl;

			outfile <<"  NB Reference Signal Time Offset: " <<pData->response.pTopNNBIoTSignal->pDataBlocks[i].nrs_timeOffset.value << endl;

			outfile << endl;
		}

		// Sync data
		printf("  NB Primary Sync Signal RQ: %f\n",
			pData->response.pTopNNBIoTSignal->pDataBlocks[i].npss_rq.value);

		printf("  NB Primary Sync Signal RP: %f\n",
			pData->response.pTopNNBIoTSignal->pDataBlocks[i].npss_rp.value);

		printf("  NB Primary Sync Signal CINR: %f\n",
			pData->response.pTopNNBIoTSignal->pDataBlocks[i].npss_cinr.value);

		printf("  NB Secondary Sync Signal RQ: %f\n",
			pData->response.pTopNNBIoTSignal->pDataBlocks[i].nsss_rq.value);

		printf("  NB Secondary Sync Signal RP: %f\n",
			pData->response.pTopNNBIoTSignal->pDataBlocks[i].nsss_rp.value);

		printf("  NB Secondary Sync Signal CINR: %f\n",
			pData->response.pTopNNBIoTSignal->pDataBlocks[i].nsss_cinr.value);

		printf("  NB Sync Signal TimeOffset: %d\n",
			pData->response.pTopNNBIoTSignal->pDataBlocks[i].nss_timeOffset.value);

		if (PrintOut)
		{
			outfile <<"  NB Primary Sync Signal RQ: "<<pData->response.pTopNNBIoTSignal->pDataBlocks[i].npss_rq.value << endl;

			outfile <<"  NB Primary Sync Signal RP: "<<pData->response.pTopNNBIoTSignal->pDataBlocks[i].npss_rp.value << endl;

			outfile <<"  NB Primary Sync Signal CINR: "<<pData->response.pTopNNBIoTSignal->pDataBlocks[i].npss_cinr.value << endl;

			outfile <<"  NB Secondary Sync Signal RQ: "<<pData->response.pTopNNBIoTSignal->pDataBlocks[i].nsss_rq.value << endl;

			outfile <<"  NB Secondary Sync Signal RP: "<<pData->response.pTopNNBIoTSignal->pDataBlocks[i].nsss_rp.value << endl;

			outfile <<"  NB Secondary Sync Signal CINR: "<<pData->response.pTopNNBIoTSignal->pDataBlocks[i].nsss_cinr.value << endl;

			outfile <<"  NB Sync Signal TimeOffset: "<<pData->response.pTopNNBIoTSignal->pDataBlocks[i].nss_timeOffset.value << endl;
		}
	}
}

// nr Top N Signal Scan Data Response
void ShowNrTopNSignalResponse(const TScanResponse* pData)
{
	OutputData("========== New nr Top N Signal Response ==========");

	if (pData->response.pNrTopNSignal->pSsbRssi != NULL)
	{
		// SSB RSSI
		OutputData("SSB RSSI: %f", *(pData->response.pNrTopNSignal->pSsbRssi));
	}

	// loop through SSB data blocks
	for (uint32 i = 0; i < pData->response.pNrTopNSignal->numSsBurstDataBlocks; i++)
	{
		TNrTopNSsBurstDataBlock* pSsb = &(pData->response.pNrTopNSignal->pSsBurstDataBlocks[i]);

		// Datablock iteration
		OutputData("SSBurst Data Block %d", i);

		// Cell ID
		OutputData("  Cell ID: %d", pSsb->cellId);

		// Channel Frequency
		OutputData("  Channel Frequency: %d", pSsb->channelFrequency);

		// Burst Set Repetition Period
		OutputData("  Burst Set Repetition Period: %d", pSsb->bsRepetitionPeriod);

		// Subcarrier Spacing
		OutputData("  Subcarrier Spacing: %d", pSsb->subcarrierSpacing);

		// Repetition Pattern
		OutputData("  Repetition Pattern: %c", pSsb->repetitionPattern);

		// Layer 3
		for (uint32 j = 0; j < pSsb->numIblocks; j++)
		{
			// iBlock Index
			OutputData("  iBlock Index: %d", j);

			// iBlock Type
			OutputData("    iBlock Type: %d", (uint32) pSsb->pIblockList[j].etype);

			// iBlock Length
			OutputData("    iBlock Length: %d", pSsb->pIblockList[j].len);

			// Note:  Actual data block is available in pSsb->pIblockList[j].pData

			// Example to parse Layer 3
			TNrLayer3Info nrBcchMsg;
			ParseNrBcchMsg(&(pSsb->pIblockList[j]), &nrBcchMsg);

			if (nrBcchMsg.status && nrBcchMsg.type == eIblockSib1)
			{
				OutputData("    SIB1 PLMN Blocks: %d", nrBcchMsg.l3Msg.pSib1->cellAccessRelatedInfo.plmn_IdentityListCount);
			}

			// After finished with the data
			FreeMemoryForNrBcchMsg(&nrBcchMsg);
		}

		// loop through Beam Data blocks
		for (uint32 j = 0; j < pSsb->numBeamDataBlocks; j++)
		{
			// Beam Index
			OutputData("  Beam Index: %d", pSsb->pBeamDataBlocks[j].beamIndex);

			// Half Frame Number
			OutputData("    Half Frame Number: %d", pSsb->pBeamDataBlocks[j].halfFrameNumber);

			// PSS RP
			OutputData("    PSS RP: %f", pSsb->pBeamDataBlocks[j].pss_rp.value);

			// PSS RQ
			OutputData("    PSS RQ: %f", pSsb->pBeamDataBlocks[j].pss_rq.value);

			// PSS CINR
			if (pSsb->pBeamDataBlocks[j].pPss_cinr != NULL)
			{
				OutputData("    PSS CINR: %f", (*pSsb->pBeamDataBlocks[j].pPss_cinr).value);
			}

			// SSS RP
			OutputData("    SSS RP: %f", pSsb->pBeamDataBlocks[j].sss_rp.value);

			// SSS RQ
			OutputData("    SSS RQ: %f", pSsb->pBeamDataBlocks[j].sss_rq.value);

			// SSS CINR
			if (pSsb->pBeamDataBlocks[j].pSss_cinr != NULL)
			{
				OutputData("    SSS CINR: %f", (*pSsb->pBeamDataBlocks[j].pSss_cinr).value);
			}

			// PSS CINR
			if (pSsb->pBeamDataBlocks[j].pSss_delaySpread != NULL)
			{
				OutputData("    SSS Delay Spread: %d", *pSsb->pBeamDataBlocks[j].pSss_delaySpread);
			}

			// SS CINR
			OutputData("    SS CINR: %f", pSsb->pBeamDataBlocks[j].ss_cinr.value);

			// RSPBCH RP
			OutputData("    RSPBCH RP: %f", pSsb->pBeamDataBlocks[j].rspbch_rp.value);

			// RSPBCH RQ
			OutputData("    RSPBCH RQ: %f", pSsb->pBeamDataBlocks[j].rspbch_rq.value);

			// RSPBCH CINR
			OutputData("    RSPBCH CINR: %f", pSsb->pBeamDataBlocks[j].rspbch_cinr.value);

			// SSB RP
			OutputData("    SSB RP: %f", pSsb->pBeamDataBlocks[j].ssb_rp.value);

			// SSB RQ
			OutputData("    SSB RQ: %f", pSsb->pBeamDataBlocks[j].ssb_rq.value);

			// SSB CINR
			OutputData("    SSB CINR: %f", pSsb->pBeamDataBlocks[j].ssb_cinr.value);
		}
	}
}

// P25 Decode Scan Data Response
void ShowP25DecodeScanResponse(const TScanResponse* pData)
{
	OutputData("========== P25 Decode Scan Response ==========");

	int dataBlockIndex = 0;
	for (uint32 i = 0; i < pData->response.pP25DecodeScan->numP25DecodeScanDataBlocks; i++)
    {
		TP25DecodeScanDataBlock db = pData->response.pP25DecodeScan->pP25DecodeScanDataBlocks[i];

        OutputData("Datablock Number %d", i + 1);
        OutputData("    Frequency: %.6f MHz", (float) (db.frequency.frequency / 1000000.0));
        OutputData("    RSSI: %f", db.rssi.value);
        OutputData("    SNR: %f", db.snr.value);

        if (db.pBer != NULL)
            OutputData("    BER: %f", *db.pBer);
        if (db.pFber != NULL)
            OutputData("    FBER: %f", *db.pFber);
        if (db.pNid != NULL)
            OutputData("    NID: 0x%016x", *db.pNid);

        OutputData("    Control or Traffic Channel: %d", db.controlOrTrafficChannel);
        OutputData("    Deployment Phase: %d", db.deploymentPhase);
        OutputData("    Signal Classification: %d", db.signalClassification);
    }
}

// DMR Decode Scan Data Response
void ShowDmrDecodeScanResponse(const TScanResponse* pData)
{
	OutputData("========== DMR Decode Scan Response ==========");

	int dataBlockIndex = 0;
	for (uint32 i = 0; i < pData->response.pDmrDecodeScan->numDmrDecodeScanDataBlocks; i++)
    {
		TDmrDecodeScanDataBlock db = pData->response.pDmrDecodeScan->pDmrDecodeScanDataBlocks[i];

        OutputData("Datablock Number %d", i + 1);
        OutputData("    Frequency: %.6f MHz", (float) (db.frequency.frequency / 1000000.0));
        OutputData("    RSSI: %f", db.rssi.value);

        if (db.pSnr != NULL)
			OutputData("    SNR: %f", (*db.pSnr).value);
        if (db.pFber != NULL)
            OutputData("    FBER: %f", *db.pFber);
        if (db.pColorCode != NULL)
		{
            OutputData("    Color Code: 0d", (*db.pColorCode & 0x3F000000) >> 24);
            OutputData("    MCC: 0d",        (*db.pColorCode & 0x00FFC000) >> 14);
            OutputData("    MNC: 0d",        (*db.pColorCode & 0x00003FFF));
		}
    }
}

// TETRA Decode Scan Data Response
void ShowTetraDecodeScanResponse(const TScanResponse* pData)
{
	OutputData("========== TETRA Decode Scan Response ==========");

	int dataBlockIndex = 0;
	for (uint32 i = 0; i < pData->response.pTetraDecodeScan->numTetraDecodeScanDataBlocks; i++)
    {
		TTetraDecodeScanDataBlock db = pData->response.pTetraDecodeScan->pTetraDecodeScanDataBlocks[i];

        OutputData("Datablock Number %d", i + 1);
        OutputData("    Frequency: %.6f MHz", (float) (db.frequency.frequency / 1000000.0));
        OutputData("    RSSI: %f", db.rssi.value);

        if (db.pSnr != NULL)
			OutputData("    SNR: %f", (*db.pSnr).value);
        if (db.pFber != NULL)
            OutputData("    FBER: %f", *db.pFber);
        if (db.pColorCode != NULL)
            OutputData("    Color Code: 0x%08x", *db.pColorCode);
    }
}

// P25 UL Decode Response
void ShowP25ULDecodeResponse(const TScanResponse* pData)
{
	OutputData("========== P25 UL Decode Response ==========");

	for (uint32 i = 0; i < pData->response.pP25ULDecode->numP25ULDecodeDataBlocks; i++)
    {
		TP25ULDecodeDataBlock db = pData->response.pP25ULDecode->pP25ULDecodeDataBlocks[i];

        OutputData("Datablock Number %d", i + 1);
        OutputData("    Frequency: %.6f MHz", (float) (db.frequency.frequency / 1000000.0));
        OutputData("    RSSI: %f", db.rssi.value);

        if (db.pSnr != NULL)
			OutputData("    SNR: %f", (*db.pSnr).value);
        if (db.pFber != NULL)
            OutputData("    FBER: %f", *db.pFber);
        if (db.pNid != NULL)
            OutputData("    NID: 0x%016x", *db.pNid);
        if (db.pMobileId != NULL)
            OutputData("    NID: 0x%06x", *db.pMobileId);

        OutputData("    Deployment Phase: %d", db.deploymentPhase);
        OutputData("    Signal Classification: %d", db.signalClassification);

        if (db.pVch != NULL)
			OutputData("    VCH: VCH%d", (uint32) *db.pVch);
	}
}

// Helper functions for output
void OutputData(char* outstr)
{
	printf("%s\n", outstr);

	if (PrintOut)
		outfile << outstr << endl;
}

void OutputData(char* format, uint32 value)
{
	char buffer[255];

	sprintf(buffer, format, value);
	OutputData(buffer);
}

void OutputData(char* format, TFrequencyValue value)
{
	char buffer[255];

	sprintf(buffer, format, value);
	OutputData(buffer);
}

void OutputData(char* format, float value)
{
	char buffer[255];

	sprintf(buffer, format, value);
	OutputData(buffer);
}
