#/****************************************************************************
# Copyright (c) 2013-2014 cocos2d-x.org
# Copyright (c) 2015-2017 Chukong Technologies Inc.
#
# http://www.cocos2d-x.org
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:

# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.

# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
# THE SOFTWARE.
# ****************************************************************************/

cmake_minimum_required(VERSION 3.6)
#set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fPIC")

#set(FMOD_LIBRARY_PATH ${CMAKE_CURRENT_SOURCE_DIR}/proj.android/app/jni/fmod)
#link_directories(${FMOD_LIBRARY_PATH})
set(APP_NAME projectdebug)


project(${APP_NAME})


set(COCOS2DX_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cocos2d)
set(CMAKE_MODULE_PATH ${COCOS2DX_ROOT_PATH}/cmake/Modules/)

include(CocosBuildSet)
add_subdirectory(${COCOS2DX_ROOT_PATH}/cocos ${ENGINE_BINARY_PATH}/cocos/core)

include_directories("/usr/local/opt/openssl@3/include")
link_directories("/usr/local/opt/openssl@3/lib")

# record sources, headers, resources...
set(GAME_SOURCE)
set(GAME_HEADER)

set(GAME_RES_FOLDER
    "${CMAKE_CURRENT_SOURCE_DIR}/Resources"
    )
if(APPLE OR WINDOWS)
    cocos_mark_multi_resources(common_res_files RES_TO "Resources" FOLDERS ${GAME_RES_FOLDER})
endif()

# add cross-platforms source files and header files 
list(APPEND GAME_SOURCE
     Classes/AppDelegate.cpp
     Classes/HelloWorldScene.cpp
     Classes/offline_db/sqlite3.c
     Classes/offline_db/OfflineDBManager.cpp
     Classes/offline_db/SaveTransferBridge.cpp
     Classes/offline_server/OfflineServer.cpp
     Classes/gameui/Uiglobaldata.cpp
     Classes/vn/gamescence/KUpdateLayerVN.cpp
     Classes/gamecore/KCore.cpp
     Classes/gamescene/KUpdateLayer.cpp
        Classes/engine/CXmlStream.cpp
        Classes/engine/dataChecksum.cpp
        Classes/engine/KCache.cpp
        Classes/engine/KCodec.cpp
        Classes/engine/KCodecLzo.cpp
        Classes/engine/KCriticalSection.cpp
        Classes/engine/KDownLoadFile.cpp
        Classes/engine/KFile.cpp
        Classes/engine/KFilePath.cpp
        Classes/engine/Kgetinidata.cpp
        Classes/engine/KIniFile.cpp
        Classes/engine/KLinkArray.cpp
        Classes/engine/KList.cpp
        Classes/engine/KLuaScript.cpp
        Classes/engine/KLubCmpl_Blocker.cpp
        Classes/engine/KMemBase.cpp
        Classes/engine/KMemClass.cpp
        Classes/engine/KMemClass1.cpp
        Classes/engine/KMemManager.cpp
        Classes/engine/KMemStack.cpp
        Classes/engine/KNode.cpp
        Classes/engine/KPakFile.cpp
        Classes/engine/KPakList.cpp
        Classes/engine/KPolygon.cpp
        Classes/engine/KRandom.cpp
        Classes/engine/KScript.cpp
        Classes/engine/KScriptCache.cpp
        Classes/engine/KScriptList.cpp
        Classes/engine/KSG_MD5_String.cpp
        Classes/engine/KSG_StringProcess.cpp
        Classes/engine/KStepLuaScript.cpp
        Classes/engine/KStrBase.cpp
        Classes/engine/KStrList.cpp
        Classes/engine/KStrNode.cpp
        Classes/engine/KTabFile.cpp
        Classes/engine/KTabFileCtrl.cpp
        Classes/engine/KTimer.cpp
        Classes/engine/md5.cpp
        Classes/engine/Text.cpp
        Classes/engine/XPackFile.cpp
        Classes/engine/lualib/baselib/lauxlib.c
        Classes/engine/lualib/baselib/lbaselib.c
        Classes/engine/lualib/baselib/ldblib.c
        Classes/engine/lualib/baselib/liolib.c
        Classes/engine/lualib/baselib/lmathlib.c
        Classes/engine/lualib/baselib/lstrlib.c
        Classes/engine/lualib/dump.c
        Classes/engine/lualib/lapi.c
        Classes/engine/lualib/lcode.c
        Classes/engine/lualib/ldebug.c
        Classes/engine/lualib/ldo.c
        Classes/engine/lualib/lfunc.c
        Classes/engine/lualib/lgc.c
        Classes/engine/lualib/llex.c
        Classes/engine/lualib/lmem.c
        Classes/engine/lualib/lobject.c
        Classes/engine/lualib/lparser.c
        Classes/engine/lualib/lstate.c
        Classes/engine/lualib/lstring.c
        Classes/engine/lualib/ltable.c
        Classes/engine/lualib/ltests.c
        Classes/engine/lualib/ltm.c
        Classes/engine/lualib/lua.c
        Classes/engine/lualib/luac.c
        Classes/engine/lualib/LuaExtend.c
        Classes/engine/lualib/lundump.c
        Classes/engine/lualib/lvm.c
        Classes/engine/lualib/lzio.c
        Classes/engine/lualib/opt.c
        Classes/engine/lualib/print.c
        Classes/engine/ucl/alloc.c
        Classes/engine/ucl/ucl_init.c
        Classes/engine/ucl/ucl_util.c
        Classes/engine/ucl/ucl_ptr.c
        Classes/engine/ucl/ucl_str.c
        Classes/engine/ucl/ucl_crc.c
        Classes/engine/ucl/ucl_dll.c
        Classes/engine/ucl/io.c
        Classes/engine/ucl/n2b_99.c
        Classes/engine/ucl/n2b_to.c
        Classes/engine/ucl/n2d_99.c
        Classes/engine/ucl/n2b_d.c
        Classes/engine/ucl/n2d_d.c
        Classes/engine/ucl/n2b_ds.c
        Classes/engine/ucl/n2e_d.c
        Classes/engine/ucl/n2d_ds.c
        Classes/engine/ucl/n2d_to.c
        Classes/engine/ucl/n2e_99.c
        Classes/engine/ucl/n2e_ds.c
        Classes/engine/ucl/n2e_to.c
        Classes/gamecore/CoreDrawGameObj.cpp
        Classes/gamecore/CoreShell.cpp
        Classes/gamecore/ImgRef.cpp
        Classes/gamecore/KBasPropTbl.cpp
        Classes/gamecore/KBuySell.cpp
        Classes/gamecore/KFaction.cpp
        Classes/gamecore/KInventory.cpp
        Classes/gamecore/KItem.cpp
        Classes/gamecore/KItemChangeRes.cpp
        Classes/gamecore/KItemGenerator.cpp
        Classes/gamecore/KItemList.cpp
        Classes/gamecore/KItemSet.cpp
        Classes/gamecore/KLadder.cpp
        Classes/gamecore/KLogFile.cpp
        Classes/gamecore/KMagicDesc.cpp
        Classes/gamecore/KMapMusic.cpp
        Classes/gamecore/KMath.cpp
        Classes/gamecore/KMissle.cpp
        Classes/gamecore/KMissleMagicAttribsData.cpp
        Classes/gamecore/KMissleRes.cpp
        Classes/gamecore/KMissleSet.cpp
        Classes/gamecore/KNpc.cpp
        Classes/gamecore/KNpcAI.cpp
        Classes/gamecore/KNpcAttribModify.cpp
        Classes/gamecore/KNpcDeathCalcExp.cpp
        Classes/gamecore/KNpcFindPath.cpp
        Classes/gamecore/KNpcGold.cpp
        Classes/gamecore/KNpcRes.cpp
        Classes/gamecore/KNpcResList.cpp
        Classes/gamecore/KNpcResNode.cpp
        Classes/gamecore/KNpcSet.cpp
        Classes/gamecore/KNpcTemplate.cpp
        Classes/gamecore/KObj.cpp
        Classes/gamecore/KObjSet.cpp
        Classes/gamecore/KPlayer.cpp
        Classes/gamecore/KPlayerFaction.cpp
        Classes/gamecore/KPlayerFuYuan.cpp
        Classes/gamecore/KPlayerMenuState.cpp
        Classes/gamecore/KPlayerPK.cpp
        Classes/gamecore/KPlayerReBorn.cpp
        Classes/gamecore/KPlayerRepute.cpp
        Classes/gamecore/KPlayerSet.cpp
        Classes/gamecore/KPlayerTask.cpp
        Classes/gamecore/KPlayerTeam.cpp
        Classes/gamecore/KPlayerTong.cpp
        Classes/gamecore/KPlayerTrade.cpp
        Classes/gamecore/KPlayerVip.cpp
        Classes/gamecore/KProtocol.cpp
        Classes/gamecore/KProtocolProcess.cpp
        Classes/gamecore/KRegion.cpp
        Classes/gamecore/KScriptValueSet.cpp
        Classes/gamecore/KSellItem.cpp
        Classes/gamecore/KSkillList.cpp
        Classes/gamecore/KSkillManager.cpp
        Classes/gamecore/KSkills.cpp
        Classes/gamecore/KSkillSpecial.cpp
        Classes/gamecore/KSortScript.cpp
        Classes/gamecore/KSprControl.cpp
        Classes/gamecore/KSubWorld.cpp
        Classes/gamecore/KSubWorldSet.cpp
        Classes/gamecore/KTaskFuns.cpp
        Classes/gamecore/KThiefSkill.cpp
        Classes/gamecore/KViewItem.cpp
        Classes/gamecore/LuaFuns.cpp
        Classes/gamecore/KGameglobalSet.cpp
        Classes/gamecore/ScriptFuns.cpp
        Classes/gamescene/AutoPathFinder.cpp
        Classes/gamescene/KgameWorld.cpp
        Classes/gamescene/KHRocker.cpp
        Classes/gamescene/KIpotBranch.cpp
        Classes/gamescene/KIpotLeaf.cpp
        Classes/gamescene/KIpoTree.cpp
        Classes/gamescene/KScenePlaceC.cpp
        Classes/gamescene/KScenePlaceRegionC.cpp
        Classes/gamescene/KSkillRocker.cpp
        Classes/gamescene/SceneMath.cpp
        Classes/gamescene/ScenePlaceMapC.cpp
        Classes/gameui/GameSpaceChangedNotify.cpp
        Classes/gameui/KCheckbox.cpp
        Classes/gameui/Klogin.cpp
        Classes/gameui/Klogin_f.cpp
        Classes/gameui/KSelPlayer.cpp
        Classes/gameui/KTranSence.cpp
        Classes/gameui/KuiAccreg.cpp
        Classes/gameui/KuiAttackSkillsMenu.cpp
        Classes/gameui/KuiAutoPlay.cpp
        Classes/gameui/KuiBtnControl.cpp
        Classes/gameui/KuiChatList.cpp
        Classes/gameui/KuiCometoMap.cpp
        Classes/gameui/KuiCompoundItem.cpp
        Classes/gameui/KuiDialog.cpp
        Classes/gameui/Kuiduan.cpp
        Classes/gameui/KuiDynamicShop.cpp
        Classes/gameui/KuiEffect.cpp
        Classes/gameui/KuiEffectMenu.cpp
        Classes/gameui/KuiEscInfo.cpp
        Classes/gameui/KuiFaceSelector.cpp
        Classes/gameui/KuiFlyDialog.cpp
        Classes/gameui/KuigetMoney.cpp
        Classes/gameui/KuigetStringInUI.cpp
        Classes/gameui/Kuigive.cpp
        Classes/gameui/KuiGive_New.cpp
        Classes/gameui/KuiInPutIp.cpp
        Classes/gameui/KuiItem.cpp
        Classes/gameui/KuiItem_New.cpp
        Classes/gameui/KuiItemdesc.cpp
        Classes/gameui/KuiItemEx.cpp
        Classes/gameui/KuiItemEx_old.cpp
        Classes/gameui/KuiItemImmediaBox.cpp
        Classes/gameui/KuiItemKuo.cpp
        Classes/gameui/KuiItemKuo_old.cpp
        Classes/gameui/Kuilaotou.cpp
        Classes/gameui/KuiLockscree.cpp
        Classes/gameui/KuiMaxMap.cpp
        Classes/gameui/KuiMinMap.cpp
        Classes/gameui/KuiMoveToMap.cpp
        Classes/gameui/KuiMyMenu.cpp
        Classes/gameui/KuiNewPlayer.cpp
        Classes/gameui/KuiOptions.cpp
        Classes/gameui/Kuiplayerfun.cpp
        Classes/gameui/KuiPlayerSelFun.cpp
        Classes/gameui/KuiPlayerShop.cpp
        Classes/gameui/KuiPlayerTrade.cpp
        Classes/gameui/KuiProgressbar.cpp
        Classes/gameui/KuiRoleState.cpp
        Classes/gameui/KuiSellItem.cpp
        Classes/gameui/KuiSelNativePlace.cpp
        Classes/gameui/KuiSelPlayer_new.cpp
        Classes/gameui/KuiSelserver.cpp
        Classes/gameui/KuiShop.cpp
        Classes/gameui/KuiShowSprite.cpp
        Classes/gameui/KuiSkill.cpp
        Classes/gameui/KuiSkilldesc.cpp
        Classes/gameui/KuiSkillSpecial.cpp
        Classes/gameui/KuiSortSkill_l.cpp
        Classes/gameui/KuiSortSkill_r.cpp
        Classes/gameui/KuiStateSkillControl.cpp
        Classes/gameui/KuistoreBox.cpp
        Classes/gameui/KuistoreBox_old.cpp
        Classes/gameui/KuiTalkDialog.cpp
        Classes/gameui/KuiTalkDialog1.cpp
        Classes/gameui/KuiTaskInfo.cpp
        Classes/gameui/Kuitasktrace.cpp
        Classes/gameui/KuiTeam.cpp
        Classes/gameui/KuiTeamInfo.cpp
        Classes/gameui/KuiTongCreateSheet.cpp
        Classes/gameui/KuiTongInfo.cpp
        Classes/gameui/KuiTopchat.cpp
        Classes/gameui/KuiTopControl.cpp
        Classes/gameui/KuiViewRoleState.cpp
        Classes/gameui/KuiWarnInfo.cpp
        Classes/gameui/KuiWenGamgItem.cpp
        Classes/gameui/uiSkill.cpp
        Classes/gameui/UiSoundSetting.cpp
        Classes/ImageStore/KImageStore2.cpp
        Classes/network/ClientStage.cpp
        Classes/network/CriticalSection.cpp
        Classes/network/Event.cpp
        Classes/network/IOBuffer.cpp
        Classes/network/KSG_EncodeDecode.cpp
        Classes/network/NodeList.cpp
        Classes/network/Socket.cpp
        Classes/network/SocketClient.cpp
        Classes/network/Thread.cpp
        Classes/vn/Translate.cpp
        Classes/vn/gamecore/KCoreVN.cpp
        Classes/vn/gamecore/KNpcResVN.cpp
        Classes/vn/gamescence/KgameWorldVN.cpp
        Classes/vn/gamescence/KScenePlaceCVN.cpp
        Classes/vn/gameui/combobox/ComboBox.cpp
        Classes/vn/gameui/combobox/MyTableView.cpp
        Classes/vn/gameui/CCLayerUI.cpp
        Classes/vn/gameui/KloginVN.cpp
        Classes/vn/gameui/Klogin_f_VN.cpp
        Classes/vn/gameui/KTranSenceVN.cpp
        Classes/vn/gameui/KuiChangeLockChestVN.cpp
        Classes/vn/gameui/KuiCometoMapVN.cpp
        Classes/vn/gameui/KuiDelLockChestVN.cpp
        Classes/vn/gameui/KuiDynamicShopVN.cpp
        Classes/vn/gameui/KuiFriendListVN.cpp
        Classes/vn/gameui/KuigetStringVN.cpp
        Classes/vn/gameui/KuiGiveVN.cpp
        Classes/vn/gameui/KuiItemdescVN.cpp
        Classes/vn/gameui/KuiItemImmediaBoxVN.cpp
        Classes/vn/gameui/KuiItemVN.cpp
        Classes/vn/gameui/KuiLockChestVN.cpp
        Classes/vn/gameui/KuiMinMapVN.cpp
        Classes/vn/gameui/KuiMaxMapVN.cpp
        Classes/vn/gameui/KuiNewPlayerVN.cpp
        Classes/vn/gameui/KuiPlayerSelFunVN.cpp
        Classes/vn/gameui/KuiSelPKStateVN.cpp
        Classes/vn/gameui/KuiShopVN.cpp
        Classes/vn/gameui/KuiShowSpriteVN.cpp
        Classes/vn/gameui/KuiSkilldescVN.cpp
        Classes/vn/gameui/KuiSkillVN.cpp
        Classes/vn/gameui/KuiSelNativePlaceVN.cpp
        Classes/vn/gameui/KuiSelserverVN.cpp
        Classes/vn/gameui/KuiSelPlayerVN.cpp
        Classes/vn/gameui/KuiStateSkillControlVN.cpp
        Classes/vn/gameui/KuistoreBoxVN.cpp
        Classes/vn/gameui/KuiPlayerTradeVN.cpp
        Classes/vn/gameui/KuiRoleStateVN.cpp
        Classes/vn/gameui/KuiSelPlayerChatFunVN.cpp
        Classes/vn/gameui/KuiTalkDialog1VN.cpp
        Classes/vn/gameui/KuiTaskInfoVN.cpp
        Classes/vn/gameui/KuiTeamVN.cpp
        Classes/vn/gameui/KuiTongChangeCamVN.cpp
        Classes/vn/gameui/KuiTongCreateSheetVN.cpp
        Classes/vn/gameui/KuiTongDelegateVN.cpp
        Classes/vn/gameui/KuiTongDiaryVN.cpp
        Classes/vn/gameui/KuiTongInfoVN.cpp
        Classes/vn/gameui/KuiTongListVN.cpp
        Classes/vn/gameui/KuiTongMemberChangeVN.cpp
        Classes/vn/gameui/KuiTongNameVN.cpp
        Classes/vn/gameui/KuiTongPositionVN.cpp
        Classes/vn/gameui/KuiTongPowerVN.cpp
        Classes/vn/gameui/KuiTongSearchVN.cpp
        Classes/vn/gameui/KuiTopControlVN.cpp
        Classes/vn/gameui/KuiUnLockChestVN.cpp
        Classes/vn/gameui/KuiViewRoleStateVN.cpp
        Classes/vn/gameui/KuiWarnInfoVN.cpp
        Classes/vn/gameui/UiglobaldataVN.cpp
        Classes/vn/extensions/2d/CCMenu.cpp
        Classes/manager/SoundManager.cpp
        Classes/manager/common.cpp
        Classes/manager/common_platform.cpp
        Classes/gameui/PopupLayer.cpp
        Classes/gameui/DeviceInfo.cpp
     )
list(APPEND GAME_HEADER
     Classes/AppDelegate.h
     Classes/HelloWorldScene.h
     Classes/offline_db/sqlite3.h
     Classes/offline_db/OfflineDBManager.h
     Classes/offline_db/SaveTransferBridge.h
     Classes/offline_server/OfflineServer.h
     Classes/gameui/Uiglobaldata.h
     Classes/vn/gamescence/KUpdateLayerVN.h
     Classes/gamecore/KCore.h
     Classes/gamescene/KUpdateLayer.h
        Classes/engine/CXmlStream.h
        Classes/engine/dataChecksum.h
        Classes/engine/KbugInfo.h
        Classes/engine/KCache.h
        Classes/engine/KCodec.h
        Classes/engine/KCodecLzo.h
        Classes/engine/KCriticalSection.h
        Classes/engine/KDownLoadFile.h
        Classes/engine/KEngine.h
        Classes/engine/KFile.h
        Classes/engine/KFilePath.h
        Classes/engine/KGbktoUtf8.h
        Classes/engine/Kgetinidata.h
        Classes/engine/KIniFile.h
        Classes/engine/KITabFile.h
        Classes/engine/KLinkArray.h
        Classes/engine/KList.h
        Classes/engine/KLuaScript.h
        Classes/engine/KLubCmpl_Blocker.h
        Classes/engine/KMemBase.h
        Classes/engine/KMemClass.h
        Classes/engine/KMemClass1.h
        Classes/engine/KMemManager.h
        Classes/engine/KMemStack.h
        Classes/engine/KNode.h
        Classes/engine/KPakFile.h
        Classes/engine/KPakList.h
        Classes/engine/KPolygon.h
        Classes/engine/KRandom.h
        Classes/engine/KScript.h
        Classes/engine/KScriptCache.h
        Classes/engine/KScriptList.h
        Classes/engine/KSG_MD5_String.h
        Classes/engine/KSG_StringProcess.h
        Classes/engine/KStepLuaScript.h
        Classes/engine/KStrBase.h
        Classes/engine/KStrList.h
        Classes/engine/KStrNode.h
        Classes/engine/KTabFile.h
        Classes/engine/KTabFileCtrl.h
        Classes/engine/KTimer.h
        Classes/engine/LinkStruct.h
        Classes/engine/md5.h
        Classes/engine/Text.h
        Classes/engine/XPackFile.h
        Classes/engine/lualib/LuaLib.h
        Classes/engine/lualib/luadebug.h
        Classes/engine/lualib/lapi.h
        Classes/engine/lualib/lcode.h
        Classes/engine/lualib/ldebug.h
        Classes/engine/lualib/ldo.h
        Classes/engine/lualib/lfunc.h
        Classes/engine/lualib/lgc.h
        Classes/engine/lualib/llex.h
        Classes/engine/lualib/lmem.h
        Classes/engine/lualib/lobject.h
        Classes/engine/lualib/lparser.h
        Classes/engine/lualib/lstate.h
        Classes/engine/lualib/lstring.h
        Classes/engine/lualib/ltable.h
        Classes/engine/lualib/ltm.h
        Classes/engine/lualib/lua.h
        Classes/engine/lualib/luac.h
        Classes/engine/lualib/lundump.h
        Classes/engine/lualib/lvm.h
        Classes/engine/lualib/lzio.h
        Classes/engine/lualib/print.h
        Classes/engine/ucl/ucl_ptr.h
        Classes/gamecore/CoreDrawGameObj.h
        Classes/gamecore/CoreObjGenreDef.h
        Classes/gamecore/CoreShell.h
        Classes/gamecore/CoreUseNameDef.h
        Classes/gamecore/GameDataDef.h
        Classes/gamecore/ImgRef.h
        Classes/gamecore/KBasPropTbl.h
        Classes/gamecore/KBuySell.h
        Classes/gamecore/KFaction.h
        Classes/gamecore/KIndexNode.h
        Classes/gamecore/KInventory.h
        Classes/gamecore/KItem.h
        Classes/gamecore/KItemChangeRes.h
        Classes/gamecore/KItemGenerator.h
        Classes/gamecore/KItemList.h
        Classes/gamecore/KItemSet.h
        Classes/gamecore/KLadder.h
        Classes/gamecore/KLogFile.h
        Classes/gamecore/KMagicAttrib.h
        Classes/gamecore/KMagicDesc.h
        Classes/gamecore/KMapMusic.h
        Classes/gamecore/KMath.h
        Classes/gamecore/KMissle.h
        Classes/gamecore/KMissleMagicAttribsData.h
        Classes/gamecore/KMissleRes.h
        Classes/gamecore/KMissleSet.h
        Classes/gamecore/KNpc.h
        Classes/gamecore/KNpcAI.h
        Classes/gamecore/KNpcAttribModify.h
        Classes/gamecore/KNpcDeathCalcExp.h
        Classes/gamecore/KNpcFindPath.h
        Classes/gamecore/KNpcGold.h
        Classes/gamecore/KNpcRes.h
        Classes/gamecore/KNpcResList.h
        Classes/gamecore/KNpcResNode.h
        Classes/gamecore/KNpcSet.h
        Classes/gamecore/KNpcTemplate.h
        Classes/gamecore/KObj.h
        Classes/gamecore/KObjSet.h
        Classes/gamecore/KPlayer.h
        Classes/gamecore/KPlayerDef.h
        Classes/gamecore/KPlayerFaction.h
        Classes/gamecore/KPlayerFuYuan.h
        Classes/gamecore/KPlayerMenuState.h
        Classes/gamecore/KPlayerPK.h
        Classes/gamecore/KPlayerReBorn.h
        Classes/gamecore/KPlayerRepute.h
        Classes/gamecore/KPlayerSet.h
        Classes/gamecore/KPlayerTask.h
        Classes/gamecore/KPlayerTeam.h
        Classes/gamecore/KPlayerTong.h
        Classes/gamecore/KPlayerTrade.h
        Classes/gamecore/KPlayerVip.h
        Classes/gamecore/KProtocol.h
        Classes/gamecore/KProtocolDef.h
        Classes/gamecore/KProtocolProcess.h
        Classes/gamecore/KRegion.h
        Classes/gamecore/KRelayProtocol.h
        Classes/gamecore/KRUImage.h
        Classes/gamecore/KScriptValueSet.h
        Classes/gamecore/KSellItem.h
        Classes/gamecore/KSkillList.h
        Classes/gamecore/KSkillManager.h
        Classes/gamecore/KSkills.h
        Classes/gamecore/KSkillSpecial.h
        Classes/gamecore/KSortScript.h
        Classes/gamecore/KSprControl.h
        Classes/gamecore/KSubWorld.h
        Classes/gamecore/KSubWorldSet.h
        Classes/gamecore/KTaskFuns.h
        Classes/gamecore/KThiefSkill.h
        Classes/gamecore/KTongProtocol.h
        Classes/gamecore/KViewItem.h
        Classes/gamecore/LuaFuns.h
        Classes/gamecore/MsgGenreDef.h
        Classes/gamecore/SkillDef.h
        Classes/gamecore/TaskDef.h
        Classes/gamecore/KGameglobalSet.h
        Classes/gamescene/AutoPathFinder.h
        Classes/gamescene/KgameWorld.h
        Classes/gamescene/KHRocker.h
        Classes/gamescene/KIpotBranch.h
        Classes/gamescene/KIpotLeaf.h
        Classes/gamescene/KIpoTree.h
        Classes/gamescene/KScenePlaceC.h
        Classes/gamescene/KScenePlaceRegionC.h
        Classes/gamescene/KSkillRocker.h
        Classes/gamescene/LoginDef.h
        Classes/gamescene/ObstacleDef.h
        Classes/gamescene/SceneMath.h
        Classes/gamescene/ScenePlaceMapC.h
        Classes/gamescene/ObstacleDef.h
        Classes/gamescene/SceneDataDef.h
        Classes/gameui/GameSpaceChangedNotify.h
        Classes/gameui/KCheckbox.h
        Classes/gameui/Klogin.h
        Classes/gameui/Klogin_f.h
        Classes/gameui/KSelPlayer.h
        Classes/gameui/KTranSence.h
        Classes/gameui/KuiAccreg.h
        Classes/gameui/KuiAttackSkillsMenu.h
        Classes/gameui/KuiAutoPlay.h
        Classes/gameui/KuiBtnControl.h
        Classes/gameui/KuiChatList.h
        Classes/gameui/KuiCometoMap.h
        Classes/gameui/KuiCompoundItem.h
        Classes/gameui/KuiDialog.h
        Classes/gameui/Kuiduan.h
        Classes/gameui/KuiDynamicShop.h
        Classes/gameui/KuiEffect.h
        Classes/gameui/KuiEffectMenu.h
        Classes/gameui/KuiEscInfo.h
        Classes/gameui/KuiFaceSelector.h
        Classes/gameui/KuiFlyDialog.h
        Classes/gameui/KuigetMoney.h
        Classes/gameui/KuigetStringInUI.h
        Classes/gameui/Kuigive.h
        Classes/gameui/KuiGive_New.h
        Classes/gameui/KuiInPutIp.h
        Classes/gameui/KuiItem.h
        Classes/gameui/KuiItem_New.h
        Classes/gameui/KuiItemdesc.h
        Classes/gameui/KuiItemEx.h
        Classes/gameui/KuiItemEx_old.h
        Classes/gameui/KuiItemImmediaBox.h
        Classes/gameui/KuiItemKuo.h
        Classes/gameui/KuiItemKuo_old.h
        Classes/gameui/Kuilaotou.h
        Classes/gameui/KuiLockscree.h
        Classes/gameui/KuiMaxMap.h
        Classes/gameui/KuiMinMap.h
        Classes/gameui/KuiMoveToMap.h
        Classes/gameui/KuiMyMenu.h
        Classes/gameui/KuiNewPlayer.h
        Classes/gameui/KuiOptions.h
        Classes/gameui/Kuiplayerfun.h
        Classes/gameui/KuiPlayerSelFun.h
        Classes/gameui/KuiPlayerShop.h
        Classes/gameui/KuiPlayerTrade.h
        Classes/gameui/KuiProgressbar.h
        Classes/gameui/KuiRoleState.h
        Classes/gameui/KuiSellItem.h
        Classes/gameui/KuiSelNativePlace.h
        Classes/gameui/KuiSelPlayer_new.h
        Classes/gameui/KuiSelserver.h
        Classes/gameui/KuiShop.h
        Classes/gameui/KuiShowSprite.h
        Classes/gameui/KuiSkill.h
        Classes/gameui/KuiSkilldesc.h
        Classes/gameui/KuiSkillSpecial.h
        Classes/gameui/KuiSortSkill_l.h
        Classes/gameui/KuiSortSkill_r.h
        Classes/gameui/KuiStateSkillControl.h
        Classes/gameui/KuistoreBox.h
        Classes/gameui/KuistoreBox_old.h
        Classes/gameui/KuiTalkDialog.h
        Classes/gameui/KuiTalkDialog1.h
        Classes/gameui/KuiTaskInfo.h
        Classes/gameui/Kuitasktrace.h
        Classes/gameui/KuiTeam.h
        Classes/gameui/KuiTeamInfo.h
        Classes/gameui/KuiTongCreateSheet.h
        Classes/gameui/KuiTongInfo.h
        Classes/gameui/KuiTopchat.h
        Classes/gameui/KuiTopControl.h
        Classes/gameui/KuiViewRoleState.h
        Classes/gameui/KuiWarnInfo.h
        Classes/gameui/KuiWenGamgItem.h
        Classes/gameui/uiSkill.h
        Classes/gameui/UiSoundSetting.h
        Classes/ImageStore/KImageStore2.h
        Classes/network/Cipher.h
        Classes/network/ClientStage.h
        Classes/network/CriticalSection.h
        Classes/network/Event.h
        Classes/network/IOBuffer.h
        Classes/network/KSG_EncodeDecode.h
        Classes/network/NodeList.h
        Classes/network/Socket.h
        Classes/network/SocketClient.h
        Classes/network/Thread.h
        Classes/vn/Translate.h
        Classes/vn/gamecore/ConnectionStatus.h
        Classes/vn/gamecore/Connectivity.h
        Classes/vn/gamecore/KCoreVN.h
        Classes/vn/gamecore/KNpcResVN.h
        Classes/vn/gamescence/KgameWorldVN.h
        Classes/vn/gamescence/KScenePlaceCVN.h
        Classes/vn/gameui/combobox/ComboBox.h
        Classes/vn/gameui/combobox/MyTableView.h
        Classes/vn/gameui/CCLayerUI.h
        Classes/vn/gameui/KloginVN.h
        Classes/vn/gameui/Klogin_f_VN.h
        Classes/vn/gameui/KTranSenceVN.h
        Classes/vn/gameui/KuiChangeLockChestVN.h
        Classes/vn/gameui/KuiCometoMapVN.h
        Classes/vn/gameui/KuiDelLockChestVN.h
        Classes/vn/gameui/KuiDynamicShopVN.h
        Classes/vn/gameui/KuiFriendListVN.h
        Classes/vn/gameui/KuigetStringVN.h
        Classes/vn/gameui/KuiGiveVN.h
        Classes/vn/gameui/KuiItemdescVN.h
        Classes/vn/gameui/KuiItemImmediaBoxVN.h
        Classes/vn/gameui/KuiItemVN.h
        Classes/vn/gameui/KuiLockChestVN.h
        Classes/vn/gameui/KuiMinMapVN.h
        Classes/vn/gameui/KuiMaxMapVN.h
        Classes/vn/gameui/KuiNewPlayerVN.h
        Classes/vn/gameui/KuiPlayerSelFunVN.h
        Classes/vn/gameui/KuiPlayerShopVN.h
        Classes/vn/gameui/KuiSelPKStateVN.h
        Classes/vn/gameui/KuiShopVN.h
        Classes/vn/gameui/KuiShowSpriteVN.h
        Classes/vn/gameui/KuiSkilldescVN.h
        Classes/vn/gameui/KuiSkillVN.h
        Classes/vn/gameui/KuiSelNativePlaceVN.h
        Classes/vn/gameui/KuiSelserverVN.h
        Classes/vn/gameui/KuiSelPlayerVN.h
        Classes/vn/gameui/KuiStateSkillControlVN.h
        Classes/vn/gameui/KuistoreBoxVN.h
        Classes/vn/gameui/KuiPlayerTradeVN.h
        Classes/vn/gameui/KuiRoleStateVN.h
        Classes/vn/gameui/KuiSelPlayerChatFunVN.h
        Classes/vn/gameui/KuiTalkDialog1VN.h
        Classes/vn/gameui/KuiTaskInfoVN.h
        Classes/vn/gameui/KuiTeamVN.h
        Classes/vn/gameui/KuiTongChangeCamVN.h
        Classes/vn/gameui/KuiTongCreateSheetVN.h
        Classes/vn/gameui/KuiTongDelegateVN.h
        Classes/vn/gameui/KuiTongDiaryVN.h
        Classes/vn/gameui/KuiTongInfoVN.h
        Classes/vn/gameui/KuiTongListVN.h
        Classes/vn/gameui/KuiTongMemberChangeVN.h
        Classes/vn/gameui/KuiTongNameVN.h
        Classes/vn/gameui/KuiTongPositionVN.h
        Classes/vn/gameui/KuiTongPowerVN.h
        Classes/vn/gameui/KuiTongSearchVN.h
        Classes/vn/gameui/KuiTopControlVN.h
        Classes/vn/gameui/KuiUnLockChestVN.h
        Classes/vn/gameui/KuiViewRoleStateVN.h
        Classes/vn/gameui/KuiWarnInfoVN.h
        Classes/vn/gameui/UiglobaldataVN.h
        Classes/vn/extensions/2d/CCMenu.h
        Classes/manager/SoundManager.h
        Classes/manager/common.h
        Classes/manager/common_platform.h
        Classes/gameui/PopupLayer.h
        Classes/gameui/DeviceInfo.h
     )

if(ANDROID)
    # change APP_NAME to the share library name for Android, it's value depend on AndroidManifest.xml
    set(APP_NAME MyGame)
    list(APPEND GAME_SOURCE
         proj.android/app/jni/hellocpp/main.cpp
         )
elseif(LINUX)
    list(APPEND GAME_SOURCE
         proj.linux/main.cpp
         )
elseif(WINDOWS)
    list(APPEND GAME_HEADER
         proj.win32/main.h
         proj.win32/resource.h
         )
    list(APPEND GAME_SOURCE
         proj.win32/main.cpp
         proj.win32/game.rc
         ${common_res_files}
         )
elseif(APPLE)
    if(IOS)
        list(APPEND GAME_HEADER
             proj.ios_mac/ios/AppController.h
             proj.ios_mac/ios/RootViewController.h
             )
        set(APP_UI_RES
            proj.ios_mac/ios/LaunchScreen.storyboard
            proj.ios_mac/ios/LaunchScreenBackground.png
            proj.ios_mac/ios/Images.xcassets
            )
        list(APPEND GAME_SOURCE
             proj.ios_mac/ios/main.m
             proj.ios_mac/ios/AppController.mm
             proj.ios_mac/ios/RootViewController.mm
             proj.ios_mac/ios/Prefix.pch
             ${APP_UI_RES}
             )
    elseif(MACOSX)
        set(APP_UI_RES
            proj.ios_mac/mac/Icon.icns
            proj.ios_mac/mac/Info.plist
            )
        list(APPEND GAME_SOURCE
             proj.ios_mac/mac/main.cpp
             proj.ios_mac/mac/Prefix.pch
             ${APP_UI_RES}
             )
    endif()
    list(APPEND GAME_SOURCE ${common_res_files})
endif()

# mark app complie info and libs info
set(all_code_files
    ${GAME_HEADER}
    ${GAME_SOURCE}
    )
if(NOT ANDROID)
    add_executable(${APP_NAME} ${all_code_files})
else()
    add_library(${APP_NAME} SHARED ${all_code_files})
    add_subdirectory(${COCOS2DX_ROOT_PATH}/cocos/platform/android ${ENGINE_BINARY_PATH}/cocos/platform)
    target_link_libraries(${APP_NAME} -Wl,--whole-archive cpp_android_spec -Wl,--no-whole-archive)
endif()

target_link_libraries(${APP_NAME} cocos2d
#        ${FMOD_LIBRARY_PATH}/x86/libfmod.so
#        ${FMOD_LIBRARY_PATH}/x86/libfmodL.so
        # ${FMOD_LIBRARY_PATH}/armeabi-v7a/libfmod.so
        # ${FMOD_LIBRARY_PATH}/armeabi-v7a/libfmodL.so
        ${COCOS2DX_ROOT_PATH}/external/fmod/lib/${CMAKE_ANDROID_ARCH_ABI}/libfmod.so
        ${COCOS2DX_ROOT_PATH}/external/fmod/lib/${CMAKE_ANDROID_ARCH_ABI}/libfmodL.so
        )

target_include_directories(${APP_NAME}
        PRIVATE Classes
        PRIVATE ${COCOS2DX_ROOT_PATH}/cocos/audio/include/
)

#icon v
# Thêm thư mục iconv
#(${COCOS2DX_ROOT_PATH}/external/iconv/include)
# Liên kết thư viện iconv
#set(ICONV_PATH ${COCOS2DX_ROOT_PATH}/external/iconv/prebuilt/android/${CMAKE_ANDROID_ARCH_ABI})
#target_link_libraries(${APP_NAME}
#        ${ICONV_PATH}/libiconv.a
#)

# Thiết lập compiler flags tối ưu cho từng chế độ build
if(CMAKE_BUILD_TYPE MATCHES "Release")
    message(STATUS "⚡ Build mode: RELEASE - Tối ưu hiệu suất cao (-O3)")
	set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)
	set(CMAKE_EXE_LINKER_FLAGS_RELEASE "${CMAKE_EXE_LINKER_FLAGS_RELEASE} -Wl,--gc-sections")
	
	# Chỉ thêm cờ nếu đang dùng GCC
	if(CMAKE_C_COMPILER_ID STREQUAL "GNU")
		add_flag_if_supported(CMAKE_C_FLAGS_RELEASE "-ftree-vectorize")
		add_flag_if_supported(CMAKE_C_FLAGS_RELEASE "-funsafe-loop-optimizations")
		add_flag_if_supported(CMAKE_C_FLAGS_RELEASE "-floop-interchange -floop-strip-mine -floop-block")
	endif()
	
    if(CMAKE_ANDROID_ARCH_ABI STREQUAL "arm64-v8a")
        message(STATUS "🔹 ARM64 detected: Applying ARMv8 optimizations")
        #set(CMAKE_CXX_FLAGS_RELEASE "-O3 -flto -ffast-math -march=armv8-a+simd -mfpu=neon")
        #set(CMAKE_C_FLAGS_RELEASE "-O3 -flto -ffast-math -march=armv8-a+simd -mfpu=neon")
        set(CMAKE_CXX_FLAGS_RELEASE "-O3 -flto -ffast-math -march=armv8-a -mtune=cortex-a53 -fomit-frame-pointer -funroll-loops -fstrict-aliasing -fvisibility=hidden -DNDEBUG")
        set(CMAKE_C_FLAGS_RELEASE "-O3 -flto -ffast-math -march=armv8-a -mtune=cortex-a53 -fomit-frame-pointer -funroll-loops -fstrict-aliasing -fvisibility=hidden -DNDEBUG")
    elseif(CMAKE_ANDROID_ARCH_ABI STREQUAL "armeabi-v7a")
        message(STATUS "🔹 ARMv7 detected: Applying ARMv7 optimizations")
        #set(CMAKE_CXX_FLAGS_RELEASE "-O3 -flto -ffast-math -march=armv7-a -mfpu=neon -mfloat-abi=softfp")
        #set(CMAKE_C_FLAGS_RELEASE "-O3 -flto -ffast-math -march=armv7-a -mfpu=neon -mfloat-abi=softfp")
        set(CMAKE_CXX_FLAGS_RELEASE "-O3 -flto -ffast-math -march=armv7-a -mtune=cortex-a53 -mfloat-abi=softfp -mfpu=neon -fomit-frame-pointer -funroll-loops -fstrict-aliasing -fvisibility=hidden -DNDEBUG")
        set(CMAKE_C_FLAGS_RELEASE "-O3 -flto -ffast-math -march=armv7-a -mtune=cortex-a53 -mfloat-abi=softfp -mfpu=neon -fomit-frame-pointer -funroll-loops -fstrict-aliasing -fvisibility=hidden -DNDEBUG")
    elseif(CMAKE_ANDROID_ARCH_ABI STREQUAL "x86")
        message(STATUS "🔹 Targeting x86 (32-bit): Applying x86 optimizations")
        #set(CMAKE_CXX_FLAGS_RELEASE "-O3 -flto -ffast-math -march=i686 -mtune=generic")
        #set(CMAKE_C_FLAGS_RELEASE "-O3 -flto -ffast-math -march=i686 -mtune=generic")
        #set(CMAKE_CXX_FLAGS_RELEASE "-O3 -flto -ffast-math -march=i686 -mtune=generic -mfpmath=sse -msse4.2 -fomit-frame-pointer -funroll-loops -fstrict-aliasing -fvisibility=hidden -DNDEBUG")
        #set(CMAKE_C_FLAGS_RELEASE "-O3 -flto -ffast-math -march=i686 -mtune=generic -mfpmath=sse -msse4.2 -fomit-frame-pointer -funroll-loops -fstrict-aliasing -fvisibility=hidden -DNDEBUG")
        set(CMAKE_CXX_FLAGS_RELEASE "-O3 -flto=thin -ffast-math  -march=i686 -fvectorize -fslp-vectorize -ftree-vectorize -fno-math-errno -flto -mtune=generic -mfpmath=sse -msse4.2 -fomit-frame-pointer -funroll-loops -fstrict-aliasing -fvisibility=hidden -DNDEBUG")
        set(CMAKE_C_FLAGS_RELEASE "-O3 -flto=thin -ffast-math -march=i686 -fomit-frame-pointer -ftree-vectorize -fno-math-errno -flto -mtune=generic -mfpmath=sse -msse4.2 -fomit-frame-pointer -funroll-loops -fstrict-aliasing -fvisibility=hidden -DNDEBUG")
    elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64" OR CMAKE_SYSTEM_PROCESSOR MATCHES "i686")
        message(STATUS "🔹 x86 detected: Using native optimizations")
        set(CMAKE_CXX_FLAGS_RELEASE "-O3 -flto -ffast-math -march=native")
        set(CMAKE_C_FLAGS_RELEASE "-O3 -flto -ffast-math -march=native")
    else()
        message(WARNING "⚠️ Unknown architecture, using default optimizations")
        set(CMAKE_CXX_FLAGS_RELEASE "-O3 -flto -ffast-math")
        set(CMAKE_C_FLAGS_RELEASE "-O3 -flto -ffast-math")
    endif()

elseif(CMAKE_BUILD_TYPE MATCHES "Debug")
    message(STATUS "🐞 Build mode: DEBUG - Bật debug info (-g3)")
    set(CMAKE_CXX_FLAGS_DEBUG "-g3 -O0 -g")
    set(CMAKE_C_FLAGS_DEBUG "-g3 -O0 -g")
endif()

# mark app resources
setup_cocos_app_config(${APP_NAME})
if(APPLE)
    set_target_properties(${APP_NAME} PROPERTIES RESOURCE "${APP_UI_RES}")
    if(MACOSX)
        set_target_properties(${APP_NAME} PROPERTIES
                              MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/proj.ios_mac/mac/Info.plist"
                              )
    elseif(IOS)
        cocos_pak_xcode(${APP_NAME} INFO_PLIST "iOSBundleInfo.plist.in")
        set_xcode_property(${APP_NAME} ASSETCATALOG_COMPILER_APPICON_NAME "AppIcon")
        set_xcode_property(${APP_NAME} DEVELOPMENT_TEAM "")
        set_xcode_property(${APP_NAME} CODE_SIGN_IDENTITY "iPhone Developer")
    endif()
elseif(WINDOWS)
    cocos_copy_target_dll(${APP_NAME})
endif()

if(LINUX OR WINDOWS)
    set(APP_RES_DIR "$<TARGET_FILE_DIR:${APP_NAME}>/Resources")
    cocos_copy_target_res(${APP_NAME} COPY_TO ${APP_RES_DIR} FOLDERS ${GAME_RES_FOLDER})
endif()
