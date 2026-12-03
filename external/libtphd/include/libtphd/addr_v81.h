#pragma once

// Link-time addresses of the v81 executable (USA, EUR and JPN share it).
//
// Game data (TPHD_DATA_ADDR_*) is identical in v82 and is moved at runtime by
// TPHD_DATA(). Game code (TPHD_ADDR_*) goes through TPHD_TEXT(): the v82 build
// is the v81 code minus one instruction somewhere before 0x02AA55BC, so every
// address from there on sits 4 bytes lower. See libtphd/reloc.h.

#include "libtphd/reloc.h"

#define TPHD_DATA_ADDR_frameCounter           0x1028EBC0u

#define TPHD_DATA_ADDR_cDmr_SkipInfo          0x100D3BC8u

#define TPHD_ADDR_fopAcIt_Judge               TPHD_TEXT(0x02ACE114u)
#define TPHD_ADDR_fopAcM_SearchByName         TPHD_TEXT(0x02ACE424u)
#define TPHD_ADDR_fopAcM_CreateAppend         TPHD_TEXT(0x02ACE4ACu)
#define TPHD_ADDR_fpcM_Delete                 TPHD_TEXT(0x02AD7078u)
#define TPHD_ADDR_fpcM_Search                 TPHD_TEXT(0x02AD72ACu)
#define TPHD_ADDR_fpcLy_CurrentLayer          TPHD_TEXT(0x02AD7748u)
#define TPHD_ADDR_fpcM_Judge                  TPHD_TEXT(0x02AD7A80u)
#define TPHD_ADDR_fpcSCtRq_Request            TPHD_TEXT(0x02AD9B9Cu)
#define TPHD_DATA_ADDR_fopScnRq_isLoading     0x1012A0D8u

#define TPHD_DATA_ADDR_gameInfo_info          0x10145348u
#define TPHD_DATA_ADDR_gameInfo_play          0x10146720u
#define TPHD_DATA_ADDR_mPlayer0               0x1014B5B0u
#define TPHD_DATA_ADDR_mHorseActor            0x1014B5BCu
#define TPHD_DATA_ADDR_oxygen                 0x1014B5E6u
#define TPHD_DATA_ADDR_pauseFlag              0x1014B6C6u
#define TPHD_DATA_ADDR_playerStatus0          0x1014B728u
#define TPHD_ADDR_dComIfG_getLayerNo          TPHD_TEXT(0x02908AFCu)
#define TPHD_ADDR_dComIfGp_itemDataInit       TPHD_TEXT(0x0290A3E8u)
#define TPHD_ADDR_dComIfGp_setNextStage       TPHD_TEXT(0x029049F4u)
#define TPHD_DATA_ADDR_mDoRst_mResetData      0x1012B5DCu

#define TPHD_ADDR_dSv_getRupeeMax             TPHD_TEXT(0x02AA55BCu)
#define TPHD_ADDR_dSv_player_item_c_setItem   TPHD_TEXT(0x02AA5B8Cu)
#define TPHD_ADDR_dSv_info_prepareLoadRuntime TPHD_TEXT(0x02AA84D0u)
#define TPHD_ADDR_dSv_info_getSave            TPHD_TEXT(0x02AA8520u)
#define TPHD_ADDR_dSv_info_putSave            TPHD_TEXT(0x02AA856Cu)
#define TPHD_ADDR_dSv_info_loadImage          TPHD_TEXT(0x02AA8AF8u)
#define TPHD_ADDR_dDbgSave_loadRaw            TPHD_TEXT(0x02ABC50Cu)
#define TPHD_ADDR_dDbgSave_request            TPHD_TEXT(0x02ABCEB0u)
#define TPHD_DATA_ADDR_dbgSaveName            0x1017B308u

#define TPHD_DATA_ADDR_startStage             0x1014A5E8u
#define TPHD_DATA_ADDR_nextStage              0x1014A5F6u
#define TPHD_ADDR_dStage_RoomCheck            TPHD_TEXT(0x02ABA488u)
#define TPHD_DATA_ADDR_roomControl_stayNo     0x1016B1E4u
#define TPHD_DATA_ADDR_roomControl_oldStayNo  0x1016B1E5u
#define TPHD_DATA_ADDR_roomControl_nextStayNo 0x1016B1E6u
#define TPHD_DATA_ADDR_roomControl_roomReadId 0x10126C92u
#define TPHD_DATA_ADDR_roomControl_statusFlag 0x1016B5DCu
#define TPHD_DATA_ADDR_roomControl_zoneNo     0x1016B5DFu
#define TPHD_ADDR_dScnPly_phase1              TPHD_TEXT(0x02AC1108u)
#define TPHD_DATA_ADDR_dScnPly_phase1_slot    0x10129B28u
#define TPHD_ADDR_dScnRoom_zone_phase         TPHD_TEXT(0x02AC3F68u)
#define TPHD_DATA_ADDR_dScnRoom_zone_phase_slot 0x10129BD8u

#define TPHD_DATA_ADDR_evtControl             0x1014A6B0u
#define TPHD_DATA_ADDR_evtStatus              0x1014A795u
#define TPHD_DATA_ADDR_eventCameraPlay        0x1014A973u

#define TPHD_DATA_ADDR_cameraPtr              0x1014B578u
#define TPHD_DATA_ADDR_linkPosPtr             0x1017F640u
#define TPHD_DATA_ADDR_mirrorFlag             0x1012667Du
#define TPHD_ADDR_dCamera_reset               TPHD_TEXT(0x028FDF64u)
#define TPHD_ADDR_dCamera_chaseCamera         TPHD_TEXT(0x028E417Cu)
#define TPHD_DATA_ADDR_camEngineTbl           0x1011CF2Cu
#define TPHD_DATA_ADDR_camEngineChaseSlot     0x1011CF38u

#define TPHD_DATA_ADDR_controlPadMgrPtr       0x100D3B94u
#define TPHD_ADDR_mDoCPd_controlPadMgr_setMode TPHD_TEXT(0x02008990u)
#define TPHD_ADDR_mDoCPd_controlPadMgr_isConnected TPHD_TEXT(0x02008FC4u)
#define TPHD_DATA_ADDR_controller             0x1012D554u
#define TPHD_DATA_ADDR_controllerType         0x1012D547u

#define TPHD_DATA_ADDR_gphDrcOnly             0x1012C8D9u

#define TPHD_ADDR_daAlink_checkSpecialEnv     TPHD_TEXT(0x0201B334u)
#define TPHD_ADDR_daAlink_procWaitInit        TPHD_TEXT(0x020243F8u)
#define TPHD_ADDR_daAlink_procCoMetamorphoseInit TPHD_TEXT(0x02034888u)
#define TPHD_ADDR_daAlink_packRestartMode     TPHD_TEXT(0x020CC518u)
#define TPHD_ADDR_daMidna_checkMetamorphoseEnableBase TPHD_TEXT(0x0247C484u)
#define TPHD_ADDR_cBgW_CheckBGround           TPHD_TEXT(0x02BEC514u)
#define TPHD_ADDR_daHorse_setHorsePosAndAngle TPHD_TEXT(0x02418B00u)
#define TPHD_ADDR_npc_henna_s_koro2ball_sub   TPHD_TEXT(0x0253E244u)
#define TPHD_ADDR_npc_henna_setPlaying        TPHD_TEXT(0x02540660u)
#define TPHD_ADDR_daAmiShutter_setBaseMtx     TPHD_TEXT(0x026B9168u)
#define TPHD_DATA_ADDR_z2AudioMgrPtr          0x1028EE90u
#define TPHD_ADDR_Z2AudioMgr_seStart          TPHD_TEXT(0x02C1D980u)
#define TPHD_DATA_ADDR_transformSeAck         0x100D5E62u
