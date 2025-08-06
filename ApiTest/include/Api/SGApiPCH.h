#ifndef __PCTEL_SGAPI_PCHTYPES_70D29E48_EB78_4f2b_A178_610C2C88BBA7_H__
#define __PCTEL_SGAPI_PCHTYPES_70D29E48_EB78_4f2b_A178_610C2C88BBA7_H__

#ifdef __cplusplus
    extern "C" {
#endif

//disable "alignment of a member was sensitive to packing" warning
#pragma warning(disable:4121)
#pragma pack(push)
#pragma pack(4)

typedef struct TagsL3PCHSyncMessage
{
	uint16	P_REV;
	uint8	MIN_P_REV;
	uint16	SID;
	uint16	NID;
	uint16	PILOT_PN;
	uint8	LC_STATE[8];	//actually only 6 bytes, 8 for the sake of proper alignment
	DATE	SYS_TIME;
	uint8	LP_SEC;
	int16	LTM_OFF;	//int16 because VB does not have signed char type
	uint8	DAYLT;
	uint8	PRAT;
	uint16	CDMA_FREQ;
	uint16	EXT_CDMA_FREQ;
	uint8	SR1_BCCH_NON_TD_INCL;
	uint8	SR1_NON_TD_FREQ_INCL;
	uint8	SR1_CDMA_FREQ_NON_TD;
	uint8	SR1_BRAT_NON_TD;
	uint8	SR1_CRAT_NON_TD;
	uint8	SR1_BCCH_CODE_CHAN_NON_TD;
	uint8	SR1_TD_INCL;
	uint16	SR1_CDMA_FREQ_TD;
	uint8	SR1_BRAT_TD;
	uint8	SR1_CRAT_TD;
	uint8	SR1_BCCH_CODE_CHAN_TD;
	uint8	SR1_TD_MODE;
	uint8	SR1_TD_POWER_LEVEL;
	uint8	SR3_INCL;
	uint8	SR3_CENTER_FREQ_INCL;
	uint16	SR3_CENTER_FREQ;
	uint8	SR3_BRAT;
	uint8	SR3_BCCH_CODE_CHAN;
	uint8	SR3_PRIMARY_PILOT;
	uint8	SR3_PILOT_POWER1;
	uint8	SR3_PILOT_POWER2;
	uint8	DS_INCL;
	uint32	DS_BLOB;
}
sL3PCHSyncMessage;

typedef struct TagsL3PCHSysParMessage
{
	uint16	PILOT_PN;
	uint8	CONFIG_MSG_SEQ;
	uint16	SID;
	uint16	NID;
	uint16	REG_ZONE;
	uint8	TOTAL_ZONES;
	uint8	ZONE_TIMER;
	uint8	MULT_SIDS;
	uint8	MULT_NIDS;
	uint16	BASE_ID;
	uint8	BASE_CLASS;
	uint8	PAGE_CHAN;
	uint8	MAX_SLOT_CYCLE_INDEX;
	uint8	HOME_REG;
	uint8	FOR_SID_REG;
	uint8	FOR_NID_REG;
	uint8	POWER_UP_REG;
	uint8	POWER_DOWN_REG;
	uint8	PARAMETER_REG;
	uint8	REG_PRD;
	uint8	bBaseLatValid;	
	double	BASE_LAT;
	uint8	bBaseLongValid;	
	double	BASE_LONG;
	uint16	REG_DIST;
	uint8	SRCH_WIN_A;
	uint8	SRCH_WIN_N;
	uint8	SRCH_WIN_R;
	uint8	NGHBR_MAX_AGE;
	uint8	PWR_REP_THRESH;
	uint8	PWR_REP_FRAMES;
	uint8	PWR_THRESH_ENABLE;
	uint8	PWR_PERIOD_ENABLE;
	uint8	PWR_REP_DELAY;
	uint8	RESCAN;
	uint8	T_ADD;
	uint8	T_DROP;
	uint8	T_COMP;
	uint8	T_TDROP;
	uint8	EXT_SYS_PARAMETER;
	uint8	EXT_NGHBR_LST;
	uint8	GEN_NGHBR_LST;
	uint8	GLOBAL_REDIRECT;
	uint8	PRI_NGHBR_LST;
	uint8	USER_ZONE_ID;
	uint8	EXT_GLOBAL_REDIRECT;
	uint8	EXT_CHAN_LST;
	uint8	T_TDROP_RANGE_INCL;
	uint8	T_TDROP_RANGE;
}
sL3PCHSysParMessage;

typedef struct TagsL3PCHSysParExMessage
{
	uint16	PILOT_PN;
	uint8	CONFIG_MSG_SEQ;
	uint8	DELETE_FOR_TMSI;
	uint8	USE_TMSI;
	uint8	PREF_MSID_TYPE;
	uint16	MCC;
	//parsed MCC
	uint8	bValidMCC;	//if transmitted MCC value is valid
	uint8	MCC1;		//decoded MCC=MCC1*100+MCC2*10+MCC3
	uint8	MCC2;
	uint8	MCC3;
	////////////////
	uint16	IMSI_11_12;
	uint8	TMSI_ZONE_LEN;
	uint8	TMSI_ZONE[8];
	uint8	BCAST_INDEX;
	uint8	IMSI_T_SUPPORTED;
	uint8	P_REV;
	uint8	MIN_P_REV;
	uint8	SOFT_SLOPE;
	uint8	ADD_INTERCEPT;
	uint8	DROP_INTERCEPT;
	uint8	PACKET_ZONE_ID;
	uint8	MAX_NUM_ALT_SO;
	uint8	RESELECT_INCLUDED;
	uint8	EC_THRESH;
	uint8	EC_IO_THRESH;
	uint8	PILOT_REPORT;
	uint8	NGHBR_SET_ENTRY_INFO;
	uint8	ACC_ENT_HO_ORDER;
	uint8	NGHBR_SET_ACCESS_INFO;
	uint8	ACCESS_HO;
	uint8	ACCESS_HO_MSG_RSP;
	uint8	ACCESS_PROBE_HO;
	uint8	ACC_HO_LIST_UPD;
	uint8	ACC_PROBE_HO_OTHER_MSG;
	uint8	MAX_NUM_PROBE_HO;
	uint8	NGHBR_SET_SIZE;
	uint64	ACCESS_ENTRY_HO;
	uint64	ACCESS_HO_ALLOWED;
	uint8	BROADCAST_GPS_ASST;
	uint8	QPCH_SUPPORTED;
	uint8	NUM_QPCH;
	uint8	QPCH_RATE;
	uint8	QPCH_POWER_LEVEL_PAGE;
	uint8	QPCH_CCI_SUPPORTED;
	uint8	QPCH_POWER_LEVEL_CONFIG;
	uint8	SDB_SUPPORTED;
	uint8	RLGAIN_TRAFFIC_PILOT;
	uint8	REV_PWR_CNTL_DELAY_INCL;
	uint8	REV_PWR_CNTL_DELAY;
	uint8	AUTO_MSG_SUPPORTED;
	uint8	AUTO_MSG_INTERVAL;
	uint8	MOB_QOS;
	uint8	ENC_SUPPORTED;
	uint8	SIG_ENCRYPT_SUP;
	uint8	UI_ENCRYPT_SUP;
	uint8	USE_SYNC_ID;
	uint8	CS_SUPPORTED;
	uint8	BCCH_SUPPORTED;
	uint8	MS_INIT_POS_LOC_SUP_IND;
	uint8	PILOT_INFO_REQ_SUPPORTED;
	uint8	QPCH_BI_SUPPORTED;
	uint8	QPCH_POWER_LEVEL_BCAST;
	uint8	BAND_CLASS_INFO_REQ;
	uint8	ALT_BAND_CLASS;
	uint8	CDMA_OFF_TIME_REP_SUP_IND;
	uint8	CDMA_OFF_TIME_REP_THRESHOLD_UNIT;
	uint8	CDMA_OFF_TIME_REP_THRESHOLD;
	uint8	RELEASE_TO_IDLE_IND;
	uint8	RECONNECT_MSG_IND;
	uint8	MSG_INTEGRITY_SUP;
	uint8	SIG_INTEGRITY_SUP_INCL;
	uint8	SIG_INTEGRITY_SUP;
	uint8	FOR_PDCH_SUPPORTED;
	uint8	RLGAIN_ACKCQICH_PILOT;
	uint8	PDCH_PARAMS_INCL;
	uint8	NUM_SOFT_SWITCHING_FRAMES;
	uint8	NUM_SOFTER_SWITCHING_FRAMES;
	uint8	NUM_SOFT_SWITCHING_SLOTS;
	uint8	NUM_SOFTER_SWITCHING_SLOTS;
	uint8	PDCH_SOFT_SWITCHING_DELAY;
	uint8	PDCH_SOFTER_SWITCHING_DELAY;
	uint8	WALSH_TABLE_ID;
	uint8	NUM_PDCCH;
	uint8	FOR_PDCCH_WALSH[8];
}
sL3PCHSysParExMessage;

typedef struct TagsL3PCHNeighborListMessage
{
	uint16 PILOT_PN;
	uint8 CONFIG_MSG_SEQ;
	uint8 PILOT_INC;

	uint8 NumNeighbors;
	struct 
	{
		uint8 NGHBR_CONFIG;
		uint16 NGHBR_PN;
	} Neighbors[64];
}
sL3PCHNeighborListMessage;

typedef struct TagsL3PCHNeighborListExMessage
{
	uint16 PILOT_PN;
	uint8 CONFIG_MSG_SEQ;
	uint8 PILOT_INC;

	uint8 NumNeighbors;
	struct 
	{
		uint8 NGHBR_CONFIG;
		uint16 NGHBR_PN;
		uint8 SEARCH_PRIORITY;
		uint8 FREQ_INCL;
		uint8 NGHBR_BAND;
		uint16 NGHBR_FREQ;
	} Neighbors[64];
}
sL3PCHNeighborListExMessage;

typedef struct TagsL3CDMAChannelListMessage
{
	uint16 PILOT_PN;
	uint8 CONFIG_MSG_SEQ;
	uint8 NUM_FREQ;
	uint16 CDMA_FREQ[16];
}
sL3CDMAChannelListMessage;

typedef struct tagsL3CDMAChannelListExMessage
{
	uint16 PILOT_PN;
	uint8 CONFIG_MSG_SEQ;
	uint8 NUM_FREQ;
	uint16 CDMA_FREQ[16];
	uint8 RC_QPCH_SEL_INCL;
	uint8 RC_QPCH_HASH_IND[16];
	uint8 TD_SEL_INCL;
	uint8 TD_MODE;
	uint8 TD_HASH_IND[16];
	uint8 TD_POWER_LEVEL[16];
}
sL3CDMAChannelListExMessage;


#pragma warning(default:4121)

typedef struct TagsL3PCHMessageInfo
{
	long MsgType;
	union
	{
		sL3PCHSyncMessage		SyncMsg;
		sL3PCHSysParMessage	SysParMsg;
		sL3PCHSysParExMessage SysParExMsg;
		sL3PCHNeighborListMessage NeighborListMsg;
		sL3PCHNeighborListExMessage NeighborListExMsg;
		sL3CDMAChannelListMessage CDMAChannelListMsg;
		sL3CDMAChannelListExMessage CDMAChannelListExMsg;
	};
}
sL3PCHMessageInfo;

#pragma pack(pop) //Reset pack to compiler option

#ifdef __cplusplus
} // extern "C"
#endif

#endif //__PCTEL_SGAPI_PCHTYPES_70D29E48_EB78_4f2b_A178_610C2C88BBA7_H__
