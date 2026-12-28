LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

LOCAL_MODULE := MyGame_shared

LOCAL_MODULE_FILENAME := libMyGame

LOCAL_SRC_FILES := $(LOCAL_PATH)/hellocpp/main.cpp \
                   $(LOCAL_PATH)/../../../Classes/AppDelegate.cpp \
                   $(LOCAL_PATH)/../../../Classes/HelloWorldScene.cpp \
                   $(LOCAL_PATH)../../../Classes/gameui/Uiglobaldata.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gamescence/KUpdateLayerVN.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KCore.cpp\
                   $(LOCAL_PATH)../../../Classes/gamescene/KUpdateLayer.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/CXmlStream.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/dataChecksum.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KCache.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KCodec.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KCodecLzo.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KCriticalSection.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KDownLoadFile.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KFile.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KFilePath.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/Kgetinidata.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KIniFile.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KLinkArray.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KList.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KLuaScript.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KLubCmpl_Blocker.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KMemBase.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KMemClass.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KMemClass1.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KMemManager.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KMemStack.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KNode.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KPakFile.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KPakList.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KPolygon.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KRandom.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KScript.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KScriptCache.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KScriptList.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KSG_MD5_String.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KSG_StringProcess.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KStepLuaScript.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KStrBase.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KStrList.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KStrNode.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KTabFile.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KTabFileCtrl.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/KTimer.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/md5.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/Text.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/XPackFile.cpp\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/baselib/lauxlib.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/baselib/lbaselib.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/baselib/ldblib.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/baselib/liolib.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/baselib/lmathlib.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/baselib/lstrlib.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/dump.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/lapi.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/lcode.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/ldebug.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/ldo.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/lfunc.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/lgc.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/llex.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/lmem.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/lobject.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/lparser.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/lstate.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/lstring.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/ltable.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/ltests.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/ltm.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/lua.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/luac.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/LuaExtend.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/lundump.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/lvm.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/lzio.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/opt.c\
                   $(LOCAL_PATH)../../../Classes/engine/lualib/print.c\
                   $(LOCAL_PATH)../../../Classes/engine/ucl/alloc.c\
                   $(LOCAL_PATH)../../../Classes/engine/ucl/ucl_init.c\
                   $(LOCAL_PATH)../../../Classes/engine/ucl/ucl_util.c\
                   $(LOCAL_PATH)../../../Classes/engine/ucl/ucl_ptr.c\
                   $(LOCAL_PATH)../../../Classes/engine/ucl/ucl_str.c\
                   $(LOCAL_PATH)../../../Classes/engine/ucl/ucl_crc.c\
                   $(LOCAL_PATH)../../../Classes/engine/ucl/ucl_dll.c\
                   $(LOCAL_PATH)../../../Classes/engine/ucl/io.c\
                   $(LOCAL_PATH)../../../Classes/engine/ucl/n2b_99.c\
                   $(LOCAL_PATH)../../../Classes/engine/ucl/n2b_to.c\
                   $(LOCAL_PATH)../../../Classes/engine/ucl/n2d_99.c\
                   $(LOCAL_PATH)../../../Classes/engine/ucl/n2b_d.c\
                   $(LOCAL_PATH)../../../Classes/engine/ucl/n2d_d.c\
                   $(LOCAL_PATH)../../../Classes/engine/ucl/n2b_ds.c\
                   $(LOCAL_PATH)../../../Classes/engine/ucl/n2e_d.c\
                   $(LOCAL_PATH)../../../Classes/engine/ucl/n2d_ds.c\
                   $(LOCAL_PATH)../../../Classes/engine/ucl/n2d_to.c\
                   $(LOCAL_PATH)../../../Classes/engine/ucl/n2e_99.c\
                   $(LOCAL_PATH)../../../Classes/engine/ucl/n2e_ds.c\
                   $(LOCAL_PATH)../../../Classes/engine/ucl/n2e_to.c\
                   $(LOCAL_PATH)../../../Classes/gamecore/CoreDrawGameObj.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/CoreShell.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/ImgRef.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KBasPropTbl.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KBuySell.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KFaction.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KInventory.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KItem.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KItemChangeRes.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KItemGenerator.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KItemList.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KItemSet.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KLadder.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KLogFile.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KMagicDesc.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KMapMusic.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KMath.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KMissle.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KMissleMagicAttribsData.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KMissleRes.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KMissleSet.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KNpc.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KNpcAI.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KNpcAttribModify.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KNpcDeathCalcExp.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KNpcFindPath.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KNpcGold.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KNpcRes.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KNpcResList.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KNpcResNode.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KNpcSet.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KNpcTemplate.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KObj.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KObjSet.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KPlayer.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KPlayerFaction.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KPlayerFuYuan.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KPlayerMenuState.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KPlayerPK.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KPlayerReBorn.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KPlayerRepute.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KPlayerSet.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KPlayerTask.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KPlayerTeam.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KPlayerTong.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KPlayerTrade.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KPlayerVip.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KProtocol.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KProtocolProcess.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KRegion.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KScriptValueSet.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KSellItem.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KSkillList.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KSkillManager.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KSkills.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KSkillSpecial.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KSortScript.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KSprControl.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KSubWorld.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KSubWorldSet.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KTaskFuns.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KThiefSkill.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KViewItem.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/LuaFuns.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/KGameglobalSet.cpp\
                   $(LOCAL_PATH)../../../Classes/gamecore/ScriptFuns.cpp\
                   $(LOCAL_PATH)../../../Classes/gamescene/AutoPathFinder.cpp\
                   $(LOCAL_PATH)../../../Classes/gamescene/KgameWorld.cpp\
                   $(LOCAL_PATH)../../../Classes/gamescene/KHRocker.cpp\
                   $(LOCAL_PATH)../../../Classes/gamescene/KIpotBranch.cpp\
                   $(LOCAL_PATH)../../../Classes/gamescene/KIpotLeaf.cpp\
                   $(LOCAL_PATH)../../../Classes/gamescene/KIpoTree.cpp\
                   $(LOCAL_PATH)../../../Classes/gamescene/KScenePlaceC.cpp\
                   $(LOCAL_PATH)../../../Classes/gamescene/KScenePlaceRegionC.cpp\
                   $(LOCAL_PATH)../../../Classes/gamescene/KSkillRocker.cpp\
                   $(LOCAL_PATH)../../../Classes/gamescene/SceneMath.cpp\
                   $(LOCAL_PATH)../../../Classes/gamescene/ScenePlaceMapC.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/GameSpaceChangedNotify.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KCheckbox.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/Klogin.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/Klogin_f.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KSelPlayer.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KTranSence.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiAccreg.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiAttackSkillsMenu.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiAutoPlay.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiBtnControl.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiChatList.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiCometoMap.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiCompoundItem.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiDialog.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/Kuiduan.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiDynamicShop.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiEffect.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiEffectMenu.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiEscInfo.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiFaceSelector.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiFlyDialog.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuigetMoney.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuigetStringInUI.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/Kuigive.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiGive_New.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiInPutIp.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiItem.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiItem_New.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiItemdesc.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiItemEx.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiItemEx_old.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiItemImmediaBox.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiItemKuo.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiItemKuo_old.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/Kuilaotou.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiLockscree.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiMaxMap.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiMinMap.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiMoveToMap.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiMyMenu.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiNewPlayer.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiOptions.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/Kuiplayerfun.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiPlayerSelFun.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiPlayerShop.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiPlayerTrade.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiProgressbar.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiRoleState.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiSellItem.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiSelNativePlace.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiSelPlayer_new.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiSelserver.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiShop.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiShowSprite.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiSkill.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiSkilldesc.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiSkillSpecial.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiSortSkill_l.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiSortSkill_r.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiStateSkillControl.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuistoreBox.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuistoreBox_old.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiTalkDialog.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiTalkDialog1.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiTaskInfo.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/Kuitasktrace.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiTeam.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiTeamInfo.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiTongCreateSheet.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiTongInfo.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiTopchat.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiTopControl.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiViewRoleState.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiWarnInfo.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/KuiWenGamgItem.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/uiSkill.cpp\
                   $(LOCAL_PATH)../../../Classes/gameui/UiSoundSetting.cpp\
                   $(LOCAL_PATH)../../../Classes/ImageStore/KImageStore2.cpp\
                   $(LOCAL_PATH)../../../Classes/network/ClientStage.cpp\
                   $(LOCAL_PATH)../../../Classes/network/CriticalSection.cpp\
                   $(LOCAL_PATH)../../../Classes/network/IOBuffer.cpp\
                   $(LOCAL_PATH)../../../Classes/network/KSG_EncodeDecode.cpp\
                   $(LOCAL_PATH)../../../Classes/network/NodeList.cpp\
                   $(LOCAL_PATH)../../../Classes/network/Socket.cpp\
                   $(LOCAL_PATH)../../../Classes/network/SocketClient.cpp\
                   $(LOCAL_PATH)../../../Classes/network/Thread.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/Translate.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gamecore/KCoreVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gamecore/KNpcResVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gamescence/KgameWorldVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gamescence/KScenePlaceCVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/combobox/ComboBox.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/combobox/MyTableView.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/CCLayerUI.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiChatListVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KloginVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/Klogin_f_VN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KTranSenceVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiAutoPlayVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiChangeLockChestVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiCometoMapVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiDelLockChestVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiDynamicShopVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiFriendListVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuigetStringVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiGiveVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiItemdescVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiItemImmediaBoxVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiItemVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiLockChestVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiMinMapVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiMaxMapVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiNewPlayerVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiOptionsVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiplayerfunVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiPlayerSelFunVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiPlayerShopVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiSelPKStateVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiShopVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiShowSpriteVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiSkilldescVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiSkillVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiSelNativePlaceVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiSelserverVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiSelPlayerVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiStateSkillControlVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuistoreBoxVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiPlayerTradeVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiRoleStateVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiSelPlayerChatFunVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiTalkDialog1VN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiTaskInfoVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiTeamVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiTongChangeCamVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiTongCreateSheetVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiTongDelegateVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiTongDiaryVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiTongInfoVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiTongListVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiTongMemberChangeVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiTongNameVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiTongPositionVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiTongPowerVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiTongSearchVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiTopControlVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiUnLockChestVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiViewRoleStateVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/KuiWarnInfoVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/gameui/UiglobaldataVN.cpp\
                   $(LOCAL_PATH)../../../Classes/vn/extensions/2d/CCMenu.cpp\
                   $(LOCAL_PATH)../../../Classes/manager/SoundManager.cpp\
                   $(LOCAL_PATH)../../../Classes/manager/common.cpp\
                   $(LOCAL_PATH)../../../Classes/manager/common_platform.cpp

LOCAL_C_INCLUDES := $(LOCAL_PATH)/../../../Classes

# _COCOS_HEADER_ANDROID_BEGIN
# _COCOS_HEADER_ANDROID_END

LOCAL_CPPFLAGS := -DSDKBOX_ENABLED
LOCAL_LDLIBS := -landroid \
-llog
LOCAL_C_INCLUDES := $(LOCAL_PATH)/../../Classes
LOCAL_WHOLE_STATIC_LIBRARIES := PluginIAP \
sdkbox

LOCAL_WHOLE_STATIC_LIBRARIES += PluginIAP
LOCAL_WHOLE_STATIC_LIBRARIES += sdkbox


LOCAL_STATIC_LIBRARIES := cc_static


# _COCOS_LIB_ANDROID_BEGIN
# _COCOS_LIB_ANDROID_END

include $(BUILD_SHARED_LIBRARY)

$(call import-module, cocos)

include $(BUILD_SHARED_LIBRARY)
$(call import-add-path, $(LOCAL_PATH))

$(call import-module,./prebuilt-mk)
$(call import-module, ./sdkbox)
$(call import-module, ./pluginiap)

# _COCOS_LIB_IMPORT_ANDROID_BEGIN
# _COCOS_LIB_IMPORT_ANDROID_END
